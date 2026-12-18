#include "PluginEditor.h"

namespace {
std::unique_ptr<juce::Drawable> createSynthIconDrawable(juce::Colour colour) {
    juce::DrawablePath dp;
    juce::Path p;
    p.addRoundedRectangle(2.0f, 3.0f, 20.0f, 18.0f, 2.5f);
    p.addLineSegment(juce::Line<float>(5.0f, 8.0f, 19.0f, 8.0f), 1.6f);
    p.addLineSegment(juce::Line<float>(8.0f, 13.0f, 8.0f, 20.0f), 1.3f);
    p.addLineSegment(juce::Line<float>(12.0f, 13.0f, 12.0f, 20.0f), 1.3f);
    p.addLineSegment(juce::Line<float>(16.0f, 13.0f, 16.0f, 20.0f), 1.3f);
    dp.setPath(p);
    dp.setFill(juce::FillType(juce::Colours::transparentBlack));
    dp.setStrokeFill(juce::FillType(colour));
    dp.setStrokeThickness(1.6f);
    return std::make_unique<juce::DrawablePath>(dp);
}
}

juce::Font Pa1000LookAndFeel::getTextButtonFont(juce::TextButton&, int buttonHeight) {
    const float fontHeight = juce::jlimit(7.5f, 12.5f, static_cast<float>(buttonHeight) * 0.48f);
    return juce::Font(juce::FontOptions(fontHeight).withStyle("Bold"));
}

void Pa1000LookAndFeel::drawRotarySlider(juce::Graphics& g, int x, int y, int width, int height,
                                       float sliderPosProportional, float rotaryStartAngle,
                                       float rotaryEndAngle, juce::Slider&) {
    const float radius = static_cast<float>(juce::jmin(width, height)) * 0.40f;
    const float cx = static_cast<float>(x) + static_cast<float>(width) * 0.5f;
    const float cy = static_cast<float>(y) + static_cast<float>(height) * 0.46f;
    const float d = radius * 2.0f;
    const float left = cx - radius, top = cy - radius;

    g.setColour(juce::Colours::black.withAlpha(0.75f));
    g.fillEllipse(left - 3.0f, top + 3.0f, d + 6.0f, d + 6.0f);
    juce::ColourGradient bezel(juce::Colour(0xff4b5c70), left, top,
                               juce::Colour(0xff141b24), left + d, top + d, false);
    g.setGradientFill(bezel); g.fillEllipse(left - 2.0f, top - 2.0f, d + 4.0f, d + 4.0f);

    juce::ColourGradient face(juce::Colour(0xff232d3b), left, top,
                              juce::Colour(0xff0b0f14), left + d, top + d, false);
    g.setGradientFill(face); g.fillEllipse(left, top, d, d);

    const float start = rotaryStartAngle, end = rotaryEndAngle;
    for (int i = 0; i <= 20; ++i) {
        const float t = static_cast<float>(i) / 20.0f;
        const float a = start + t * (end - start);
        const float r1 = radius + 4.5f, r2 = radius + (i % 5 == 0 ? 10.0f : 7.5f);
        const auto p1 = juce::Point<float>(cx + std::cos(a) * r1, cy + std::sin(a) * r1);
        const auto p2 = juce::Point<float>(cx + std::cos(a) * r2, cy + std::sin(a) * r2);
        g.setColour(t <= sliderPosProportional ? juce::Colour(0xff38bdf8) : juce::Colour(0xff485668));
        g.drawLine(p1.x, p1.y, p2.x, p2.y, i % 5 == 0 ? 2.0f : 1.0f);
    }

    const float a = start + sliderPosProportional * (end - start);
    const juce::Point<float> tip(cx + std::cos(a) * radius * 0.72f, cy + std::sin(a) * radius * 0.72f);
    g.setColour(juce::Colour(0xff38bdf8));
    g.drawLine(cx, cy, tip.x, tip.y, 3.0f);
    g.setColour(juce::Colour(0xffe2f1ff));
    g.fillEllipse(cx - 3.0f, cy - 3.0f, 6.0f, 6.0f);
}

void Pa1000LookAndFeel::drawLinearSlider(juce::Graphics& g, int x, int y, int width, int height,
                                      float sliderPos, float, float,
                                      const juce::Slider::SliderStyle, juce::Slider&) {
    const float trackX = static_cast<float>(x) + static_cast<float>(width) * 0.5f;
    const float top = static_cast<float>(y) + 5.0f;
    const float bottom = static_cast<float>(y + height) - 5.0f;
    g.setColour(juce::Colour(0xff070a0e));
    g.fillRoundedRectangle(trackX - 4.5f, top, 9.0f, bottom - top, 4.0f);
    g.setColour(juce::Colour(0xff2b3746));
    g.drawRoundedRectangle(trackX - 4.5f, top, 9.0f, bottom - top, 4.0f, 1.0f);

    const float filledTop = juce::jlimit(top, bottom, sliderPos);
    const float filledH = bottom - filledTop;
    juce::ColourGradient railGlow(juce::Colour(0xff38bdf8), trackX, filledTop,
                                  juce::Colour(0xff0ea5e9), trackX, bottom, false);
    g.setGradientFill(railGlow);
    g.fillRoundedRectangle(trackX - 1.8f, filledTop, 3.6f, juce::jmax(0.0f, filledH), 2.0f);

    const auto cap = juce::Rectangle<float>(trackX - 13.0f, filledTop - 6.5f, 26.0f, 13.0f);
    g.setColour(juce::Colours::black.withAlpha(0.65f));
    g.fillRoundedRectangle(cap.translated(0.0f, 2.0f), 3.5f);
    g.setColour(juce::Colour(0xffdce6f0));
    g.fillRoundedRectangle(cap, 3.5f);
    g.setColour(juce::Colour(0xff11161d));
    g.drawRoundedRectangle(cap, 3.5f, 1.0f);
}

void Pa1000LookAndFeel::drawButtonBackground(juce::Graphics& g, juce::Button& button,
                                           const juce::Colour&,
                                           bool shouldDrawButtonAsHighlighted,
                                           bool shouldDrawButtonAsDown) {
    auto bounds = button.getLocalBounds().toFloat().reduced(1.0f);
    const bool active = button.getToggleState() || shouldDrawButtonAsDown
                        || static_cast<bool>(button.getProperties()["activeSection"]);
    const auto caption = button.getButtonText().toUpperCase();

    juce::Colour base(0xff171d26), rim(0xff344152), glow(0xff38bdf8);
    if (caption.contains("MUTE") || caption == "M") {
        base = active ? juce::Colour(0xff4c1820) : juce::Colour(0xff1b222c);
        rim  = active ? juce::Colour(0xfff43f5e) : juce::Colour(0xff364252);
        glow = juce::Colour(0xfff43f5e);
    } else if (caption.contains("SOLO") || caption == "S") {
        base = active ? juce::Colour(0xff4a3512) : juce::Colour(0xff1b222c);
        rim  = active ? juce::Colour(0xfff59e0b) : juce::Colour(0xff364252);
        glow = juce::Colour(0xfff59e0b);
    } else if (caption.contains("FILL")) {
        base = active ? juce::Colour(0xff4a3512) : juce::Colour(0xff231f19);
        rim  = active ? juce::Colour(0xfff59e0b) : juce::Colour(0xff7c5c2e);
        glow = juce::Colour(0xfff59e0b);
    } else if (caption.contains("START") || caption.contains("REC")) {
        base = active ? juce::Colour(0xff0f3d2e) : juce::Colour(0xff171e28);
        rim  = active ? juce::Colour(0xff34d399) : juce::Colour(0xff3a485a);
        glow = juce::Colour(0xff34d399);
    } else if (active) {
        base = juce::Colour(0xff133144);
        rim  = juce::Colour(0xff38bdf8);
    } else if (shouldDrawButtonAsHighlighted) {
        base = base.brighter(0.22f);
    }

    const float radius = juce::jmin(bounds.getHeight() * 0.5f, 9.0f);
    g.setColour(base);
    g.fillRoundedRectangle(bounds, radius);
    g.setColour(rim);
    g.drawRoundedRectangle(bounds, radius, active ? 1.4f : 1.0f);

    if (active) {
        g.setColour(glow);
        g.fillEllipse(bounds.getX() + 9.0f, bounds.getCentreY() - 3.0f, 6.0f, 6.0f);
    }
}

void VstPathsOptionsWindow::ContentComponent::StringListModel::paintListBoxItem(
    int rowNumber, juce::Graphics& g, int width, int height, bool rowIsSelected) {
    if (rowNumber < 0 || rowNumber >= items.size()) return;
    if (rowIsSelected) g.fillAll(juce::Colour(0xff38bdf8).withAlpha(0.30f));
    else if (rowNumber % 2 == 1) g.fillAll(juce::Colour(0xff1b222c));
    g.setColour(juce::Colours::white);
    g.setFont(juce::Font(juce::FontOptions(12.0f)));
    g.drawText(items[rowNumber], 8, 0, width - 16, height, juce::Justification::centredLeft, true);
}

VstPathsOptionsWindow::ContentComponent::ContentComponent(
    TyrosArrangerProcessor& proc, VstPathsOptionsWindow& owner, std::function<void()> onScanRequested)
    : processor(proc), ownerWindow(owner), scanCallback(std::move(onScanRequested))
{
    setSize(620, 466);
    vst3ListBox.setModel(&vst3Model);
    vst2ListBox.setModel(&vst2Model);
    addAndMakeVisible(addVst3Btn); addAndMakeVisible(removeVst3Btn); addAndMakeVisible(vst3ListBox);
    addAndMakeVisible(addVst2Btn); addAndMakeVisible(removeVst2Btn); addAndMakeVisible(vst2ListBox);
#if defined(UNIVERSAL_ARRANGER_HAS_VST2) && UNIVERSAL_ARRANGER_HAS_VST2
    addVst2Btn.setEnabled(true); removeVst2Btn.setEnabled(true); vst2ListBox.setEnabled(true);
#else
    addVst2Btn.setEnabled(false); removeVst2Btn.setEnabled(false); vst2ListBox.setEnabled(false);
#endif

    rememberPluginsBtn.setToggleState(processor.isRememberingScannedPlugins(), juce::dontSendNotification);
    rememberPluginsBtn.onClick = [this]() { processor.setRememberScannedPlugins(rememberPluginsBtn.getToggleState()); };
    addAndMakeVisible(rememberPluginsBtn);
    addAndMakeVisible(scanNowBtn);
    addAndMakeVisible(closeBtn);

    addVst3Btn.onClick = [this]() { addFolder(true); };
    addVst2Btn.onClick = [this]() { addFolder(false); };
    removeVst3Btn.onClick = [this]() { const int s = vst3ListBox.getSelectedRow(); if (s >= 0) { processor.removeScanFolder(true, s); refreshLists(); } };
    removeVst2Btn.onClick = [this]() { const int s = vst2ListBox.getSelectedRow(); if (s >= 0) { processor.removeScanFolder(false, s); refreshLists(); } };
    scanNowBtn.onClick = [this]() { ownerWindow.setVisible(false); if (scanCallback) scanCallback(); };
    closeBtn.onClick = [this]() { ownerWindow.setVisible(false); };
    refreshLists();
}

void VstPathsOptionsWindow::ContentComponent::refreshLists() {
    vst3ListBox.updateContent(); vst3ListBox.repaint();
    vst2ListBox.updateContent(); vst2ListBox.repaint();
}

void VstPathsOptionsWindow::ContentComponent::addFolder(bool forVst3) {
    const juce::String title = forVst3 ? "Select VST3 instruments folder" : "Select VST2 instruments folder (.dll)";
    folderChooser = std::make_unique<juce::FileChooser>(title, juce::File{});
    folderChooser->launchAsync(
        juce::FileBrowserComponent::openMode | juce::FileBrowserComponent::canSelectDirectories,
        [this, forVst3](const juce::FileChooser& fc) {
            const auto folder = fc.getResult();
            if (folder.isDirectory()) {
                if (forVst3) processor.addVst3ScanFolder(folder);
                else processor.addVst2ScanFolder(folder);
                refreshLists();
            }
        });
}

