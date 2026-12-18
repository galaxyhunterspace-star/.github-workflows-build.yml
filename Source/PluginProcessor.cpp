#include "PluginProcessor.h"
#include "PluginEditor.h"
#include <cmath>
#include <algorithm>
#include <utility>

namespace {
class LambdaThreadPoolJob final : public juce::ThreadPoolJob {
public:
    explicit LambdaThreadPoolJob(std::function<void()> function)
        : juce::ThreadPoolJob("Tyros Arranger VSTi loader"), task(std::move(function)) {}

    JobStatus runJob() override {
        if (task)
            task();
        return jobHasFinished;
    }

private:
    std::function<void()> task;
};
}

TyrosArrangerProcessor::TyrosArrangerProcessor()
    : AudioProcessor(BusesProperties().withOutput("Output", juce::AudioChannelSet::stereo(), true))
{
    pluginFormatManager.addDefaultFormats();

    for (int i = 0; i < 16; ++i) {
        tracks[i].muted.store(false);
        tracks[i].volume.store((i == 9) ? 0.9f : 0.75f);
        tracks[i].hostedPluginName = "INT";
        tracks[i].recordArmed.store(false);
    }

    loadScanFoldersFromDisk();
    const auto rememberSetting = getRememberSettingFile();
    if (rememberSetting.existsAsFile())
        rememberScannedPlugins.store(rememberSetting.loadFileAsString().trim() != "0");
    loadKnownPluginsFromDisk();
}

TyrosArrangerProcessor::~TyrosArrangerProcessor() {
    pluginLoadThread.removeAllJobs(true, -1);
    clearAllHostedPlugins();
}

void TyrosArrangerProcessor::scanDefaultVst3Plugins() {
    if (isScanningPlugins.exchange(true))
        return;

    lastPluginError.clear();
    juce::KnownPluginList discoveredInstruments;
    int inspectedModules = 0;
    int acceptedInstruments = 0;
    int rejectedEffects = 0;
    int failedModules = 0;

    int inspectedVst2 = 0;
    int acceptedVst2 = 0;
    int failedVst2 = 0;

    try {
        // 1. Skanowanie VST3 (bezpieczne po moduleinfo.json)
        juce::FileSearchPath searchPaths;
        if (auto* vst3Format = [&]() -> juce::AudioPluginFormat* {
                for (int i = 0; i < pluginFormatManager.getNumFormats(); ++i) {
                    auto* format = pluginFormatManager.getFormat(i);
                    if (format != nullptr && format->getName().containsIgnoreCase("VST3"))
                        return format;
                }
                return nullptr;
            }()) {
            searchPaths = vst3Format->getDefaultLocationsToSearch();

#if JUCE_WINDOWS
            juce::File commonVst3("C:\\Program Files\\Common Files\\VST3");
            if (commonVst3.isDirectory())
                searchPaths.addIfNotAlreadyThere(commonVst3);
#endif
            {
                const juce::ScopedLock pathLock(pluginLoadLock);
                for (const auto& path : vst3ScanFolders) {
                    juce::File folder(path);
                    if (folder.isDirectory())
                        searchPaths.addIfNotAlreadyThere(folder);
                }
            }

            const auto candidates = vst3Format->searchPathsForPlugins(searchPaths, true, false);
            for (const auto& candidate : candidates) {
                ++inspectedModules;
                try {
                    juce::File moduleFile(candidate);
                    juce::File moduleInfo;
                    const auto checkMetadata = [&moduleInfo](const juce::File& bundle) {
                        if (moduleInfo.existsAsFile()) return;
                        const auto possible = bundle.getChildFile("Contents")
                            .getChildFile("Resources").getChildFile("moduleinfo.json");
                        if (possible.existsAsFile()) moduleInfo = possible;
                    };
                    checkMetadata(moduleFile);
                    auto ancestor = moduleFile.getParentDirectory();
                    for (int depth = 0; depth < 3; ++depth) {
                        checkMetadata(ancestor);
                        ancestor = ancestor.getParentDirectory();
                    }

                    if (!moduleInfo.existsAsFile()) {
                        ++failedModules;
                        continue;
                    }

                    const auto metadata = moduleInfo.loadFileAsString();
                    if (metadata.isEmpty() || !metadata.containsIgnoreCase("Instrument")) {
                        ++rejectedEffects;
                        continue;
                    }

                    juce::OwnedArray<juce::PluginDescription> descriptions;
                    {
                        const juce::ScopedLock formatLock(pluginLoadLock);
                        vst3Format->findAllTypesForFile(descriptions, candidate);
                    }

                    for (const auto* description : descriptions) {
                        if (description == nullptr)
                            continue;
                        if (description->isInstrument) {
                            discoveredInstruments.addType(*description);
                            ++acceptedInstruments;
                        } else {
                            ++rejectedEffects;
                        }
                    }
                } catch (...) {
                    ++failedModules;
                }
            }
        } else {
            lastPluginError = "Nie znaleziono formatu VST3 w JUCE.";
        }

#if defined(UNIVERSAL_ARRANGER_HAS_VST2) && UNIVERSAL_ARRANGER_HAS_VST2
        // 2. Skanowanie VST2 (.dll)
        if (auto* vst2Format = [&]() -> juce::AudioPluginFormat* {
                for (int i = 0; i < pluginFormatManager.getNumFormats(); ++i) {
                    auto* format = pluginFormatManager.getFormat(i);
                    if (format != nullptr
                        && format->getName().equalsIgnoreCase("VST"))
                        return format;
                }
                return nullptr;
            }()) {
            juce::FileSearchPath vst2Paths = vst2Format->getDefaultLocationsToSearch();
            {
                const juce::ScopedLock pathLock(pluginLoadLock);
                for (const auto& path : vst2ScanFolders) {
                    juce::File folder(path);
                    if (folder.isDirectory())
                        vst2Paths.addIfNotAlreadyThere(folder);
                }
            }

            const auto dllCandidates = vst2Format->searchPathsForPlugins(vst2Paths, true, false);
            for (const auto& candidate : dllCandidates) {
                ++inspectedVst2;
                try {
                    juce::OwnedArray<juce::PluginDescription> descriptions;
                    {
                        const juce::ScopedLock formatLock(pluginLoadLock);
                        vst2Format->findAllTypesForFile(descriptions, candidate);
                    }
                    for (const auto* description : descriptions) {
                        if (description == nullptr)
                            continue;
                        if (description->isInstrument) {
                            discoveredInstruments.addType(*description);
                            ++acceptedVst2;
                        } else {
                            ++rejectedEffects;
                        }
                    }
                } catch (...) {
                    ++failedVst2;
                }
            }
        }
#endif
    } catch (...) {
        lastPluginError = "Skanowanie VST3/VST2 przerwane przez blad formatu lub pliku.";
    }

    {
        const juce::ScopedLock publishLock(pluginLoadLock);
        for (const auto& description : discoveredInstruments.getTypes())
            knownPlugins.addType(description);
        filterKnownPluginsToInstrumentsOnly();
    }
    saveKnownPluginsToDisk();

    lastPluginError = "VST3: sprawdzone=" + juce::String(inspectedModules)
        + ", instrumenty=" + juce::String(acceptedInstruments)
        + ", bledne=" + juce::String(failedModules)
        + " | VST2: sprawdzone=" + juce::String(inspectedVst2)
        + ", instrumenty=" + juce::String(acceptedVst2)
        + ", bledne=" + juce::String(failedVst2)
        + " | efekty pominiete=" + juce::String(rejectedEffects);

    isScanningPlugins.store(false);
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() {
    return new TyrosArrangerProcessor();
}