void VstPathsOptionsWindow::ContentComponent::paint(juce::Graphics& g) {
    g.fillAll(juce::Colour(0xff10151c));
    g.setColour(juce::Colour(0xff38bdf8));
    g.setFont(juce::Font(juce::FontOptions(13.0f).withStyle("Bold")));
    g.drawText("VST3 INSTRUMENT PATHS (.vst3)", 16, 12, 580, 20, juce::Justification::left);
#if defined(UNIVERSAL_ARRANGER_HAS_VST2) && UNIVERSAL_ARRANGER_HAS_VST2
    g.drawText("VST2 INSTRUMENT PATHS (.dll) — ACTIVE", 16, 198, 580, 20, juce::Justification::left);
#else
    g.drawText("VST2 DLL (requires SDKs/VST2_SDK)", 16, 198, 580, 20, juce::Justification::left);
#endif
    g.setColour(juce::Colour(0xff273241));
    g.drawRect(16, 36, 588, 120);
    g.drawRect(16, 222, 588, 120);
}

void VstPathsOptionsWindow::ContentComponent::resized() {
    addVst3Btn.setBounds(16, 162, 195, 26); removeVst3Btn.setBounds(218, 162, 195, 26); vst3ListBox.setBounds(17, 37, 586, 118);
    addVst2Btn.setBounds(16, 348, 215, 26); removeVst2Btn.setBounds(238, 348, 195, 26); vst2ListBox.setBounds(17, 223, 586, 118);
    rememberPluginsBtn.setBounds(16, 382, 330, 28); scanNowBtn.setBounds(360, 420, 120, 30); closeBtn.setBounds(488, 420, 116, 30);
}

juce::Font Pa1000LookAndFeel::getComboBoxFont(juce::ComboBox& comboBox) {
    const float h = static_cast<float>(comboBox.getHeight());
    return juce::Font(juce::FontOptions(juce::jlimit(7.5f, 12.5f, h * 0.52f)).withStyle("Bold"));
}

VstPathsOptionsWindow::VstPathsOptionsWindow(TyrosArrangerProcessor& proc, std::function<void()> onScanRequested)
    : DocumentWindow("VST3 / VST2 Instrument Scan Options", juce::Colour(0xff10151c), DocumentWindow::closeButton) {
    content = std::make_unique<ContentComponent>(proc, *this, std::move(onScanRequested));
    setContentNonOwned(content.get(), true);
    setResizable(false, false);
    centreWithSize(getWidth(), getHeight());
    setVisible(true);
}
void VstPathsOptionsWindow::closeButtonPressed() { setVisible(false); }

HostedPluginEditorWindow::HostedPluginEditorWindow(juce::AudioPluginInstance& plugin, bool startPinned)
    : DocumentWindow(plugin.getName(), juce::Colour(0xff141a22), DocumentWindow::allButtons) {
    setUsingNativeTitleBar(false);
    setResizable(true, true);
    pluginEditor = plugin.createEditorIfNeeded();
    if (pluginEditor != nullptr) {
        setContentNonOwned(pluginEditor, true);
        centreWithSize(juce::jlimit(420, 1600, pluginEditor->getWidth()), juce::jlimit(300, 1200, pluginEditor->getHeight()));
        pinButton.setClickingTogglesState(true);
        pinButton.setColour(juce::TextButton::buttonColourId, juce::Colour(0xff1e293b));
        pinButton.setColour(juce::TextButton::buttonOnColourId, juce::Colour(0xff0284c7));
        pinButton.setColour(juce::TextButton::textColourOffId, juce::Colour(0xffcbd5e1));
        pinButton.setColour(juce::TextButton::textColourOnId, juce::Colours::white);
        pinButton.onClick = [this]() { setPinned(pinButton.getToggleState()); };
        addAndMakeVisible(pinButton);
        setPinned(startPinned);
        layoutPinButton();
        setVisible(true);
        toFront(true);
    }
}
HostedPluginEditorWindow::~HostedPluginEditorWindow() { setContentNonOwned(nullptr, false); pluginEditor = nullptr; }
void HostedPluginEditorWindow::closeButtonPressed() { setVisible(false); }
void HostedPluginEditorWindow::setPinned(bool pinned) {
    pinnedState = pinned;
    pinButton.setToggleState(pinned, juce::dontSendNotification);
    pinButton.setButtonText(pinned ? "PINNED" : "PIN");
    setAlwaysOnTop(pinned);
    if (pinned)
        toFront(false);
}
void HostedPluginEditorWindow::layoutPinButton() {
    const int titleH = getTitleBarHeight();
    if (titleH > 0)
        pinButton.setBounds(getWidth() - titleH * 3 - 86, 4, 76, juce::jmax(18, titleH - 8));
}

PanelResizeGrip::PanelResizeGrip(std::function<void(float, float)> dragCallback) : callback(std::move(dragCallback)) {
    setMouseCursor(juce::MouseCursor::BottomRightCornerResizeCursor);
}
void PanelResizeGrip::paint(juce::Graphics& g) {
    auto r = getLocalBounds().toFloat().reduced(1.0f);
    g.setColour(juce::Colour(0xff273241)); g.fillRoundedRectangle(r, 3.0f);
    g.setColour(juce::Colour(0xff9fb0c3));
    for (int i = 0; i < 3; ++i)
        g.drawLine(r.getRight() - 4.0f - i * 3.0f, r.getBottom() - 3.0f, r.getRight() - 3.0f, r.getBottom() - 4.0f - i * 3.0f, 1.0f);
}
void PanelResizeGrip::mouseDown(const juce::MouseEvent& e) { lastPosition = e.position; }
void PanelResizeGrip::mouseDrag(const juce::MouseEvent& e) { auto d = e.position - lastPosition; lastPosition = e.position; if (callback) callback(d.x, d.y); }

PanelMoveGrip::PanelMoveGrip(std::function<void(float, float)> dragCallback) : callback(std::move(dragCallback)) {
    setMouseCursor(juce::MouseCursor::DraggingHandCursor);
    setInterceptsMouseClicks(true, false);
}
void PanelMoveGrip::paint(juce::Graphics& g) {
    if (isMouseOverOrDragging()) {
        g.setColour(juce::Colour(0xff38bdf8).withAlpha(0.10f));
        g.fillRoundedRectangle(getLocalBounds().toFloat().reduced(1.0f), 8.0f);
    }
}
void PanelMoveGrip::mouseDown(const juce::MouseEvent& e) { lastPosition = e.position; }
void PanelMoveGrip::mouseDrag(const juce::MouseEvent& e) { auto d = e.position - lastPosition; lastPosition = e.position; if (callback) callback(d.x, d.y); }

SplitPointMarker::SplitPointMarker(std::function<void(int, int, int)> changed) : onChanged(std::move(changed)) {
    setMouseCursor(juce::MouseCursor::LeftRightResizeCursor);
}
void SplitPointMarker::setSplitPoints(int chordSplit, int solo1, int solo2) {
    chordSplitNote = juce::jlimit(36, 96, chordSplit);
    solo1Note = juce::jlimit(chordSplitNote + 1, 102, solo1);
    solo2Note = juce::jlimit(solo1Note + 1, 108, solo2);
    repaint();
}
juce::String SplitPointMarker::noteName(int midiNote) {
    static constexpr const char* names[12] = {
        "C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"
    };
    const int n = juce::jlimit(0, 127, midiNote);
    const int octave = (n / 12) - 1;
    return juce::String(names[n % 12]) + juce::String(octave);
}
float SplitPointMarker::xForNote(int midiNote) const {
    static constexpr int whiteSemitones[7] = { 0, 2, 4, 5, 7, 9, 11 };
    const float whiteWidth = getWidth() / 36.0f;
    const int relative = juce::jlimit(0, 72, midiNote - 36);
    const int octave = relative / 12, semitone = relative % 12;
    for (int i = 0; i < 7; ++i) {
        if (whiteSemitones[i] == semitone) return juce::jlimit(0.0f, static_cast<float>(getWidth()), (octave * 7 + i) * whiteWidth);
        if (i < 6 && whiteSemitones[i] < semitone && semitone < whiteSemitones[i + 1]) return juce::jlimit(0.0f, static_cast<float>(getWidth()), (octave * 7 + i + 0.5f) * whiteWidth);
    }
    return juce::jlimit(0.0f, static_cast<float>(getWidth()), semitone == 11 ? (octave * 7 + 7) * whiteWidth : 0.0f);
}
int SplitPointMarker::noteFromX(float x) const {
    static constexpr int whiteSemitones[7] = { 0, 2, 4, 5, 7, 9, 11 };
    const float whiteWidth = getWidth() / 36.0f;
    const float position = juce::jlimit(0.0f, 36.0f, x / juce::jmax(1.0f, whiteWidth));
    const int whiteBoundary = juce::jlimit(0, 35, static_cast<int>(std::floor(position)));
    const float fraction = position - whiteBoundary;
    if (fraction >= 0.25f && fraction <= 0.75f && whiteBoundary < 35) {
        const int octave = whiteBoundary / 7, degree = whiteBoundary % 7;
        if (degree != 2 && degree != 6) return 36 + octave * 12 + whiteSemitones[degree] + 1;
    }
    const int nearest = juce::jlimit(0, 35, static_cast<int>(std::round(position)));
    return juce::jlimit(36, 108, 36 + (nearest / 7) * 12 + whiteSemitones[nearest % 7]);
}
void SplitPointMarker::paint(juce::Graphics& g) {
    const float w = static_cast<float>(getWidth());
    const float h = static_cast<float>(getHeight());
    const float x0 = juce::jlimit(0.0f, w, xForNote(chordSplitNote));
    const float x1 = juce::jlimit(x0, w, xForNote(solo1Note));
    const float x2 = juce::jlimit(x1, w, xForNote(solo2Note));

    struct Zone {
        float x0, x1;
        juce::Colour fill;
        juce::Colour border;
        juce::String label;
    };
    const Zone zones[4] = {
        { 0.0f, x0, juce::Colour(0xff38bdf8), juce::Colour(0xff7dd3fc), "LEFT (CHORD)  C2-" + noteName(chordSplitNote - 1) },
        { x0,   x1, juce::Colour(0xfff59e0b), juce::Colour(0xfffcd34d), "MAIN  " + noteName(chordSplitNote) + "-" + noteName(solo1Note - 1) },
        { x1,   x2, juce::Colour(0xff34d399), juce::Colour(0xff6ee7b7), "INST 2  " + noteName(solo1Note) + "-" + noteName(solo2Note - 1) },
        { x2,   w,  juce::Colour(0xffa78bfa), juce::Colour(0xffc4b5fd), "INST 3  " + noteName(solo2Note) + "-C8" }
    };

    for (const auto& z : zones) {
        if (z.x1 - z.x0 <= 2.0f) continue;
        juce::Rectangle<float> r(z.x0 + 1.0f, 2.0f, juce::jmax(1.0f, z.x1 - z.x0 - 2.0f), h - 4.0f);
        g.setColour(z.fill.withAlpha(0.24f));
        g.fillRoundedRectangle(r, 4.0f);
        g.setColour(z.border.withAlpha(0.85f));
        g.drawRoundedRectangle(r, 4.0f, 1.2f);
        if (r.getWidth() > 48.0f) {
            g.setColour(juce::Colours::white.withAlpha(0.95f));
            g.setFont(juce::Font(juce::FontOptions(10.0f).withStyle("Bold")));
            g.drawText(z.label, r.reduced(6.0f, 0.0f).toNearestInt(), juce::Justification::centredLeft, true);
        }
    }

    auto drawHandle = [&](float x, juce::Colour c, int handleId) {
        const bool isActive = (activeHandle == handleId) && isMouseButtonDown();
        g.setColour(c);
        g.drawLine(x, 1.0f, x, h - 1.0f, isActive ? 3.0f : 2.0f);

        juce::Rectangle<float> grip(x - 10.0f, 2.0f, 20.0f, h - 4.0f);
        g.setColour(isActive ? c : c.withAlpha(0.92f));
        g.fillRoundedRectangle(grip, 3.0f);
        g.setColour(juce::Colour(0xff081018));
        g.setFont(juce::Font(juce::FontOptions(9.0f).withStyle("Bold")));
        g.drawText("||", grip.toNearestInt(), juce::Justification::centred);
    };

    drawHandle(x0, juce::Colour(0xff38bdf8), 0);
    drawHandle(x1, juce::Colour(0xfff59e0b), 1);
    drawHandle(x2, juce::Colour(0xff34d399), 2);
}
void SplitPointMarker::mouseDown(const juce::MouseEvent& e) {
    const float x = e.position.x;
    const float d0 = std::abs(x - xForNote(chordSplitNote));
    const float d1 = std::abs(x - xForNote(solo1Note));
    const float d2 = std::abs(x - xForNote(solo2Note));
    activeHandle = (d0 <= d1 && d0 <= d2) ? 0 : (d1 <= d2 ? 1 : 2);
    mouseDrag(e);
}
void SplitPointMarker::mouseDrag(const juce::MouseEvent& e) {
    const int n = noteFromX(e.position.x);
    if (activeHandle == 0) chordSplitNote = juce::jlimit(36, solo1Note - 1, n);
    else if (activeHandle == 1) solo1Note = juce::jlimit(chordSplitNote + 1, solo2Note - 1, n);
    else solo2Note = juce::jlimit(solo1Note + 1, 108, n);
    if (onChanged) onChanged(chordSplitNote, solo1Note, solo2Note);
    repaint();
}
void SplitPointMarker::mouseUp(const juce::MouseEvent&) {
    repaint();
}

FiveOctaveKeyboard::FiveOctaveKeyboard(std::function<void(int, bool)> noteCallback) : callback(std::move(noteCallback)) {
    setMouseCursor(juce::MouseCursor::PointingHandCursor);
}
void FiveOctaveKeyboard::setHighlightedPitchClasses(const std::array<bool, 12>& activePC, int splitNote) {
    chordPitchClasses = activePC;
    splitMidiNote = splitNote;
    repaint();
}
void FiveOctaveKeyboard::setKeySpan(int firstMidiNote, int whiteKeyCount) {
    firstNote = juce::jlimit(21, 60, firstMidiNote);
    numWhiteKeys = juce::jlimit(21, 52, whiteKeyCount);
    repaint();
}
int FiveOctaveKeyboard::getNoteAt(juce::Point<float> pos) const {
    auto area = getLocalBounds().toFloat();
    if (!area.contains(pos) || area.getWidth() <= 0.0f || area.getHeight() <= 0.0f) return -1;
    const int whiteKeyCount = juce::jmax(1, numWhiteKeys);
    const float whiteWidth = area.getWidth() / whiteKeyCount, blackWidth = whiteWidth * 0.58f, blackHeight = area.getHeight() * 0.62f;
    static constexpr bool hasBlackAfterWhite[7] = { true, true, false, true, true, true, false };
    static constexpr int whiteSemitones[7] = { 0, 2, 4, 5, 7, 9, 11 };
    const int column = juce::jlimit(0, whiteKeyCount - 1, static_cast<int>(pos.x / whiteWidth));
    for (int cand = juce::jmax(0, column - 1); cand <= juce::jmin(whiteKeyCount - 2, column); ++cand) {
        const int pc = cand % 7;
        if (!hasBlackAfterWhite[pc]) continue;
        const float keyStart = (cand + 1.0f) * whiteWidth - blackWidth * 0.5f;
        if (juce::Rectangle<float>(keyStart, 0.0f, blackWidth, blackHeight).contains(pos)) {
            const int blackOffset = pc == 0 ? 1 : pc == 1 ? 3 : pc == 3 ? 6 : pc == 4 ? 8 : 10;
            return juce::jlimit(21, 108, firstNote + (cand / 7) * 12 + blackOffset);
        }
    }
    return juce::jlimit(21, 108, firstNote + (column / 7) * 12 + whiteSemitones[column % 7]);
}
void FiveOctaveKeyboard::updateHeldNote(int newNote) {
    if (newNote == heldNote) return;
    if (heldNote >= 0 && callback) callback(heldNote, false);
    heldNote = newNote;
    if (heldNote >= 0 && callback) callback(heldNote, true);
    repaint();
}
void FiveOctaveKeyboard::paint(juce::Graphics& g) {
    auto area = getLocalBounds().toFloat();
    g.setColour(juce::Colour(0xff08090b)); g.fillRoundedRectangle(area, 5.0f);
    const int whiteKeyCount = juce::jmax(1, numWhiteKeys);
    const float whiteWidth = area.getWidth() / whiteKeyCount, blackWidth = whiteWidth * 0.58f, blackHeight = area.getHeight() * 0.62f;
    static constexpr int whiteSemitones[7] = { 0, 2, 4, 5, 7, 9, 11 };
    static constexpr bool hasBlackAfterWhite[7] = { true, true, false, true, true, true, false };

    for (int i = 0; i < whiteKeyCount; ++i) {
        const int note = juce::jlimit(21, 108, firstNote + (i / 7) * 12 + whiteSemitones[i % 7]);
        juce::Rectangle<float> key(i * whiteWidth, 0.0f, whiteWidth, area.getHeight());
        const bool inChord = (note < splitMidiNote) && chordPitchClasses[static_cast<size_t>(note % 12)];
        g.setColour(note == heldNote ? juce::Colour(0xffffb35c) : (inChord ? juce::Colour(0xff6ee7b7) : juce::Colour(0xfff0f0eb)));
        g.fillRect(key.reduced(0.5f, 0.0f));
        g.setColour(juce::Colour(0xff55585d)); g.drawRect(key, 0.7f);
        if (i % 7 == 0) {
            g.setColour(juce::Colour(0xff64748b));
            g.setFont(juce::Font(juce::FontOptions(9.0f)));
            g.drawText("C" + juce::String((note / 12) - 1), key.toNearestInt().withHeight(14).withY(getHeight() - 16), juce::Justification::centred);
        }
    }
    for (int i = 0; i < whiteKeyCount; ++i) {
        const int pc = i % 7;
        if (!hasBlackAfterWhite[pc]) continue;
        const int note = juce::jlimit(21, 108, firstNote + (i / 7) * 12 + (pc == 0 ? 1 : pc == 1 ? 3 : pc == 3 ? 6 : pc == 4 ? 8 : 10));
        const float x = (i + 1.0f) * whiteWidth - blackWidth * 0.5f;
        juce::Rectangle<float> key(x, 0.0f, blackWidth, blackHeight);
        const bool inChord = (note < splitMidiNote) && chordPitchClasses[static_cast<size_t>(note % 12)];
        g.setColour(note == heldNote ? juce::Colour(0xff38bdf8) : (inChord ? juce::Colour(0xff10b981) : juce::Colour(0xff17191d)));
        g.fillRoundedRectangle(key, 2.0f);
    }
}
void FiveOctaveKeyboard::mouseDown(const juce::MouseEvent& e) { updateHeldNote(getNoteAt(e.position)); }
void FiveOctaveKeyboard::mouseDrag(const juce::MouseEvent& e) { updateHeldNote(getNoteAt(e.position)); }
void FiveOctaveKeyboard::mouseUp(const juce::MouseEvent&) { updateHeldNote(-1); }
void FiveOctaveKeyboard::mouseExit(const juce::MouseEvent&) { updateHeldNote(-1); }

TyrosArrangerEditor::TyrosArrangerEditor(TyrosArrangerProcessor& p)
    : AudioProcessorEditor(&p), processor(p),
      pianoKeyboard([this](int note, bool isDown) { processor.handleVirtualKeyNote(note, isDown); }),
      pluginOpenButtons{
          juce::DrawableButton{"open0", juce::DrawableButton::ImageFitted},
          juce::DrawableButton{"open1", juce::DrawableButton::ImageFitted},
          juce::DrawableButton{"open2", juce::DrawableButton::ImageFitted},
          juce::DrawableButton{"open3", juce::DrawableButton::ImageFitted},
          juce::DrawableButton{"open4", juce::DrawableButton::ImageFitted},
          juce::DrawableButton{"open5", juce::DrawableButton::ImageFitted},
          juce::DrawableButton{"open6", juce::DrawableButton::ImageFitted},
          juce::DrawableButton{"open7", juce::DrawableButton::ImageFitted},
          juce::DrawableButton{"open8", juce::DrawableButton::ImageFitted},
          juce::DrawableButton{"open9", juce::DrawableButton::ImageFitted},
          juce::DrawableButton{"open10", juce::DrawableButton::ImageFitted},
          juce::DrawableButton{"open11", juce::DrawableButton::ImageFitted},
          juce::DrawableButton{"open12", juce::DrawableButton::ImageFitted},
          juce::DrawableButton{"open13", juce::DrawableButton::ImageFitted},
          juce::DrawableButton{"open14", juce::DrawableButton::ImageFitted},
          juce::DrawableButton{"open15", juce::DrawableButton::ImageFitted},
          juce::DrawableButton{"open16", juce::DrawableButton::ImageFitted},
          juce::DrawableButton{"open17", juce::DrawableButton::ImageFitted},
          juce::DrawableButton{"open18", juce::DrawableButton::ImageFitted}
      }
{
    for (int i = 0; i < 6; ++i) {
        panelMoveGrips[static_cast<size_t>(i)] = std::make_unique<PanelMoveGrip>([this, i](float dx, float dy) {
            const float uiScale = juce::jmin(getWidth() / 1600.0f, getHeight() / 700.0f);
            auto& r = panelBounds[static_cast<size_t>(i)];
            r.translate(dx / juce::jmax(0.01f, uiScale), dy / juce::jmax(0.01f, uiScale));
            r.setPosition(juce::jlimit(0.0f, 1600.0f - r.getWidth(), r.getX()), juce::jlimit(0.0f, 700.0f - r.getHeight(), r.getY()));
            resized(); repaint();
        });
        panelResizeGrips[static_cast<size_t>(i)] = std::make_unique<PanelResizeGrip>([this, i](float dx, float dy) {
            const float uiScale = juce::jmin(getWidth() / 1600.0f, getHeight() / 700.0f);
            auto& r = panelBounds[static_cast<size_t>(i)];
            static constexpr float minWidths[] = {250.0f, 1200.0f, 300.0f, 250.0f, 320.0f, 900.0f};
            static constexpr float minHeights[] = {180.0f, 180.0f, 150.0f, 180.0f, 48.0f, 90.0f};
            const auto idx = static_cast<size_t>(i);
            r.setSize(juce::jlimit(minWidths[idx], 1600.0f - r.getX(), r.getWidth() + dx / juce::jmax(0.01f, uiScale)),
                      juce::jlimit(minHeights[idx], 700.0f - r.getY(), r.getHeight() + dy / juce::jmax(0.01f, uiScale)));
            resized(); repaint();
        });
        addAndMakeVisible(*panelMoveGrips[static_cast<size_t>(i)]);
        addAndMakeVisible(*panelResizeGrips[static_cast<size_t>(i)]);
    }

    setResizable(true, true);
    setResizeLimits(1024, 560, 4096, 980);

    int initialWidth = 1600;
    if (auto* display = juce::Desktop::getInstance().getDisplays().getPrimaryDisplay()) {
        const auto workArea = display->userArea;
        if (workArea.getWidth() > 0 && workArea.getHeight() > 0) {
            const int widthByDesktop = juce::roundToInt(workArea.getWidth() * 0.92f);
            const int widthByHeight = juce::roundToInt(workArea.getHeight() * 0.90f * (1600.0f / 700.0f));
            initialWidth = juce::jlimit(1120, 2400, juce::jmin(widthByDesktop, widthByHeight));
        }
    }
    setSize(initialWidth, juce::roundToInt(initialWidth * (700.0f / 1600.0f)));
    setWantsKeyboardFocus(true);
    addKeyListener(this);
    setLookAndFeel(&paLookAndFeel);

    addAndMakeVisible(startStopBtn);
    startStopBtn.onClick = [this]() { processor.setPlaying(!processor.isPlaying.load()); };

    keyboardToggleBtn.onClick = [this]() {
        keyboardVisible = !keyboardVisible;
        keyboardToggleBtn.setButtonText(keyboardVisible ? "HIDE KEYBOARD" : "SHOW KEYBOARD");
        pianoKeyboard.setVisible(keyboardVisible);
        splitPointMarker.setVisible(keyboardVisible);
        panelMoveGrips[5]->setVisible(keyboardVisible);
        panelResizeGrips[5]->setVisible(keyboardVisible);
        if (keyboardVisible) {
            panelBounds[1] = {28.0f, 384.0f, 1544.0f, 158.0f};
            panelBounds[5] = {24.0f, 548.0f, 1552.0f, 142.0f};
        } else {
            panelBounds[1] = {28.0f, 384.0f, 1544.0f, 288.0f};
            panelBounds[5] = {24.0f, 546.0f, 1552.0f, 144.0f};
        }
        resized(); repaint();
    };
    addAndMakeVisible(keyboardToggleBtn);

    startModeSelector.addItem("START: BUTTON", 1);
    startModeSelector.addItem("HOLD TO PLAY", 2);
    startModeSelector.addItem("PLAY UNTIL STOP", 3);
    startModeSelector.setSelectedId(processor.arrangerStartMode.load() + 1, juce::dontSendNotification);
    startModeSelector.onChange = [this]() { processor.arrangerStartMode.store(startModeSelector.getSelectedId() - 1); };
    addAndMakeVisible(startModeSelector);

    tempoSlider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    tempoSlider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 64, 18);
    tempoSlider.setRange(40.0, 240.0, 1.0);
    tempoSlider.setValue(processor.tempoBPM.load());
    tempoSlider.onValueChange = [this]() { processor.tempoBPM.store(tempoSlider.getValue()); };
    addAndMakeVisible(tempoSlider);

    tempoLabel.setFont(juce::Font(juce::FontOptions(10.0f).withStyle("Bold")));
    tempoLabel.setColour(juce::Label::textColourId, juce::Colour(0xff9fb0c3));
    tempoLabel.setJustificationType(juce::Justification::centred);
    addAndMakeVisible(tempoLabel);

    splitPointMarker.setSplitPoints(processor.splitPoint.load(), processor.soloSplitPoint1.load(), processor.soloSplitPoint2.load());
    addAndMakeVisible(splitPointMarker);

    autoFillBtn.setToggleState(processor.autoFillIn.load(), juce::dontSendNotification);
    autoFillBtn.onClick = [this]() { processor.autoFillIn.store(autoFillBtn.getToggleState()); };
    addAndMakeVisible(autoFillBtn);

    dawSyncBtn.setToggleState(processor.dawSync.load(), juce::dontSendNotification);
    dawSyncBtn.onClick = [this]() { processor.dawSync.store(dawSyncBtn.getToggleState()); };
    addAndMakeVisible(dawSyncBtn);

    loadStyBtn.onClick = [this]() {
        fileChooser = std::make_unique<juce::FileChooser>("Select style (.sty / .pat / .mid)", juce::File{}, "*.sty;*.pat;*.mid;*.kar;*.PAT;*.STY");
        fileChooser->launchAsync(juce::FileBrowserComponent::openMode | juce::FileBrowserComponent::canSelectFiles,
            [this](const juce::FileChooser& fc) {
                auto file = fc.getResult();
                if (file.existsAsFile()) {
                    if (processor.styParser.loadFromFile(file)) {
                        processor.loadedStyleName = file.getFileName();
                        processor.loadedStylePath = file.getFullPathName();
                        refreshStyleTrackLabels();
                    } else {
                        processor.loadedStyleName = "Style load error";
                        juce::AlertWindow::showMessageBoxAsync(juce::MessageBoxIconType::WarningIcon, "Blad importu stylu",
                            "Failed to load style: " + file.getFileName() + "\nReason: " + processor.styParser.lastDiagnostic);
                    }
                }
            });
    };
    addAndMakeVisible(loadStyBtn);

    scanPluginsBtn.onClick = [this]() { triggerAsyncScan(); };
    addAndMakeVisible(scanPluginsBtn);
    vstOptionsBtn.onClick = [this]() { openVstOptionsDialog(); };
    addAndMakeVisible(vstOptionsBtn);
    scanStatusLabel.setFont(juce::Font(juce::FontOptions(9.5f).withStyle("Bold")));
    scanStatusLabel.setColour(juce::Label::textColourId, juce::Colour(0xff38bdf8));
    scanStatusLabel.setJustificationType(juce::Justification::centredLeft);
    addAndMakeVisible(scanStatusLabel);

    liveTrackLabel.setFont(juce::Font(juce::FontOptions(9.5f).withStyle("Bold")));
    liveTrackLabel.setColour(juce::Label::textColourId, juce::Colour(0xff9fb0c3));
    addAndMakeVisible(liveTrackLabel);
    static const char* liveNames[16] = {"T1","T2","T3","T4","T5","T6","T7","T8","RHY1","RHY2","BASS","CHD1","CHD2","PAD","PHR1","PHR2"};
    for (int i = 0; i < 16; ++i) liveTrackSelector.addItem(liveNames[i], i + 1);
    liveTrackSelector.setSelectedId(processor.liveInputTrack.load() + 1, juce::dontSendNotification);
    liveTrackSelector.onChange = [this]() {
        const int idx = liveTrackSelector.getSelectedId() - 1;
        if (idx >= 0 && idx < 16) processor.liveInputTrack.store(idx);
        recordArmBtn.setToggleState(processor.tracks[juce::jmax(0, idx)].recordArmed.load(), juce::dontSendNotification);
    };
    addAndMakeVisible(liveTrackSelector);

    recordArmBtn.onClick = [this]() {
        const int idx = juce::jlimit(0, 15, processor.liveInputTrack.load());
        processor.tracks[idx].recordArmed.store(recordArmBtn.getToggleState());
    };
    addAndMakeVisible(recordArmBtn);

    exportMidiBtn.setButtonText("MID");
    exportMidiBtn.onClick = [this]() {
        const int idx = juce::jlimit(0, 15, processor.liveInputTrack.load());
        fileChooser = std::make_unique<juce::FileChooser>("Save recorded MIDI", juce::File::getSpecialLocation(juce::File::userDocumentsDirectory).getChildFile("UniversalArranger-Track-" + juce::String(idx + 1) + ".mid"), "*.mid");
        fileChooser->launchAsync(juce::FileBrowserComponent::saveMode | juce::FileBrowserComponent::canSelectFiles,
            [this, idx](const juce::FileChooser& fc) {
                auto file = fc.getResult();
                if (file != juce::File{}) {
                    if (!file.hasFileExtension("mid")) file = file.withFileExtension("mid");
                    const bool ok = processor.exportRecordedMidi(idx, file);
                    juce::AlertWindow::showMessageBoxAsync(ok ? juce::MessageBoxIconType::InfoIcon : juce::MessageBoxIconType::WarningIcon,
                        "MIDI Export", ok ? "MIDI file saved." : "No recorded notes.");
                }
            });
    };
    addAndMakeVisible(exportMidiBtn);

    static const char* tNames[8] = { "T1", "T2", "T3", "T4", "T5", "T6", "T7", "T8" };
    for (int z = 0; z < 3; ++z) {
        for (int t = 0; t < 8; ++t)
            soloZoneSelectors[static_cast<size_t>(z)].addItem(tNames[t], t + 1);
        const int cur = juce::jlimit(0, 7, processor.soloZoneTrack[static_cast<size_t>(z)].load());
        soloZoneSelectors[static_cast<size_t>(z)].setSelectedId(cur + 1, juce::dontSendNotification);
        soloZoneSelectors[static_cast<size_t>(z)].onChange = [this, z]() {
            const int sel = soloZoneSelectors[static_cast<size_t>(z)].getSelectedId() - 1;
            if (sel >= 0 && sel < 8) {
                processor.soloZoneTrack[static_cast<size_t>(z)].store(sel);
                repaint();
            }
        };
        addAndMakeVisible(soloZoneSelectors[static_cast<size_t>(z)]);
    }
    for (int z = 0; z < 3; ++z) {
        auto& btn = layerEnableButtons[static_cast<size_t>(z)];
        btn.setButtonText("L" + juce::String(z + 1) + " ON");
        btn.setToggleState(processor.soloLayerEnabled[static_cast<size_t>(z)].load(), juce::dontSendNotification);
        btn.onClick = [this, z]() {
            const bool en = layerEnableButtons[static_cast<size_t>(z)].getToggleState();
            processor.soloLayerEnabled[static_cast<size_t>(z)].store(en);
            repaint();
        };
        addAndMakeVisible(btn);

        auto& pbtn = layerPluginButtons[static_cast<size_t>(z)];
        pbtn.setButtonText("VST");
        pbtn.onClick = [this, z]() {
            const int trk = juce::jlimit(0, 7, processor.soloZoneTrack[static_cast<size_t>(z)].load());
            openPluginMenuForTrack(trk);
        };
        addAndMakeVisible(pbtn);
    }
    addAndMakeVisible(pianoKeyboard);
    pianoKeyboard.setVisible(true);
    splitPointMarker.setVisible(true);
    panelMoveGrips[5]->setVisible(false);
    panelResizeGrips[5]->setVisible(false);

    static const char* secNames[12] = {"INTRO 1","INTRO 2","VAR 1","VAR 2","VAR 3","VAR 4","FILL 1","FILL 2","FILL 3","FILL 4","END 1","END 2"};
    for (int i = 0; i < 12; ++i) {
        sectionButtons[i].setButtonText(secNames[i]);
        sectionButtons[i].onClick = [this, i]() { processor.requestSection(static_cast<SectionType>(i)); };
        addAndMakeVisible(sectionButtons[i]);
    }

    static const char* trackNames[16] = {"T1","T2","T3","T4","T5","T6","T7","T8","RHY1","RHY2","BASS","CHD1","CHD2","PAD","PHR1","PHR2"};
    for (int i = 0; i < 16; ++i) {
        trackNameLabels[i].setText(trackNames[i], juce::dontSendNotification);
        trackNameLabels[i].setJustificationType(juce::Justification::centred);
        trackNameLabels[i].setFont(juce::Font(juce::FontOptions(8.5f).withStyle("Bold")));
        trackNameLabels[i].setColour(juce::Label::textColourId, juce::Colour(0xffdce8f5));
        addAndMakeVisible(trackNameLabels[i]);

        soloButtons[i].setButtonText("S");
        soloButtons[i].setToggleState(processor.tracks[i].solo.load(), juce::dontSendNotification);
        soloButtons[i].onClick = [this, i]() { processor.tracks[i].solo.store(soloButtons[i].getToggleState()); };
        addAndMakeVisible(soloButtons[i]);

        muteButtons[i].setButtonText("M");
        muteButtons[i].setToggleState(processor.tracks[i].muted.load(), juce::dontSendNotification);
        muteButtons[i].onClick = [this, i]() { processor.tracks[i].muted.store(muteButtons[i].getToggleState()); };
        addAndMakeVisible(muteButtons[i]);

        volSliders[i].setSliderStyle(juce::Slider::LinearVertical);
        volSliders[i].setTextBoxStyle(juce::Slider::NoTextBox, false, 0, 0);
        volSliders[i].setRange(0.0, 1.0, 1.0 / 127.0);
        volSliders[i].setValue(processor.tracks[i].volume.load());
        volSliders[i].onValueChange = [this, i]() {
            const double val = volSliders[i].getValue();
            processor.tracks[i].volume.store(static_cast<float>(val));
            activeVolPopupTrack = i;
            activeVolPopupValue = juce::jlimit(0, 127, juce::roundToInt(val * 127.0));
            const auto b = volSliders[i].getBounds().toFloat();
            activeVolPopupPos = {b.getCentreX(), b.getY() - 10.0f};
            lastVolDragMs = juce::Time::getMillisecondCounterHiRes();
            repaint();
        };
        addAndMakeVisible(volSliders[i]);

        octaveTransposeSelectors[i].addItem("- OCT", 1); octaveTransposeSelectors[i].addItem("0 OCT", 2); octaveTransposeSelectors[i].addItem("+ OCT", 3);
        const int shift = processor.tracks[i].octaveTranspose.load();
        octaveTransposeSelectors[i].setSelectedId(shift <= -12 ? 1 : (shift >= 12 ? 3 : 2), juce::dontSendNotification);
        octaveTransposeSelectors[i].onChange = [this, i]() {
            const int sel = octaveTransposeSelectors[i].getSelectedId();
            processor.tracks[i].octaveTranspose.store(sel == 1 ? -12 : (sel == 3 ? 12 : 0));
        };
        addAndMakeVisible(octaveTransposeSelectors[i]);

        pluginSelectButtons[i].setButtonText(processor.tracks[i].hostedPluginName);
        pluginSelectButtons[i].onClick = [this, i]() { openPluginMenuForTrack(i); };
        addAndMakeVisible(pluginSelectButtons[i]);

        auto normalImg = createSynthIconDrawable(juce::Colour(0xff9fb0c3));
        auto overImg   = createSynthIconDrawable(juce::Colour(0xff38bdf8));
        auto downImg   = createSynthIconDrawable(juce::Colour(0xff34d399));
        pluginOpenButtons[i].setImages(normalImg.get(), overImg.get(), downImg.get());
        pluginOpenButtons[i].setTooltip("Open VST plugin window on this track");
        pluginOpenButtons[i].onClick = [this, i]() { openPluginEditorForTrack(i); };
        addAndMakeVisible(pluginOpenButtons[i]);
    }

    refreshStyleTrackLabels();
    startTimerHz(15);
}

TyrosArrangerEditor::~TyrosArrangerEditor() {
    for (auto& window : pluginEditorWindows) window.reset();
    optionsWindow.reset();
    setLookAndFeel(nullptr);
    removeKeyListener(this);
}

void TyrosArrangerEditor::triggerAsyncScan() {
    scanPluginsBtn.setEnabled(false); scanPluginsBtn.setButtonText("SCANNING...");
    juce::Component::SafePointer<TyrosArrangerEditor> safeThis(this);
    juce::Thread::launch([safeThis]() {
        if (safeThis == nullptr) return;
        safeThis->processor.scanDefaultVst3Plugins();
        juce::MessageManager::callAsync([safeThis]() {
            if (safeThis == nullptr) return;
            safeThis->scanPluginsBtn.setEnabled(true); safeThis->scanPluginsBtn.setButtonText("SCAN VSTi");
            safeThis->scanPluginsBtn.setTooltip(safeThis->processor.lastPluginError);
        });
    });
}

void TyrosArrangerEditor::openVstOptionsDialog() {
    juce::Component::SafePointer<TyrosArrangerEditor> safeThis(this);
    optionsWindow = std::make_unique<VstPathsOptionsWindow>(processor, [safeThis]() { if (safeThis != nullptr) safeThis->triggerAsyncScan(); });
}

void TyrosArrangerEditor::openPluginEditorForTrack(int trackIndex) {
    if (trackIndex < 0 || trackIndex >= 16) return;
    auto* plugin = processor.tracks[trackIndex].pluginInstance.get();
    if (plugin == nullptr) return;
    if (pluginEditorWindows[trackIndex] == nullptr)
        pluginEditorWindows[trackIndex] = std::make_unique<HostedPluginEditorWindow>(*plugin, true);
    auto& window = pluginEditorWindows[trackIndex];
    if (!window->hasPluginEditor()) { window.reset(); return; }
    window->setPinned(true);
    window->setVisible(true);
    window->toFront(true);
}

void TyrosArrangerEditor::openPluginMenuForTrack(int trackIndex) {
    if (trackIndex < 0 || trackIndex >= 16) return;
    juce::PopupMenu menu;
    const bool hasPlugin = processor.tracks[trackIndex].pluginInstance != nullptr;
    menu.addItem(1, "Built-in sound (INT)", true, !hasPlugin);
    menu.addItem(3, "Open instrument window", hasPlugin);
    menu.addSeparator();
    std::vector<juce::PluginDescription> descs;
    for (const auto& desc : processor.knownPlugins.getTypes()) {
        if (!TyrosArrangerProcessor::isInstrumentPlugin(desc)) continue;
        const int id = 100 + static_cast<int>(descs.size());
        menu.addItem(id, desc.name + " [" + desc.pluginFormatName + "]", true, processor.tracks[trackIndex].hostedPluginName == desc.name && hasPlugin);
        descs.push_back(desc);
    }
    menu.showMenuAsync(juce::PopupMenu::Options().withTargetComponent(&pluginSelectButtons[trackIndex]),
        [this, trackIndex, descs = std::move(descs)](int result) {
            if (result == 1) { pluginEditorWindows[trackIndex].reset(); processor.clearPluginForTrack(trackIndex); pluginSelectButtons[trackIndex].setButtonText("INT"); return; }
            if (result == 3) { openPluginEditorForTrack(trackIndex); return; }
            if (result >= 100 && result - 100 < static_cast<int>(descs.size())) {
                const auto desc = descs[static_cast<size_t>(result - 100)];
                pluginEditorWindows[trackIndex].reset();
                pluginSelectButtons[trackIndex].setButtonText("...");
                juce::Component::SafePointer<TyrosArrangerEditor> safeThis(this);
                processor.loadPluginForTrack(trackIndex, desc, [safeThis, trackIndex, desc](bool ok, juce::String) {
                    if (safeThis != nullptr) {
                        safeThis->pluginSelectButtons[trackIndex].setButtonText(ok ? desc.name : "INT");
                        if (ok)
                            safeThis->openPluginEditorForTrack(trackIndex);
                    }
                });
            }
        });
}

juce::String TyrosArrangerEditor::getSectionName(SectionType s) const {
    switch (s) {
        case SectionType::Intro1: return "INTRO 1"; case SectionType::Intro2: return "INTRO 2";
        case SectionType::MainA:  return "MAIN A";  case SectionType::MainB:  return "MAIN B";
        case SectionType::MainC:  return "MAIN C";  case SectionType::MainD:  return "MAIN D";
        case SectionType::FillA:  return "FILL 1";  case SectionType::FillB:  return "FILL 2";
        case SectionType::FillC:  return "FILL 3";  case SectionType::FillD:  return "FILL 4";
        case SectionType::Outro1: return "END 1";   case SectionType::Outro2: return "END 2";
        default: return "-";
    }
}

int TyrosArrangerEditor::mapComputerKeyToNote(int keyCode) const {
    switch (juce::CharacterFunctions::toLowerCase(static_cast<juce::juce_wchar>(keyCode))) {
        case 'z': return 48; case 's': return 49; case 'x': return 50; case 'd': return 51;
        case 'c': return 52; case 'v': return 53; case 'g': return 54; case 'b': return 55;
        case 'h': return 56; case 'n': return 57; case 'j': return 58; case 'm': return 59;
        default: return -1;
    }
}

bool TyrosArrangerEditor::keyPressed(const juce::KeyPress& key, juce::Component*) {
    int note = mapComputerKeyToNote(key.getKeyCode());
    if (note >= 0 && pressedKeys.find(note) == pressedKeys.end()) { pressedKeys.insert(note); processor.handleVirtualKeyNote(note, true); return true; }
    return false;
}
bool TyrosArrangerEditor::keyStateChanged(bool, juce::Component*) {
    static const char* keys = "zsxdcvgbhnjm";
    for (int i = 0; keys[i] != 0; ++i) {
        int note = 48 + i;
        bool down = juce::KeyPress::isKeyCurrentlyDown(keys[i]) || juce::KeyPress::isKeyCurrentlyDown(juce::CharacterFunctions::toUpperCase(keys[i]));
        if (!down && pressedKeys.find(note) != pressedKeys.end()) { pressedKeys.erase(note); processor.handleVirtualKeyNote(note, false); }
    }
    return false;
}
void TyrosArrangerEditor::refreshStyleTrackLabels() {}

void TyrosArrangerEditor::timerCallback() {
    for (int i = 0; i < 16; ++i) {
        const bool hasPlugin = processor.tracks[i].pluginInstance != nullptr;
        pluginOpenButtons[i].setEnabled(hasPlugin);
        pluginOpenButtons[i].setAlpha(hasPlugin ? 1.0f : 0.35f);

        if (pluginSelectButtons[i].getButtonText() != processor.tracks[i].hostedPluginName)
            pluginSelectButtons[i].setButtonText(processor.tracks[i].hostedPluginName);
        if (muteButtons[i].getToggleState() != processor.tracks[i].muted.load())
            muteButtons[i].setToggleState(processor.tracks[i].muted.load(), juce::dontSendNotification);
        if (soloButtons[i].getToggleState() != processor.tracks[i].solo.load())
            soloButtons[i].setToggleState(processor.tracks[i].solo.load(), juce::dontSendNotification);
        if (std::abs(volSliders[i].getValue() - processor.tracks[i].volume.load()) > 0.001)
            volSliders[i].setValue(processor.tracks[i].volume.load(), juce::dontSendNotification);
        const int shift = processor.tracks[i].octaveTranspose.load();
        const int id = shift <= -12 ? 1 : (shift >= 12 ? 3 : 2);
        if (octaveTransposeSelectors[i].getSelectedId() != id)
            octaveTransposeSelectors[i].setSelectedId(id, juce::dontSendNotification);

        const float amp = juce::jmax(0.0f, processor.tracks[i].outputLevel.load());
        const float db = amp > 0.000001f ? 20.0f * std::log10(amp) : -72.0f;
        const float level = juce::jlimit(0.0f, 1.0f, (db + 54.0f) / 54.0f);
        meterPeakHold[static_cast<size_t>(i)] = juce::jmax(level, meterPeakHold[static_cast<size_t>(i)] - 0.012f);
    }

    if (activeVolPopupTrack >= 0 && (juce::Time::getMillisecondCounterHiRes() - lastVolDragMs) > 900.0) {
        activeVolPopupTrack = -1;
    }

    std::array<bool, 12> activePC{};
    if (processor.currentChord.valid) {
        const int r = ((processor.currentChord.root % 12) + 12) % 12;
        activePC[static_cast<size_t>(r)] = true;
        activePC[static_cast<size_t>((r + 4) % 12)] = true;
        activePC[static_cast<size_t>((r + 7) % 12)] = true;
    }
    pianoKeyboard.setHighlightedPitchClasses(activePC, processor.splitPoint.load());

    if (std::abs(tempoSlider.getValue() - processor.tempoBPM.load()) > 0.01)
        tempoSlider.setValue(processor.tempoBPM.load(), juce::dontSendNotification);
    if (startModeSelector.getSelectedId() != processor.arrangerStartMode.load() + 1)
        startModeSelector.setSelectedId(processor.arrangerStartMode.load() + 1, juce::dontSendNotification);
    splitPointMarker.setSplitPoints(processor.splitPoint.load(), processor.soloSplitPoint1.load(), processor.soloSplitPoint2.load());
    autoFillBtn.setToggleState(processor.autoFillIn.load(), juce::dontSendNotification);
    dawSyncBtn.setToggleState(processor.dawSync.load(), juce::dontSendNotification);
    for (int i = 0; i < 12; ++i)
        sectionButtons[i].getProperties().set("activeSection", static_cast<int>(processor.currentSection) == i);
    if (processor.isScanningPlugins.load()) {
        const auto cur = processor.getCurrentScanningPlugin();
        scanStatusLabel.setText(cur.isNotEmpty() ? ("SCAN: " + cur) : "SCANNING...", juce::dontSendNotification);
        scanStatusLabel.setColour(juce::Label::textColourId, juce::Colour(0xfff59e0b));
    } else if (processor.lastPluginError.isNotEmpty()) {
        scanStatusLabel.setText(processor.lastPluginError, juce::dontSendNotification);
        scanStatusLabel.setColour(juce::Label::textColourId, juce::Colour(0xff34d399));
    } else {
        scanStatusLabel.setText("", juce::dontSendNotification);
    }
    startStopBtn.getProperties().set("activeSection", processor.isPlaying.load());
    repaint();
}

void TyrosArrangerEditor::paint(juce::Graphics& g) {
    const float virtH = keyboardVisible ? 930.0f : 700.0f;
    const float scale = juce::jmin(getWidth() / 1600.0f, getHeight() / virtH);
    const float ox = (getWidth() - 1600.0f * scale) * 0.5f, oy = (getHeight() - virtH * scale) * 0.5f;
    g.addTransform(juce::AffineTransform(scale, 0.0f, ox, 0.0f, scale, oy));

    // Outer chassis & brushed aluminum side cheeks
    g.fillAll(juce::Colour(0xff080a0e));
    juce::ColourGradient chassisGrad(juce::Colour(0xff2c3138), 0.0f, 0.0f, juce::Colour(0xff14181d), 0.0f, 700.0f, false);
    g.setGradientFill(chassisGrad);
    g.fillRoundedRectangle(10.0f, 8.0f, 1580.0f, 684.0f, 14.0f);

    // Silver side panels
    for (float sx : { 10.0f, 1546.0f }) {
        juce::ColourGradient cheek(juce::Colour(0xffd0d6de), sx, 0.0f, juce::Colour(0xff5b636e), sx + 44.0f, 0.0f, false);
        g.setGradientFill(cheek);
        g.fillRoundedRectangle(sx, 8.0f, 44.0f, 412.0f, 8.0f);
    }

    // Brushed metal horizontal streaks on upper panel
    const juce::Rectangle<float> upperPanel(54.0f, 14.0f, 1492.0f, 398.0f);
    juce::ColourGradient metalBg(juce::Colour(0xff3a4048), upperPanel.getX(), upperPanel.getY(),
                                 juce::Colour(0xff1a1e24), upperPanel.getX(), upperPanel.getBottom(), false);
    g.setGradientFill(metalBg);
    g.fillRoundedRectangle(upperPanel, 6.0f);
    g.setColour(juce::Colours::white.withAlpha(0.035f));
    for (int y = 18; y < 406; y += 3)
        g.drawHorizontalLine(y, 58.0f, 1542.0f);
    g.setColour(juce::Colour(0xff6b7480));
    g.drawRoundedRectangle(upperPanel, 6.0f, 1.2f);

    // Brand logo GALAXY HUNTER
    g.setColour(juce::Colour(0xfff1f5f9));
    g.setFont(juce::Font(juce::FontOptions(22.0f).withStyle("Bold")));
    g.drawText("GALAXY HUNTER", 104, 24, 260, 32, juce::Justification::left);
    g.setColour(juce::Colour(0xff38bdf8));
    g.drawRoundedRectangle(72.0f, 27.0f, 24.0f, 24.0f, 5.0f, 1.8f);
    g.drawLine(76.0f, 39.0f, 92.0f, 39.0f, 1.8f);

    // Top LED strip (14 indicator bars)
    for (int i = 0; i < 14; ++i) {
        const float lx = 516.0f + i * 38.0f;
        const bool lit = (i == 5 || i == 6 || i == 8) || (processor.isPlaying.load() && (i % 4 == 0));
        g.setColour(juce::Colour(0xff0b0f14));
        g.fillRoundedRectangle(lx, 26.0f, 22.0f, 10.0f, 3.0f);
        g.setColour(lit ? juce::Colour(0xff38bdf8) : juce::Colour(0xff334155));
        g.fillRoundedRectangle(lx + 3.0f, 29.0f, 16.0f, 4.0f, 2.0f);
    }

    // Left menu buttons: GLOBAL / MEDIA / SETTINGS / EXIT
    static const char* leftMenuLabels[4] = { "GLOBAL", "MEDIA", "SETTINGS", "EXIT" };
    for (int i = 0; i < 4; ++i) {
        const auto r = leftMenuRects[static_cast<size_t>(i)];
        g.setColour(juce::Colour(0xff181d24));
        g.fillRoundedRectangle(r, 4.0f);
        g.setColour(juce::Colour(0xff64748b));
        g.drawRoundedRectangle(r, 4.0f, 1.1f);
        g.setColour(juce::Colour(0xffe2e8f0));
        g.setFont(juce::Font(juce::FontOptions(10.0f).withStyle("Bold")));
        g.drawText(leftMenuLabels[i], r.toNearestInt(), juce::Justification::centred);
    }

    // MODE selector (SONG / STYLE / MIXER)
    g.setColour(juce::Colour(0xffcbd5e1));
    g.setFont(juce::Font(juce::FontOptions(9.5f).withStyle("Bold")));
    g.drawText("MODE", 242, 62, 130, 14, juce::Justification::centred);
    static const char* modeNames[3] = { "SONG", "STYLE", "MIXER" };
    for (int i = 0; i < 3; ++i) {
        const auto r = modeRects[static_cast<size_t>(i)];
        const bool active = (activeModeTab == i);
        g.setColour(active ? juce::Colour(0xff142c44) : juce::Colour(0xff171c23));
        g.fillRoundedRectangle(r, 4.0f);
        g.setColour(active ? juce::Colour(0xff38bdf8) : juce::Colour(0xff475569));
        g.drawRoundedRectangle(r, 4.0f, active ? 1.5f : 1.0f);
        g.setColour(active ? juce::Colour(0xff7dd3fc) : juce::Colour(0xffcbd5e1));
        g.setFont(juce::Font(juce::FontOptions(9.5f).withStyle("Bold")));
        g.drawText(modeNames[i], r.toNearestInt(), juce::Justification::centred);
    }

    auto drawBlueKnob = [&](float cx, float cy, float rad, float norm, const juce::String& label) {
        g.setColour(juce::Colour(0xff0a0d12));
        g.fillEllipse(cx - rad - 3.0f, cy - rad - 3.0f, (rad + 3.0f) * 2.0f, (rad + 3.0f) * 2.0f);
        juce::ColourGradient kg(juce::Colour(0xff475569), cx - rad, cy - rad, juce::Colour(0xff0f172a), cx + rad, cy + rad, false);
        g.setGradientFill(kg);
        g.fillEllipse(cx - rad, cy - rad, rad * 2.0f, rad * 2.0f);
        const float startA = juce::MathConstants<float>::pi * 0.75f;
        const float endA = juce::MathConstants<float>::pi * 2.25f;
        const float ang = startA + juce::jlimit(0.0f, 1.0f, norm) * (endA - startA);
        juce::Path arc;
        arc.addCentredArc(cx, cy, rad + 4.5f, rad + 4.5f, 0.0f, startA, ang, true);
        g.setColour(juce::Colour(0xff38bdf8));
        g.strokePath(arc, juce::PathStrokeType(2.2f));
        g.drawLine(cx, cy, cx + std::cos(ang) * rad * 0.78f, cy + std::sin(ang) * rad * 0.78f, 2.2f);
        g.setColour(juce::Colour(0xffe2e8f0));
        g.setFont(juce::Font(juce::FontOptions(8.5f).withStyle("Bold")));
        g.drawText(label, static_cast<int>(cx - rad - 16), static_cast<int>(cy - rad - 18), static_cast<int>((rad + 16) * 2), 14, juce::Justification::centred);
    };

    juce::ignoreUnused(drawBlueKnob);
    // Compact PLAYER 1 / PLAYER 2 status (unused rotary knobs removed)
    auto drawPlayerBox = [&](float x, const juce::String& title) {
        g.setColour(juce::Colour(0xffcbd5e1));
        g.setFont(juce::Font(juce::FontOptions(9.5f).withStyle("Bold")));
        g.drawText(title, static_cast<int>(x), 214, 120, 14, juce::Justification::left);
        g.setColour(juce::Colour(0xff060b12));
        g.fillRoundedRectangle(x + 20.0f, 234.0f, 118.0f, 54.0f, 5.0f);
        g.setColour(juce::Colour(0xff1e3a5f));
        g.drawRoundedRectangle(x + 20.0f, 234.0f, 118.0f, 54.0f, 5.0f, 1.2f);
        g.setColour(juce::Colour(0xff7dd3fc));
        g.setFont(juce::Font(juce::FontOptions(11.0f).withStyle("Bold")));
        g.drawText(processor.isPlaying.load() ? "PLAYING" : "STANDBY", static_cast<int>(x + 26.0f), 240, 106, 18, juce::Justification::centred);
        g.setColour(juce::Colour(0xffe2e8f0));
        g.setFont(juce::Font(juce::FontOptions(10.0f)));
        g.drawText("BPM " + juce::String(static_cast<int>(processor.tempoBPM.load())), static_cast<int>(x + 26.0f), 262, 106, 18, juce::Justification::centred);
    };
    drawPlayerBox(72.0f, "PLAYER 1");
    drawPlayerBox(242.0f, "PLAYER 2");

    // SCREEN 1 (Left Dual Display: Style / Part / Variation matrix)
    const juce::Rectangle<float> scr1(430.0f, 70.0f, 376.0f, 326.0f);
    g.setColour(juce::Colour(0xff050911));
    g.fillRoundedRectangle(scr1, 8.0f);
    g.setColour(juce::Colour(0xff334155));
    g.drawRoundedRectangle(scr1, 8.0f, 2.0f);

    // Top bar inside Screen 1
    g.setColour(juce::Colour(0xff0d1f36));
    g.fillRoundedRectangle(scr1.getX() + 4.0f, scr1.getY() + 4.0f, scr1.getWidth() - 8.0f, 26.0f, 5.0f);
    g.setColour(juce::Colour(0xff38bdf8));
    g.fillRoundedRectangle(scr1.getX() + 10.0f, scr1.getY() + 8.0f, 20.0f, 18.0f, 3.0f);
    g.setColour(juce::Colours::white);
    g.setFont(juce::Font(juce::FontOptions(11.0f).withStyle("Bold")));
    g.drawText("Style: " + processor.loadedStyleName, static_cast<int>(scr1.getX() + 36.0f), static_cast<int>(scr1.getY() + 7.0f), 220, 20, juce::Justification::left, true);
    g.drawText(juce::String(static_cast<int>(processor.tempoBPM.load())), static_cast<int>(scr1.getRight() - 62.0f), static_cast<int>(scr1.getY() + 7.0f), 40, 20, juce::Justification::right);

    // Featured style card
    const juce::Rectangle<float> heroCard(scr1.getX() + 10.0f, scr1.getY() + 36.0f, scr1.getWidth() - 20.0f, 64.0f);
    juce::ColourGradient heroGrad(juce::Colour(0xff132e4f), heroCard.getX(), heroCard.getY(), juce::Colour(0xff081220), heroCard.getRight(), heroCard.getBottom(), false);
    g.setGradientFill(heroGrad);
    g.fillRoundedRectangle(heroCard, 6.0f);
    g.setColour(juce::Colour(0xff2563eb).withAlpha(0.7f));
    g.drawRoundedRectangle(heroCard, 6.0f, 1.0f);
    g.setColour(juce::Colours::white);
    g.setFont(juce::Font(juce::FontOptions(15.0f).withStyle("Bold")));
    g.drawText("Big Band Swing", static_cast<int>(heroCard.getX() + 106.0f), static_cast<int>(heroCard.getY() + 10.0f), 230, 24, juce::Justification::left);
    g.setColour(juce::Colour(0xff93c5fd));
    g.setFont(juce::Font(juce::FontOptions(11.0f)));
    g.drawText("Jazz Swing  •  " + getSectionName(processor.currentSection), static_cast<int>(heroCard.getX() + 106.0f), static_cast<int>(heroCard.getY() + 33.0f), 230, 18, juce::Justification::left);

    // 3x4 Part & Variation tiles
    static const char* tileLabels[12] = {
        "Part 1\nSwing", "Part 2\nFunk", "Part 3\nLatin", "Part 4\nBallad",
        "Variation 1\nJazz", "Variation 2\nBlues", "Variation 3\nSoul", "Variation 4\nBossa",
        "Variation 5\nTango", "Variation 6\nCha Cha", "Variation 7\nSamba", "Variation 8\nMarch"
    };
    for (int i = 0; i < 12; ++i) {
        const auto r = partTiles[static_cast<size_t>(i)];
        const bool sel = (i == selectedPartSlot) || (i >= 4 && (i - 4) == selectedVariationSlot);
        g.setColour(sel ? juce::Colour(0xff1d4ed8) : juce::Colour(0xff0f2238));
        g.fillRoundedRectangle(r, 4.0f);
        g.setColour(sel ? juce::Colour(0xff60a5fa) : juce::Colour(0xff1e3a5f));
        g.drawRoundedRectangle(r, 4.0f, 1.0f);
        g.setColour(juce::Colours::white);
        g.setFont(juce::Font(juce::FontOptions(10.0f).withStyle("Bold")));
        g.drawFittedText(tileLabels[i], r.toNearestInt().reduced(2), juce::Justification::centred, 2);
    }

    // Bottom tabs in Screen 1
    static const char* tabNames[7] = { "Style", "Fill", "Intro", "Ending", "Break", "Effects", "Settings" };
    for (int i = 0; i < 7; ++i) {
        const auto r = screenTabs[static_cast<size_t>(i)];
        const bool active = (activeScreenTab == i);
        g.setColour(active ? juce::Colour(0xff2563eb) : juce::Colour(0xff0b1726));
        g.fillRoundedRectangle(r, 3.0f);
        g.setColour(juce::Colour(0xffe2e8f0));
        g.setFont(juce::Font(juce::FontOptions(9.0f).withStyle("Bold")));
        g.drawText(tabNames[i], r.toNearestInt(), juce::Justification::centred);
    }

    // SCREEN 2 (Right Dual Display: 8-track bank mixer with switch SOLO T1..T8 / STYLE RHY1..PHR2)
    const juce::Rectangle<float> scr2(818.0f, 70.0f, 720.0f, 326.0f);
    g.setColour(juce::Colour(0xff050911));
    g.fillRoundedRectangle(scr2, 8.0f);
    g.setColour(juce::Colour(0xff334155));
    g.drawRoundedRectangle(scr2, 8.0f, 2.0f);
    g.setColour(juce::Colour(0xff0d1f36));
    g.fillRoundedRectangle(scr2.getX() + 4.0f, scr2.getY() + 4.0f, scr2.getWidth() - 8.0f, 28.0f, 5.0f);

    // Bank switch button inside Screen 2 header
    g.setColour(mixerBankMode == 0 ? juce::Colour(0xff0284c7) : juce::Colour(0xffd97706));
    g.fillRoundedRectangle(mixerBankSwitchRect, 4.0f);
    g.setColour(juce::Colours::white);
    g.setFont(juce::Font(juce::FontOptions(10.5f).withStyle("Bold")));
    g.drawText(mixerBankMode == 0 ? "BANK: SOLO (T1-T8)" : "BANK: STYLE (RHY1-PHR2)",
               mixerBankSwitchRect.toNearestInt(), juce::Justification::centred);

    static const char* soloBankNames[8]  = { "T1", "T2", "T3", "T4", "T5", "T6", "T7", "T8" };
    static const char* styleBankNames[8] = { "RHY1", "RHY2", "BASS", "CHD1", "CHD2", "PAD", "PHR1", "PHR2" };
    const int baseTrk = (mixerBankMode == 0) ? 0 : 8;
    const float colW = (scr2.getWidth() - 24.0f) / 8.0f;

    for (int i = 0; i < 8; ++i) {
        const int trk = baseTrk + i;
        const float cx = scr2.getX() + 12.0f + i * colW;
        const juce::Rectangle<float> slot(cx + 4.0f, scr2.getY() + 40.0f, colW - 8.0f, scr2.getHeight() - 52.0f);
        g.setColour(juce::Colour(0xff0c1624));
        g.fillRoundedRectangle(slot, 5.0f);
        g.setColour(juce::Colour(0xff1e3a5f));
        g.drawRoundedRectangle(slot, 5.0f, 1.0f);

        const char* label = (mixerBankMode == 0) ? soloBankNames[i] : styleBankNames[i];
        g.setColour(juce::Colour(0xffe2e8f0));
        g.setFont(juce::Font(juce::FontOptions(10.5f).withStyle("Bold")));
        g.drawText(label, static_cast<int>(slot.getX()), static_cast<int>(slot.getY() + 4.0f), static_cast<int>(slot.getWidth()), 18, juce::Justification::centred);

        const juce::Rectangle<float> meter(slot.getCentreX() - 10.0f, slot.getY() + 26.0f, 20.0f, slot.getHeight() - 62.0f);
        g.setColour(juce::Colour(0xff060a10));
        g.fillRoundedRectangle(meter, 4.0f);
        const float vol = processor.tracks[trk].volume.load();
        const float amp = juce::jmax(0.0f, processor.tracks[trk].outputLevel.load());
        const float meterNorm = juce::jlimit(0.0f, 1.0f, vol * (0.35f + amp * 2.5f));
        const float fillH = meter.getHeight() * meterNorm;
        juce::ColourGradient meterGrad(juce::Colour(0xffef4444), meter.getX(), meter.getY(), juce::Colour(0xff22c55e), meter.getX(), meter.getBottom(), false);
        meterGrad.clearColours();
        meterGrad.addColour(0.0, juce::Colour(0xffef4444));
        meterGrad.addColour(0.35, juce::Colour(0xffeab308));
        meterGrad.addColour(1.0, juce::Colour(0xff22c55e));
        g.setGradientFill(meterGrad);
        g.fillRoundedRectangle(meter.getX() + 3.0f, meter.getBottom() - fillH, meter.getWidth() - 6.0f, fillH, 2.0f);

        const float thumbY = meter.getBottom() - meter.getHeight() * vol;
        g.setColour(juce::Colour(0xff38bdf8));
        g.fillRoundedRectangle(meter.getX() - 4.0f, thumbY - 5.0f, meter.getWidth() + 8.0f, 10.0f, 3.0f);

        g.setColour(juce::Colours::white);
        g.setFont(juce::Font(juce::FontOptions(10.0f).withStyle("Bold")));
        g.drawText(juce::String(juce::roundToInt(vol * 100.0f)), static_cast<int>(slot.getX()), static_cast<int>(slot.getBottom() - 24.0f), static_cast<int>(slot.getWidth()), 20, juce::Justification::centred);
    }

    // Performance toggles (ARPEGGIO, HARMONY, DRUM SET, TRANSPOSE, OCTAVE, SPLIT, LOWER, UPPER, DUAL, HOLD)
    static const char* perfLabels[10] = { "ARPEGGIO", "HARMONY", "DRUM SET", "TRANSPOSE", "OCTAVE", "SPLIT", "LOWER", "UPPER", "DUAL", "HOLD" };
    for (int i = 0; i < 10; ++i) {
        const auto r = perfToggleRects[static_cast<size_t>(i)];
        const bool on = perfToggles[static_cast<size_t>(i)];
        g.setColour(on ? juce::Colour(0xff13314a) : juce::Colour(0xff161b22));
        g.fillRoundedRectangle(r, 4.0f);
        g.setColour(on ? juce::Colour(0xff38bdf8) : juce::Colour(0xff475569));
        g.drawRoundedRectangle(r, 4.0f, 1.1f);
        g.setColour(on ? juce::Colour(0xff7dd3fc) : juce::Colour(0xffcbd5e1));
        g.setFont(juce::Font(juce::FontOptions(8.8f).withStyle("Bold")));
        g.drawText(perfLabels[i], r.toNearestInt(), juce::Justification::centred);
    }

    // Hardware transport & section bar above keyboard
    const juce::Rectangle<float> barRect(54.0f, 412.0f, 1492.0f, 64.0f);
    g.setColour(juce::Colour(0xff12161c));
    g.fillRoundedRectangle(barRect, 5.0f);
    g.setColour(juce::Colour(0xff475569));
    g.drawRoundedRectangle(barRect, 5.0f, 1.0f);

    g.setColour(juce::Colour(0xffcbd5e1));
    g.setFont(juce::Font(juce::FontOptions(9.0f).withStyle("Bold")));
    g.drawText("INTRO", 180, 415, 130, 12, juce::Justification::centred);
    g.drawText("VARIATION", 332, 415, 196, 12, juce::Justification::centred);
    g.drawText("BREAK", 548, 415, 56, 12, juce::Justification::centred);
    g.drawText("ENDING", 622, 415, 114, 12, juce::Justification::centred);
    g.drawText("START / STOP", 1054, 415, 96, 12, juce::Justification::centred);
    g.drawText("TEMPO", 1418, 415, 110, 12, juce::Justification::centred);

    g.setColour(juce::Colour(0xff1d242e));
    g.fillRoundedRectangle(breakBtnRect, 4.0f);
    g.setColour(juce::Colour(0xff64748b));
    g.drawRoundedRectangle(breakBtnRect, 4.0f, 1.0f);
    g.setColour(juce::Colours::white);
    g.drawText("-", breakBtnRect.toNearestInt(), juce::Justification::centred);

    auto drawMiniCtrl = [&](juce::Rectangle<float> r, const juce::String& t, bool active = false) {
        g.setColour(active ? juce::Colour(0xff0f3d66) : juce::Colour(0xff181e27));
        g.fillRoundedRectangle(r, 4.0f);
        g.setColour(active ? juce::Colour(0xff38bdf8) : juce::Colour(0xff475569));
        g.drawRoundedRectangle(r, 4.0f, active ? 1.5f : 1.0f);
        g.setColour(active ? juce::Colour(0xff7dd3fc) : juce::Colour(0xffe2e8f0));
        g.setFont(juce::Font(juce::FontOptions(9.0f).withStyle("Bold")));
        g.drawText(t, r.toNearestInt(), juce::Justification::centred);
    };
    drawMiniCtrl(transportPrevRect, "|<");
    drawMiniCtrl(transportNextRect, ">|");
    drawMiniCtrl(transportPlayRect, ">", processor.isPlaying.load());
    drawMiniCtrl(transportStopRect, "[]");
    drawMiniCtrl(transportRecRect, "REC");
    drawMiniCtrl(syncStartRect, "SYNC");
    drawMiniCtrl(fadeRect, "FADE");
    drawMiniCtrl(resetRect, "RESET");
    drawMiniCtrl(tapTempoRect, "TAP");
    drawMiniCtrl(tempoMinusRect, "-");
    drawMiniCtrl(tempoPlusRect, "+");

    // Left pitch & mod wheels beside keyboard
    const juce::Rectangle<float> wheelBay(14.0f, 476.0f, 128.0f, 214.0f);
    juce::ColourGradient wbGrad(juce::Colour(0xff2c3138), wheelBay.getX(), wheelBay.getY(), juce::Colour(0xff11151b), wheelBay.getRight(), wheelBay.getBottom(), false);
    g.setGradientFill(wbGrad);
    g.fillRoundedRectangle(wheelBay, 8.0f);
    for (int w = 0; w < 2; ++w) {
        const float wx = 32.0f + w * 54.0f;
        g.setColour(juce::Colour(0xff070a0e));
        g.fillRoundedRectangle(wx, 506.0f, 36.0f, 168.0f, 5.0f);
        g.setColour(juce::Colour(0xff38bdf8));
        g.fillRoundedRectangle(wx + 3.0f, 580.0f, 30.0f, 18.0f, 3.0f);
        g.setColour(juce::Colour(0xffcbd5e1));
        g.setFont(juce::Font(juce::FontOptions(9.0f).withStyle("Bold")));
        g.drawText(w == 0 ? "PITCH" : "MOD", static_cast<int>(wx - 4), 486, 44, 14, juce::Justification::centred);
    }

    // Solo Zones routing summary (LEFT = STYLE CHORDS ONLY; Zones 1-3 = T1..T8 only)
    for (int z = 0; z < 3; ++z) {
        const auto zb = soloZoneBoxes[static_cast<size_t>(z)];
        const int trk = juce::jlimit(0, 7, processor.soloZoneTrack[static_cast<size_t>(z)].load());
        const auto instName = processor.tracks[trk].hostedPluginName;
        g.setColour(juce::Colour(0xff0d1520));
        g.fillRoundedRectangle(zb, 5.0f);
        g.setColour(z == 0 ? juce::Colour(0xfff59e0b) : (z == 1 ? juce::Colour(0xff34d399) : juce::Colour(0xffa78bfa)));
        g.drawRoundedRectangle(zb, 5.0f, 1.2f);
        g.setColour(juce::Colour(0xffe2e8f0));
        g.setFont(juce::Font(juce::FontOptions(10.0f).withStyle("Bold")));
        g.drawText("ZONE " + juce::String(z + 1) + " -> T" + juce::String(trk + 1) + " (" + instName + ")",
                   zb.toNearestInt().reduced(8, 2), juce::Justification::centredLeft, true);
    }

    // T1..T8 mixer strip backdrop
    const float stripY = keyboardVisible ? 536.0f : 486.0f;
    g.setColour(juce::Colour(0xff0e131a));
    g.fillRoundedRectangle(54.0f, stripY, 1492.0f, 148.0f, 6.0f);
    g.setColour(juce::Colour(0xff334155));
    g.drawRoundedRectangle(54.0f, stripY, 1492.0f, 148.0f, 6.0f, 1.0f);

    // Chord readout pill above keyboard left corner
    g.setColour(juce::Colour(0xff34d399));
    g.setFont(juce::Font(juce::FontOptions(12.0f).withStyle("Bold")));
    g.drawText("CHORD: " + processor.currentChord.name, 148, 456, 220, 18, juce::Justification::left);
}

void TyrosArrangerEditor::paintOverChildren(juce::Graphics& g) {
    const float scale = juce::jmin(getWidth() / 1600.0f, getHeight() / 700.0f);
    const float ox = (getWidth() - 1600.0f * scale) * 0.5f, oy = (getHeight() - 700.0f * scale) * 0.5f;
    g.addTransform(juce::AffineTransform(scale, 0.0f, ox, 0.0f, scale, oy));

    if (activeVolPopupTrack >= 0) {
        const float vx = juce::jlimit(60.0f, 1540.0f, (activeVolPopupPos.x - ox) / juce::jmax(0.01f, scale));
        const float vy = juce::jlimit(40.0f, 660.0f, (activeVolPopupPos.y - oy) / juce::jmax(0.01f, scale));
        juce::Rectangle<float> badge(vx - 22.0f, vy - 22.0f, 44.0f, 22.0f);
        g.setColour(juce::Colour(0xff06101a).withAlpha(0.96f));
        g.fillRoundedRectangle(badge, 5.0f);
        g.setColour(juce::Colour(0xff38bdf8));
        g.drawRoundedRectangle(badge, 5.0f, 1.4f);
        g.setColour(juce::Colour(0xffe0f2fe));
        g.setFont(juce::Font(juce::FontOptions(12.0f).withStyle("Bold")));
        g.drawText(juce::String(activeVolPopupValue), badge.toNearestInt(), juce::Justification::centred);
    }
}

void TyrosArrangerEditor::mouseDown(const juce::MouseEvent& e) {
    const float scale = juce::jmin(getWidth() / 1600.0f, getHeight() / 700.0f);
    const float ox = (getWidth() - 1600.0f * scale) * 0.5f, oy = (getHeight() - 700.0f * scale) * 0.5f;
    const juce::Point<float> p((e.position.x - ox) / juce::jmax(0.01f, scale),
                               (e.position.y - oy) / juce::jmax(0.01f, scale));

    for (int i = 0; i < 3; ++i)
        if (modeRects[static_cast<size_t>(i)].contains(p)) { activeModeTab = i; repaint(); return; }
    for (int i = 0; i < 7; ++i)
        if (screenTabs[static_cast<size_t>(i)].contains(p)) { activeScreenTab = i; repaint(); return; }
    for (int i = 0; i < 12; ++i) {
        if (partTiles[static_cast<size_t>(i)].contains(p)) {
            selectedPartSlot = i;
            if (i >= 4) {
                selectedVariationSlot = i - 4;
                processor.requestSection(static_cast<SectionType>(static_cast<int>(SectionType::MainA) + (selectedVariationSlot % 4)));
            }
            repaint();
            return;
        }
    }
    if (mixerBankSwitchRect.contains(p)) {
        mixerBankMode = (mixerBankMode == 0) ? 1 : 0;
        resized();
        repaint();
        return;
    }
    const juce::Rectangle<float> scr2Hit(818.0f, 70.0f, 720.0f, 326.0f);
    if (scr2Hit.contains(p) && p.y > 106.0f) {
        const int col = juce::jlimit(0, 7, static_cast<int>((p.x - 830.0f) / ((720.0f - 24.0f) / 8.0f)));
        const int trk = (mixerBankMode == 0 ? 0 : 8) + col;
        const float norm = juce::jlimit(0.0f, 1.0f, (382.0f - p.y) / 230.0f);
        processor.tracks[trk].volume.store(norm);
        repaint();
        return;
    }
    for (int i = 0; i < 10; ++i) {
        if (perfToggleRects[static_cast<size_t>(i)].contains(p)) {
            perfToggles[static_cast<size_t>(i)] = !perfToggles[static_cast<size_t>(i)];
            if (i == 5) { // SPLIT
                keyboardVisible = perfToggles[static_cast<size_t>(i)];
                pianoKeyboard.setVisible(keyboardVisible);
                splitPointMarker.setVisible(keyboardVisible);
                resized();
            }
            repaint();
            return;
        }
    }
    if (tempoMinusRect.contains(p)) { processor.tempoBPM.store(juce::jmax(40.0, processor.tempoBPM.load() - 1.0)); repaint(); return; }
    if (tempoPlusRect.contains(p))  { processor.tempoBPM.store(juce::jmin(240.0, processor.tempoBPM.load() + 1.0)); repaint(); return; }
    if (transportPlayRect.contains(p)) { processor.setPlaying(!processor.isPlaying.load()); repaint(); return; }
    if (transportStopRect.contains(p)) { processor.setPlaying(false); repaint(); return; }
    if (breakBtnRect.contains(p)) { processor.requestSection(SectionType::FillA); repaint(); return; }
    if (leftMenuRects[1].contains(p)) { loadStyBtn.triggerClick(); return; }
    if (leftMenuRects[2].contains(p)) { openVstOptionsDialog(); return; }
}

void TyrosArrangerEditor::resized() {
    const float virtH = keyboardVisible ? 930.0f : 700.0f;
    const float scale = juce::jmin(getWidth() / 1600.0f, getHeight() / virtH);
    const float ox = (getWidth() - 1600.0f * scale) * 0.5f, oy = (getHeight() - virtH * scale) * 0.5f;
    auto toScreen = [&](float px, float py, float pw, float ph) {
        return juce::Rectangle<int>(juce::roundToInt(ox + px * scale), juce::roundToInt(oy + py * scale),
                                    juce::jmax(1, juce::roundToInt(pw * scale)), juce::jmax(1, juce::roundToInt(ph * scale)));
    };

    // Hide legacy floating grips/strips by default to keep Galaxy Hunter hardware look clean
    for (int i = 0; i < 6; ++i) {
        panelMoveGrips[static_cast<size_t>(i)]->setVisible(false);
        panelResizeGrips[static_cast<size_t>(i)]->setVisible(false);
    }
    for (int i = 0; i < 16; ++i) {
        trackNameLabels[i].setVisible(false);
        soloButtons[i].setVisible(false);
        muteButtons[i].setVisible(false);
        volSliders[i].setVisible(false);
        octaveTransposeSelectors[i].setVisible(false);
        pluginSelectButtons[i].setVisible(false);
        pluginOpenButtons[i].setVisible(false);
    }
    tempoSlider.setVisible(false);
    tempoLabel.setVisible(false);
    startModeSelector.setVisible(false);
    liveTrackLabel.setVisible(false);
    liveTrackSelector.setVisible(false);
    recordArmBtn.setVisible(false);
    exportMidiBtn.setVisible(false);
    autoFillBtn.setVisible(false);
    dawSyncBtn.setVisible(false);

    // Interactive layout coordinates (virtual 1600x700)
    for (int i = 0; i < 4; ++i)
        leftMenuRects[static_cast<size_t>(i)] = { 72.0f, 70.0f + i * 32.0f, 88.0f, 25.0f };
    for (int i = 0; i < 3; ++i)
        modeRects[static_cast<size_t>(i)] = { 236.0f + i * 54.0f, 78.0f, 50.0f, 24.0f };

    const float scr1X = 430.0f, scr1Y = 70.0f;
    for (int i = 0; i < 12; ++i) {
        const int col = i % 4, row = i / 4;
        partTiles[static_cast<size_t>(i)] = { scr1X + 10.0f + col * 90.0f, scr1Y + 108.0f + row * 53.0f, 86.0f, 47.0f };
    }
    for (int i = 0; i < 7; ++i)
        screenTabs[static_cast<size_t>(i)] = { scr1X + 8.0f + i * 51.5f, scr1Y + 298.0f, 49.0f, 21.0f };

    const float scr2X = 818.0f, scr2Y = 70.0f;
    for (int i = 0; i < 6; ++i)
        mixerSliders[static_cast<size_t>(i)] = { scr2X + 18.0f + i * 55.0f, scr2Y + 66.0f, 26.0f, 206.0f };

    for (int i = 0; i < 5; ++i) {
        perfToggleRects[static_cast<size_t>(i)] = { 1192.0f + i * 66.0f, 264.0f, 60.0f, 34.0f };
        perfToggleRects[static_cast<size_t>(i + 5)] = { 1192.0f + i * 66.0f, 326.0f, 60.0f, 34.0f };
    }

    // Section & Transport buttons above keyboard
    for (int i = 0; i < 3; ++i)
        sectionButtons[i].setBounds(toScreen(184.0f + i * 42.0f, 430.0f, 38.0f, 34.0f)); // INTRO 1-3
    for (int i = 0; i < 4; ++i)
        sectionButtons[2 + i].setBounds(toScreen(334.0f + i * 48.0f, 430.0f, 44.0f, 34.0f)); // VAR 1-4
    for (int i = 0; i < 4; ++i)
        sectionButtons[6 + i].setVisible(false);
    sectionButtons[10].setBounds(toScreen(626.0f, 430.0f, 52.0f, 34.0f)); // END 1
    sectionButtons[11].setBounds(toScreen(682.0f, 430.0f, 52.0f, 34.0f)); // END 2

    breakBtnRect      = { 548.0f, 430.0f, 56.0f, 34.0f };
    transportPrevRect = { 764.0f, 430.0f, 42.0f, 34.0f };
    transportNextRect = { 812.0f, 430.0f, 42.0f, 34.0f };
    transportPlayRect = { 860.0f, 430.0f, 42.0f, 34.0f };
    transportStopRect = { 908.0f, 430.0f, 42.0f, 34.0f };
    transportRecRect  = { 956.0f, 430.0f, 42.0f, 34.0f };
    startStopBtn.setBounds(toScreen(1054.0f, 428.0f, 96.0f, 38.0f));
    syncStartRect     = { 1164.0f, 430.0f, 46.0f, 34.0f };
    fadeRect          = { 1216.0f, 430.0f, 46.0f, 34.0f };
    resetRect         = { 1268.0f, 430.0f, 46.0f, 34.0f };
    tapTempoRect      = { 1320.0f, 430.0f, 46.0f, 34.0f };
    tempoMinusRect    = { 1418.0f, 430.0f, 50.0f, 34.0f };
    tempoPlusRect     = { 1476.0f, 430.0f, 50.0f, 34.0f };

    // Compact utility buttons in top-right corner
    loadStyBtn.setBounds(toScreen(1196.0f, 24.0f, 108.0f, 26.0f));
    scanPluginsBtn.setBounds(toScreen(1312.0f, 24.0f, 104.0f, 26.0f));
    vstOptionsBtn.setBounds(toScreen(1424.0f, 24.0f, 114.0f, 26.0f));
    keyboardToggleBtn.setBounds(toScreen(1056.0f, 24.0f, 132.0f, 26.0f));
    scanStatusLabel.setBounds(toScreen(382.0f, 42.0f, 760.0f, 20.0f));

    mixerBankSwitchRect = { 1310.0f, 75.0f, 220.0f, 20.0f };

    // 3 Solo Layer toggles + VST selectors + track selectors (L1, L2, L3 can all run together)
    const float zoneY = 482.0f;
    for (int z = 0; z < 3; ++z) {
        const float zx = 64.0f + z * 498.0f;
        soloZoneBoxes[static_cast<size_t>(z)] = { zx, zoneY, 484.0f, 44.0f };
        layerEnableButtons[static_cast<size_t>(z)].setBounds(toScreen(zx + 216.0f, zoneY + 8.0f, 62.0f, 28.0f));
        layerPluginButtons[static_cast<size_t>(z)].setBounds(toScreen(zx + 284.0f, zoneY + 8.0f, 54.0f, 28.0f));
        soloZoneSelectors[static_cast<size_t>(z)].setBounds(toScreen(zx + 344.0f, zoneY + 8.0f, 130.0f, 28.0f));
    }

    // Active bank (SOLO T1..T8 or STYLE RHY1..PHR2) sliders & instrument selectors
    const int baseTrk = (mixerBankMode == 0) ? 0 : 8;
    static const char* soloNames[8]  = { "T1", "T2", "T3", "T4", "T5", "T6", "T7", "T8" };
    static const char* styleNames[8] = { "RHY1", "RHY2", "BASS", "CHD1", "CHD2", "PAD", "PHR1", "PHR2" };
    const float stripY = keyboardVisible ? 536.0f : 486.0f;
    const float stripW = 1476.0f / 8.0f;
    for (int i = 0; i < 8; ++i) {
        const int trk = baseTrk + i;
        const float tx = 62.0f + i * stripW;
        trackNameLabels[i].setVisible(true);
        trackNameLabels[i].setText((mixerBankMode == 0) ? soloNames[i] : styleNames[i], juce::dontSendNotification);
        trackNameLabels[i].setBounds(toScreen(tx + 2.0f, stripY + 4.0f, stripW - 4.0f, 18.0f));
        soloButtons[i].setVisible(true);
        soloButtons[i].setToggleState(processor.tracks[trk].solo.load(), juce::dontSendNotification);
        soloButtons[i].setBounds(toScreen(tx + 4.0f, stripY + 24.0f, (stripW - 12.0f) * 0.5f, 20.0f));
        muteButtons[i].setVisible(true);
        muteButtons[i].setToggleState(processor.tracks[trk].muted.load(), juce::dontSendNotification);
        muteButtons[i].setBounds(toScreen(tx + 8.0f + (stripW - 12.0f) * 0.5f, stripY + 24.0f, (stripW - 12.0f) * 0.5f, 20.0f));
        volSliders[i].setVisible(true);
        volSliders[i].setValue(processor.tracks[trk].volume.load(), juce::dontSendNotification);
        volSliders[i].setBounds(toScreen(tx + 12.0f, stripY + 48.0f, stripW - 24.0f, 64.0f));
        pluginSelectButtons[i].setVisible(true);
        pluginSelectButtons[i].setButtonText(processor.tracks[trk].hostedPluginName);
        pluginSelectButtons[i].setBounds(toScreen(tx + 4.0f, stripY + 115.0f, stripW - 30.0f, 24.0f));
        pluginOpenButtons[i].setVisible(true);
        pluginOpenButtons[i].setBounds(toScreen(tx + stripW - 24.0f, stripY + 115.0f, 20.0f, 24.0f));
    }

    // Dynamic horizontal keyboard scaling: wider window shows more white & black keys
    const int extraWhiteKeys = juce::jlimit(0, 16, (getWidth() - 1600) / 85);
    pianoKeyboard.setKeySpan(36, 36 + extraWhiteKeys);
    const auto kbRect = toScreen(148.0f, 728.0f, 1404.0f, 184.0f);
    pianoKeyboard.setVisible(keyboardVisible);
    splitPointMarker.setVisible(keyboardVisible);
    pianoKeyboard.setBounds(kbRect);
    splitPointMarker.setBounds(kbRect.getX(), kbRect.getY() - juce::roundToInt(26.0f * scale),
                                kbRect.getWidth(), juce::roundToInt(24.0f * scale));
    splitPointMarker.setSplitPoints(processor.splitPoint.load(), processor.soloSplitPoint1.load(), processor.soloSplitPoint2.load());
}