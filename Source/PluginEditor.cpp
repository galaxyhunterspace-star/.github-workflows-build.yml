#include "PluginEditor.h"

namespace {
juce::String gmProgramName(int program) {
    static const char* names[128] = {
        "Acoustic Grand Piano","Bright Piano","Electric Grand Piano","Honky-tonk Piano","Electric Piano 1","Electric Piano 2","Harpsichord","Clavinet",
        "Celesta","Glockenspiel","Music Box","Vibraphone","Marimba","Xylophone","Tubular Bells","Dulcimer",
        "Drawbar Organ","Percussive Organ","Rock Organ","Church Organ","Reed Organ","Accordion","Harmonica","Tango Accordion",
        "Acoustic Guitar (nylon)","Acoustic Guitar (steel)","Electric Guitar (jazz)","Electric Guitar (clean)","Electric Guitar (muted)","Overdriven Guitar","Distortion Guitar","Guitar Harmonics",
        "Acoustic Bass","Finger Bass","Picked Bass","Fretless Bass","Slap Bass 1","Slap Bass 2","Synth Bass 1","Synth Bass 2",
        "Violin","Viola","Cello","Contrabass","Tremolo Strings","Pizzicato Strings","Orchestral Harp","Timpani",
        "String Ensemble 1","String Ensemble 2","Synth Strings 1","Synth Strings 2","Choir Aahs","Voice Oohs","Synth Voice","Orchestra Hit",
        "Trumpet","Trombone","Tuba","Muted Trumpet","French Horn","Brass Section","Synth Brass 1","Synth Brass 2",
        "Soprano Sax","Alto Sax","Tenor Sax","Baritone Sax","Oboe","English Horn","Bassoon","Clarinet",
        "Piccolo","Flute","Recorder","Pan Flute","Blown Bottle","Shakuhachi","Whistle","Ocarina",
        "Lead 1 Square","Lead 2 Sawtooth","Lead 3 Calliope","Lead 4 Chiff","Lead 5 Charang","Lead 6 Voice","Lead 7 Fifths","Lead 8 Bass + Lead",
        "Pad 1 New Age","Pad 2 Warm","Pad 3 Polysynth","Pad 4 Choir","Pad 5 Bowed","Pad 6 Metallic","Pad 7 Halo","Pad 8 Sweep",
        "FX 1 Rain","FX 2 Soundtrack","FX 3 Crystal","FX 4 Atmosphere","FX 5 Brightness","FX 6 Goblins","FX 7 Echoes","FX 8 Sci-fi",
        "Sitar","Banjo","Shamisen","Koto","Kalimba","Bag Pipe","Fiddle","Shanai",
        "Tinkle Bell","Agogo","Steel Drums","Woodblock","Taiko Drum","Melodic Tom","Synth Drum","Reverse Cymbal",
        "Guitar Fret Noise","Breath Noise","Seashore","Bird Tweet","Telephone Ring","Helicopter","Applause","Gunshot"
    };
    return (program >= 0 && program < 128) ? juce::String(names[program]) : juce::String("Tone not specified");
}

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

ZoneRoutingWindow::ZoneRoutingWindow(TyrosArrangerProcessor& processor)
    : juce::DocumentWindow("KEYBOARD ZONES", juce::Colour(0xff101923),
                           juce::DocumentWindow::closeButton)
{
    auto* c = new Content(processor);
    content = c;
    setContentOwned(c, true);
    setResizable(true, true);
    setResizeLimits(360, 92, 1400, 360);
    setUsingNativeTitleBar(true);
    setAlwaysOnTop(false);
    setSize(660, 116);
    setVisible(false);
}

void ZoneRoutingWindow::closeButtonPressed() { setVisible(false); }
void ZoneRoutingWindow::refresh() { if (content != nullptr) content->repaint(); }

void ZoneRoutingWindow::Content::paint(juce::Graphics& g)
{
    g.fillAll(juce::Colour(0xff0b1119));
    const juce::Colour zoneColours[3] = {
        juce::Colour(0xfff59e0b), juce::Colour(0xff34d399), juce::Colour(0xffa78bfa)
    };
    const float gap = 8.0f;
    const float w = (getWidth() - 4.0f * gap) / 3.0f;
    for (int z = 0; z < 3; ++z) {
        const int trk = juce::jlimit(0, 7, processor.soloZoneTrack[static_cast<size_t>(z)].load());
        auto bounds = juce::Rectangle<float>(gap + z * (w + gap), gap, w, getHeight() - 2.0f * gap);
        g.setColour(juce::Colour(0xff121e2b));
        g.fillRoundedRectangle(bounds, 7.0f);
        g.setColour(zoneColours[z]);
        g.drawRoundedRectangle(bounds, 7.0f, 1.5f);
        g.setColour(juce::Colour(0xfff8fafc));
        g.setFont(juce::Font(juce::FontOptions(juce::jlimit(11.0f, 22.0f, getHeight() * 0.19f)).withStyle("Bold")));
        g.drawText("ZONE " + juce::String(z + 1), bounds.removeFromTop(bounds.getHeight() * 0.42f).toNearestInt(),
                   juce::Justification::centred);
        g.setColour(juce::Colour(0xffcbd5e1));
        g.setFont(juce::Font(juce::FontOptions(juce::jlimit(10.0f, 18.0f, getHeight() * 0.15f))));
        g.drawText("T" + juce::String(trk + 1) + "  •  " + processor.tracks[trk].hostedPluginName,
                   bounds.toNearestInt().reduced(3, 0), juce::Justification::centred, true);
    }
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
    setResizable(true, true);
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
    const float whiteWidth = getWidth() / 46.0f;
    const int relative = juce::jlimit(0, 96, midiNote - 36);
    const int octave = relative / 12, semitone = relative % 12;
    for (int i = 0; i < 7; ++i) {
        if (whiteSemitones[i] == semitone) return juce::jlimit(0.0f, static_cast<float>(getWidth()), (octave * 7 + i) * whiteWidth);
        if (i < 6 && whiteSemitones[i] < semitone && semitone < whiteSemitones[i + 1]) return juce::jlimit(0.0f, static_cast<float>(getWidth()), (octave * 7 + i + 0.5f) * whiteWidth);
    }
    return juce::jlimit(0.0f, static_cast<float>(getWidth()), semitone == 11 ? (octave * 7 + 7) * whiteWidth : 0.0f);
}
int SplitPointMarker::noteFromX(float x) const {
    static constexpr int whiteSemitones[7] = { 0, 2, 4, 5, 7, 9, 11 };
    const float whiteWidth = getWidth() / 46.0f;
    const float position = juce::jlimit(0.0f, 46.0f, x / juce::jmax(1.0f, whiteWidth));
    const int whiteBoundary = juce::jlimit(0, 45, static_cast<int>(std::floor(position)));
    const float fraction = position - whiteBoundary;
    if (fraction >= 0.25f && fraction <= 0.75f && whiteBoundary < 45) {
        const int octave = whiteBoundary / 7, degree = whiteBoundary % 7;
        if (degree != 2 && degree != 6) return 36 + octave * 12 + whiteSemitones[degree] + 1;
    }
    const int nearest = juce::jlimit(0, 45, static_cast<int>(std::round(position)));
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
void FiveOctaveKeyboard::setLivePressedNotes(const std::array<bool, 128>& pressed) {
    livePressedNotes = pressed;
    repaint();
}
void FiveOctaveKeyboard::setKeySpan(int firstMidiNote, int whiteKeyCount) {
    firstNote = juce::jlimit(21, 60, firstMidiNote);
    numWhiteKeys = juce::jlimit(21, 64, whiteKeyCount);
    repaint();
}
void FiveOctaveKeyboard::setZoneSplits(int leftEnd, int mainEnd, int inst2End) {
    leftZoneEnd = leftEnd;
    mainZoneEnd = juce::jmax(leftEnd + 1, mainEnd);
    inst2ZoneEnd = juce::jmax(mainZoneEnd + 1, inst2End);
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
    auto zoneColour = [this](int note) {
        if (note < leftZoneEnd) return juce::Colour(0xff38bdf8); // LEFT / chord input
        if (note < mainZoneEnd) return juce::Colour(0xfff59e0b); // MAIN
        if (note < inst2ZoneEnd) return juce::Colour(0xff34d399); // INST 2
        return juce::Colour(0xffa78bfa); // INST 3
    };

    for (int i = 0; i < whiteKeyCount; ++i) {
        const int note = juce::jlimit(21, 108, firstNote + (i / 7) * 12 + whiteSemitones[i % 7]);
        juce::Rectangle<float> key(i * whiteWidth, 0.0f, whiteWidth, area.getHeight());
        const bool pressed = livePressedNotes[static_cast<size_t>(juce::jlimit(0, 127, note))] || note == heldNote;
        g.setColour(pressed ? juce::Colour(0xffffb35c) : juce::Colour(0xfff0f0eb));
        g.fillRect(key.reduced(0.5f, 0.0f));
        if (!pressed) {
            g.setColour(zoneColour(note).withAlpha(0.24f));
            g.fillRect(key.reduced(1.0f, 1.0f));
            g.setColour(zoneColour(note).darker(0.35f));
            g.fillRect(key.withY(key.getBottom() - 5.0f).withHeight(5.0f));
        }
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
        const bool pressed = livePressedNotes[static_cast<size_t>(juce::jlimit(0, 127, note))] || note == heldNote;
        g.setColour(pressed ? juce::Colour(0xff38bdf8) : juce::Colour(0xff17191d));
        g.fillRoundedRectangle(key, 2.0f);
        if (!pressed) {
            g.setColour(zoneColour(note).withAlpha(0.78f));
            g.fillRoundedRectangle(key.withY(key.getBottom() - 4.0f).withHeight(4.0f), 1.5f);
        }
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
setResizable(true, true);
    setResizeLimits(960, 416, 4096, 1800);

    // Preferred initial editor frame: compact 960 x 416 window.
    // Some DAWs may override plug-in editor dimensions from their host UI.
    setSize(960, 416);
    setWantsKeyboardFocus(true);
    addKeyListener(this);
    setLookAndFeel(&paLookAndFeel);

    addAndMakeVisible(startStopBtn);
    startStopBtn.onClick = [this]() { processor.setPlaying(!processor.isPlaying.load()); };
    zoneRoutingWindow = std::make_unique<ZoneRoutingWindow>(processor);

    keyboardToggleBtn.onClick = [this]() {
        keyboardVisible = !keyboardVisible;
        keyboardToggleBtn.setButtonText(keyboardVisible ? "HIDE KEYBOARD" : "SHOW KEYBOARD");
        pianoKeyboard.setVisible(keyboardVisible);
        splitPointMarker.setVisible(keyboardVisible);
        if (zoneRoutingWindow != nullptr) {
            zoneRoutingWindow->setVisible(keyboardVisible);
            if (keyboardVisible) {
                const auto sb = getScreenBounds();
                zoneRoutingWindow->setTopLeftPosition(sb.getX() + 150, sb.getBottom() - 190);
                zoneRoutingWindow->toFront(true);
            }
        }
        resized(); repaint();
    };
    addAndMakeVisible(keyboardToggleBtn);

    uiScaleSelector.addItem("60%", 1);
    uiScaleSelector.addItem("70%", 2);
    uiScaleSelector.addItem("80%", 3);
    uiScaleSelector.addItem("90%", 4);
    uiScaleSelector.addItem("100%", 5);
    uiScaleSelector.setSelectedId(5, juce::dontSendNotification);
    uiScaleSelector.setTooltip("Interface scale. 100% uses the largest size that fits the current window.");
    uiScaleSelector.onChange = [this]() {
        uiScale = 0.5f + 0.1f * static_cast<float>(uiScaleSelector.getSelectedId());
        resized();
        repaint();
    };
    addAndMakeVisible(uiScaleSelector);

    // Functional performance wheels. Their visual wells are painted in paint(),
    // while these transparent vertical sliders provide mouse/touch interaction.
    pitchWheelSlider.setSliderStyle(juce::Slider::LinearVertical);
    pitchWheelSlider.setRange(-1.0, 1.0, 0.001);
    pitchWheelSlider.setValue((processor.pitchBendValue.load() - 8192) / 8192.0, juce::dontSendNotification);
    pitchWheelSlider.setTextBoxStyle(juce::Slider::NoTextBox, false, 0, 0);
    pitchWheelSlider.setColour(juce::Slider::trackColourId, juce::Colour(0xff38bdf8));
    pitchWheelSlider.setColour(juce::Slider::thumbColourId, juce::Colour(0xff7dd3fc));
    pitchWheelSlider.setTooltip("PITCH BEND: centre = neutral, up/down = bend");
    pitchWheelSlider.onValueChange = [this]() {
        const int bend = juce::jlimit(0, 16383, 8192 + juce::roundToInt(pitchWheelSlider.getValue() * 8191.0));
        processor.pitchBendValue.store(bend);
    };
    addAndMakeVisible(pitchWheelSlider);

    modulationWheelSlider.setSliderStyle(juce::Slider::LinearVertical);
    modulationWheelSlider.setRange(0.0, 127.0, 1.0);
    modulationWheelSlider.setValue(processor.modulationValue.load(), juce::dontSendNotification);
    modulationWheelSlider.setTextBoxStyle(juce::Slider::NoTextBox, false, 0, 0);
    modulationWheelSlider.setColour(juce::Slider::trackColourId, juce::Colour(0xff38bdf8));
    modulationWheelSlider.setColour(juce::Slider::thumbColourId, juce::Colour(0xff7dd3fc));
    modulationWheelSlider.setTooltip("MODULATION: MIDI CC1, 0-127");
    modulationWheelSlider.onValueChange = [this]() {
        processor.modulationValue.store(juce::jlimit(0, 127, juce::roundToInt(modulationWheelSlider.getValue())));
    };
    addAndMakeVisible(modulationWheelSlider);

    startModeSelector.addItem("START: BUTTON", 1);
    startModeSelector.addItem("SYNC START (LEFT)", 2);
    startModeSelector.addItem("HOLD TO PLAY (LEFT)", 3);
    startModeSelector.addItem("PLAY UNTIL STOP", 4);
    startModeSelector.setSelectedId(processor.arrangerStartMode.load() + 1, juce::dontSendNotification);
    startModeSelector.onChange = [this]() { processor.arrangerStartMode.store(startModeSelector.getSelectedId() - 1); };
    addAndMakeVisible(startModeSelector);

    chordModeSelector.addItem("FINGERED", 1);
    chordModeSelector.addItem("ONE FINGER", 2);
    chordModeSelector.addItem("FULL KEYBOARD", 3);
    chordModeSelector.addItem("MULTI FINGER", 4);
    chordModeSelector.addItem("FINGERED BASS", 5);
    chordModeSelector.setSelectedId(juce::jlimit(0, 4, processor.chordMode.load()) + 1, juce::dontSendNotification);
    chordModeSelector.setTooltip("Chord recognition uses only the left-hand zone; Full Keyboard accepts full voicings in that zone.");
    chordModeSelector.onChange = [this]() { processor.chordMode.store(chordModeSelector.getSelectedId() - 1); };
    addAndMakeVisible(chordModeSelector);

    holdModeBtn.setClickingTogglesState(true);
    holdModeBtn.setTooltip("Toggle HOLD TO PLAY: accompaniment runs only while at least one left-hand key is held.");
    holdModeBtn.onClick = [this]() {
        const int next = (processor.arrangerStartMode.load() == static_cast<int>(ArrangerStartMode::HoldToPlay))
            ? static_cast<int>(ArrangerStartMode::Button)
            : static_cast<int>(ArrangerStartMode::HoldToPlay);
        processor.arrangerStartMode.store(next);
        startModeSelector.setSelectedId(next + 1, juce::dontSendNotification);
        holdModeBtn.setToggleState(next == static_cast<int>(ArrangerStartMode::HoldToPlay), juce::dontSendNotification);
    };
    addAndMakeVisible(holdModeBtn);

    tempoSlider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    tempoSlider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 58, 18);
    tempoSlider.setRange(40.0, 260.0, 1.0);
    tempoSlider.setValue(processor.tempoBPM.load(), juce::dontSendNotification);
    tempoSlider.setName("TEMPO");
    tempoSlider.setTextValueSuffix(" BPM");
    tempoSlider.setDoubleClickReturnValue(true, 120.0);
    tempoSlider.setTooltip("Tempo: type a BPM value or turn the knob");
    tempoSlider.onValueChange = [this]() {
        processor.tempoBPM.store(tempoSlider.getValue());
        repaint();
    };
    addAndMakeVisible(tempoSlider);

    dawSyncButton.setClickingTogglesState(true);
    dawSyncButton.setToggleState(processor.dawSync.load(), juce::dontSendNotification);
    dawSyncButton.setTooltip("Follow tempo reported by the host DAW");
    dawSyncButton.onClick = [this]() {
        processor.dawSync.store(dawSyncButton.getToggleState());
        tempoSlider.setEnabled(!processor.dawSync.load());
    };
    tempoSlider.setEnabled(!processor.dawSync.load());
    addAndMakeVisible(dawSyncButton);

    splitPointMarker.setSplitPoints(processor.splitPoint.load(), processor.soloSplitPoint1.load(), processor.soloSplitPoint2.load());
    pianoKeyboard.setZoneSplits(processor.splitPoint.load(), processor.soloSplitPoint1.load(), processor.soloSplitPoint2.load());
    if (dawSyncButton.getToggleState() != processor.dawSync.load())
        dawSyncButton.setToggleState(processor.dawSync.load(), juce::dontSendNotification);
    tempoSlider.setEnabled(!processor.dawSync.load());
    addAndMakeVisible(splitPointMarker);
    loadStyBtn.onClick = [this]() {
        fileChooser = std::make_unique<juce::FileChooser>("Select style (.sty / .prs / .pat / .mid)", juce::File{}, "*.sty;*.prs;*.bcs;*.sst;*.pat;*.mid;*.kar;*.STY;*.PRS;*.BCS;*.SST;*.PAT");
        fileChooser->launchAsync(juce::FileBrowserComponent::openMode | juce::FileBrowserComponent::canSelectFiles,
            [this](const juce::FileChooser& fc) {
                auto file = fc.getResult();
                if (file.existsAsFile()) {
                    if (processor.styParser.loadFromFile(file)) {
                        processor.loadedStyleName = file.getFileName();
                        processor.loadedStylePath = file.getFullPathName();
                        processor.resetSectionSelectionToFirstAvailable();
                        nextFillIndex = 0;
                        refreshStyleTrackLabels();
                        resized();
                        repaint();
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
    static const char* liveNames[16] = {"T1","T2","T3","T4","T5","T6","T7","T8","RHY1","RHY2","BASS","CHD1","CHD2","PAD","PHR1","PHR2"};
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
                resized();
                repaint();
            }
        };
        addChildComponent(soloZoneSelectors[static_cast<size_t>(z)]);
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
    for (auto* modeButton : { &arrangerMixerBtn, &soloSoundsBtn }) {
        modeButton->setClickingTogglesState(false);
        modeButton->setColour(juce::TextButton::buttonColourId, juce::Colour(0xff172b43));
        modeButton->setColour(juce::TextButton::buttonOnColourId, juce::Colour(0xff075985));
        modeButton->setColour(juce::TextButton::textColourOffId, juce::Colour(0xffcbd5e1));
        modeButton->setColour(juce::TextButton::textColourOnId, juce::Colours::white);
    }
    arrangerMixerBtn.onClick = [this]() {
        rightPanelArrangerView = false;
        mixerBankMode = 1;
        arrangerMixerBtn.setColour(juce::TextButton::buttonColourId, juce::Colour(0xff075985));
        soloSoundsBtn.setColour(juce::TextButton::buttonColourId, juce::Colour(0xff172b43));
        resized(); repaint();
    };
    soloSoundsBtn.onClick = [this]() {
        rightPanelArrangerView = false;
        mixerBankMode = 0;
        arrangerMixerBtn.setColour(juce::TextButton::buttonColourId, juce::Colour(0xff172b43));
        soloSoundsBtn.setColour(juce::TextButton::buttonColourId, juce::Colour(0xff075985));
        resized(); repaint();
    };
    addAndMakeVisible(arrangerMixerBtn);
    addAndMakeVisible(soloSoundsBtn);
    addAndMakeVisible(pianoKeyboard);
    pianoKeyboard.setVisible(true);
    splitPointMarker.setVisible(true);

    static const char* secNames[kStyleSectionCount] = {"INTRO A","INTRO B","INTRO C","VAR 1","VAR 2","VAR 3","VAR 4","FILL AA","FILL BB","FILL CC","FILL DD","ENDING A","ENDING B","ENDING C","BREAK"};
    for (int i = 0; i < kStyleSectionCount; ++i) {
        sectionButtons[i].setButtonText(secNames[i]);
        sectionButtons[i].onClick = [this, i]() { processor.requestSection(static_cast<SectionType>(i)); };
        addAndMakeVisible(sectionButtons[i]);
    }

    static const char* trackNames[16] = {"T1","T2","T3","T4","T5","T6","T7","T8","RHY1","RHY2","BASS","CHD1","CHD2","PAD","PHR1","PHR2"};
    for (int i = 0; i < 16; ++i) {
        trackNameLabels[i].setText(trackNames[i], juce::dontSendNotification);
        trackNameLabels[i].setJustificationType(juce::Justification::centred);
        trackNameLabels[i].setFont(juce::Font(juce::FontOptions(8.0f).withStyle("Bold")));
        trackNameLabels[i].setColour(juce::Label::textColourId, juce::Colour(0xffdce8f5));
        trackNameLabels[i].setJustificationType(juce::Justification::centred);
        addAndMakeVisible(trackNameLabels[i]);

        trackToneLabels[i].setJustificationType(juce::Justification::centred);
        trackToneLabels[i].setFont(juce::Font(juce::FontOptions(7.5f)));
        trackToneLabels[i].setColour(juce::Label::textColourId, juce::Colour(0xff93c5fd));
        addAndMakeVisible(trackToneLabels[i]);

        soloButtons[i].setButtonText("S");
        soloButtons[i].setToggleState(processor.tracks[i].solo.load(), juce::dontSendNotification);
        soloButtons[i].onClick = [this, i]() {
            const int trk = getBoundTrackForSlot(i);
            processor.tracks[trk].solo.store(soloButtons[i].getToggleState());
        };
        addAndMakeVisible(soloButtons[i]);

        muteButtons[i].setButtonText("M");
        muteButtons[i].setToggleState(processor.tracks[i].muted.load(), juce::dontSendNotification);
        muteButtons[i].onClick = [this, i]() {
            const int trk = getBoundTrackForSlot(i);
            processor.tracks[trk].muted.store(muteButtons[i].getToggleState());
        };
        addAndMakeVisible(muteButtons[i]);

        volSliders[i].setSliderStyle(juce::Slider::LinearVertical);
        volSliders[i].setTextBoxStyle(juce::Slider::NoTextBox, false, 0, 0);
        volSliders[i].setRange(0.0, 1.0, 1.0 / 127.0);
        volSliders[i].setValue(processor.tracks[i].volume.load());
        volSliders[i].onValueChange = [this, i]() {
            const int trk = getBoundTrackForSlot(i);
            const double val = volSliders[i].getValue();
            processor.tracks[trk].volume.store(static_cast<float>(val));
            activeVolPopupTrack = trk;
            activeVolPopupValue = juce::jlimit(0, 127, juce::roundToInt(val * 127.0));
            const auto b = volSliders[i].getBounds().toFloat();
            activeVolPopupPos = {b.getCentreX(), b.getY() - 10.0f};
            lastVolDragMs = juce::Time::getMillisecondCounterHiRes();
            repaint();
        };
        addAndMakeVisible(volSliders[i]);

        panSliders[i].setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
        // A symmetric sweep places pan centre at 12 o'clock (straight up).
        panSliders[i].setRotaryParameters(juce::MathConstants<float>::pi,
                                          juce::MathConstants<float>::twoPi, true);
        panSliders[i].setTextBoxStyle(juce::Slider::TextBoxBelow, false, 42, 16);
        panSliders[i].setRange(-1.0, 1.0, 0.01);
        panSliders[i].setValue(processor.tracks[i].pan.load(), juce::dontSendNotification);
        panSliders[i].setDoubleClickReturnValue(true, 0.0);
        panSliders[i].setTextValueSuffix("");
        panSliders[i].setTooltip("Pan: L / Centre / R. Double-click to centre.");
        panSliders[i].onValueChange = [this, i]() {
            const int trk = getBoundTrackForSlot(i);
            processor.tracks[trk].pan.store(static_cast<float>(panSliders[i].getValue()));
            repaint();
        };
        addAndMakeVisible(panSliders[i]);

        for (int semitones = -24; semitones <= 24; ++semitones) {
            const int itemId = semitones + 25;
            const juce::String itemText = semitones > 0
                ? "+" + juce::String(semitones)
                : juce::String(semitones);
            octaveTransposeSelectors[i].addItem(itemText, itemId);
        }
        octaveTransposeSelectors[i].setSelectedId(
            juce::jlimit(-24, 24, processor.tracks[i].octaveTranspose.load()) + 25,
            juce::dontSendNotification);
        octaveTransposeSelectors[i].setTooltip("TRACK TRANSPOSE: -24 to +24 semitones (two octaves down/up)");
        octaveTransposeSelectors[i].onChange = [this, i]() {
            const int trk = getBoundTrackForSlot(i);
            processor.tracks[trk].octaveTranspose.store(
                juce::jlimit(-24, 24, octaveTransposeSelectors[i].getSelectedId() - 25));
        };
        addAndMakeVisible(octaveTransposeSelectors[i]);

        pluginSelectButtons[i].setButtonText(processor.tracks[i].hostedPluginName);
        pluginSelectButtons[i].onClick = [this, i]() { openPluginMenuForTrack(getBoundTrackForSlot(i)); };
        addAndMakeVisible(pluginSelectButtons[i]);

        auto normalImg = createSynthIconDrawable(juce::Colour(0xff9fb0c3));
        auto overImg   = createSynthIconDrawable(juce::Colour(0xff38bdf8));
        auto downImg   = createSynthIconDrawable(juce::Colour(0xff34d399));
        pluginOpenButtons[i].setImages(normalImg.get(), overImg.get(), downImg.get());
        pluginOpenButtons[i].setTooltip("Open VST plugin window on this track");
        pluginOpenButtons[i].onClick = [this, i]() { openPluginEditorForTrack(getBoundTrackForSlot(i)); };
        addAndMakeVisible(pluginOpenButtons[i]);
    }

    refreshStyleTrackLabels();
    resized();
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
        case SectionType::Intro1: return "INTRO A"; case SectionType::Intro2: return "INTRO B"; case SectionType::Intro3: return "INTRO C";
        case SectionType::MainA:  return "MAIN A";  case SectionType::MainB:  return "MAIN B";
        case SectionType::MainC:  return "MAIN C";  case SectionType::MainD:  return "MAIN D";
        case SectionType::FillA:  return "FILL AA"; case SectionType::FillB:  return "FILL BB";
        case SectionType::FillC:  return "FILL CC"; case SectionType::FillD:  return "FILL DD";
        case SectionType::Outro1: return "ENDING A"; case SectionType::Outro2: return "ENDING B";
        case SectionType::Outro3: return "ENDING C"; case SectionType::Break: return "BREAK";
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
int TyrosArrangerEditor::getActiveStyleTrackCount() const {
    int count = 0;
    for (const int track : styleTrackIndices)
        if (track >= 8 && track <= 15) ++count;
    return count;
}

void TyrosArrangerEditor::refreshStyleTrackLabels() {
    static const char* defaultNames[8] = { "RHY1", "RHY2", "BASS", "CHD1", "CHD2", "PAD", "PHR1", "PHR2" };
    std::array<bool, 8> seen{};
    for (const auto& sec : processor.styleParser.sections) {
        for (const auto& ev : sec.events) {
            if (ev.trackIndex >= 0 && ev.trackIndex < 16)
                seen[static_cast<size_t>(ev.trackIndex % 8)] = true;
        }
    }

    int slot = 0;
    for (int channel = 0; channel < 8; ++channel) {
        if (!seen[static_cast<size_t>(channel)]) continue;
        styleTrackIndices[static_cast<size_t>(slot)] = 8 + channel;
        const int program = processor.styleParser.channelPrograms[static_cast<size_t>(channel + 8)];
        styleTrackLabels[static_cast<size_t>(slot)] = juce::String(defaultNames[channel]) + "\n"
            + (program >= 0 ? gmProgramName(program) : juce::String("Program not set"));
        ++slot;
    }
    for (; slot < 8; ++slot) {
        styleTrackIndices[static_cast<size_t>(slot)] = -1;
        styleTrackLabels[static_cast<size_t>(slot)] = "—";
    }
}

int TyrosArrangerEditor::getBoundTrackForSlot(int slotIndex) const {
    if (mixerBankMode == 0) {
        const int layer = juce::jlimit(0, 2, slotIndex);
        return juce::jlimit(0, 7, processor.soloZoneTrack[static_cast<size_t>(layer)].load());
    }
    const int slot = juce::jlimit(0, 7, slotIndex);
    const int mappedTrack = styleTrackIndices[static_cast<size_t>(slot)];
    return juce::jlimit(8, 15, mappedTrack < 0 ? 8 : mappedTrack);
}

void TyrosArrangerEditor::timerCallback() {
    if (!tempoSlider.isMouseButtonDown()
        && std::abs(tempoSlider.getValue() - processor.tempoBPM.load()) > 0.5)
        tempoSlider.setValue(processor.tempoBPM.load(), juce::dontSendNotification);
    const int activeCount = rightPanelArrangerView ? 0 : ((mixerBankMode == 0) ? 3 : getActiveStyleTrackCount());
    static const char* soloNames[8] = { "T1", "T2", "T3", "T4", "T5", "T6", "T7", "T8" };
    for (int i = 0; i < activeCount; ++i) {
        const int trk = getBoundTrackForSlot(i);
        const bool hasPlugin = processor.tracks[trk].pluginInstance != nullptr;
        pluginOpenButtons[i].setEnabled(hasPlugin);
        pluginOpenButtons[i].setAlpha(hasPlugin ? 1.0f : 0.35f);

        if (pluginSelectButtons[i].getButtonText() != processor.tracks[trk].hostedPluginName)
            pluginSelectButtons[i].setButtonText(processor.tracks[trk].hostedPluginName);
        const juce::String trackTitle = (mixerBankMode == 0)
            ? juce::String(soloNames[juce::jlimit(0, 7, trk)])
            : styleTrackLabels[static_cast<size_t>(juce::jlimit(0, 7, i))].upToFirstOccurrenceOf("\n", false, false);
        const juce::String toneTitle = (mixerBankMode == 1)
            ? styleTrackLabels[static_cast<size_t>(juce::jlimit(0, 7, i))].fromFirstOccurrenceOf("\n", false, false)
            : ((processor.tracks[trk].hostedPluginName != "INT")
                ? processor.tracks[trk].hostedPluginName : juce::String("Internal Synth"));
        if (trackNameLabels[i].getText() != trackTitle)
            trackNameLabels[i].setText(trackTitle, juce::dontSendNotification);
        if (trackToneLabels[i].getText() != toneTitle)
            trackToneLabels[i].setText(toneTitle, juce::dontSendNotification);
        if (muteButtons[i].getToggleState() != processor.tracks[trk].muted.load())
            muteButtons[i].setToggleState(processor.tracks[trk].muted.load(), juce::dontSendNotification);
        if (soloButtons[i].getToggleState() != processor.tracks[trk].solo.load())
            soloButtons[i].setToggleState(processor.tracks[trk].solo.load(), juce::dontSendNotification);
        if (!volSliders[i].isMouseButtonDown() && std::abs(volSliders[i].getValue() - processor.tracks[trk].volume.load()) > 0.001)
            volSliders[i].setValue(processor.tracks[trk].volume.load(), juce::dontSendNotification);
        if (!panSliders[i].isMouseButtonDown() && std::abs(panSliders[i].getValue() - processor.tracks[trk].pan.load()) > 0.005)
            panSliders[i].setValue(processor.tracks[trk].pan.load(), juce::dontSendNotification);
        const int shift = juce::jlimit(-24, 24, processor.tracks[trk].octaveTranspose.load());
        const int id = shift + 25;
        if (octaveTransposeSelectors[i].getSelectedId() != id)
            octaveTransposeSelectors[i].setSelectedId(id, juce::dontSendNotification);

        const float amp = juce::jmax(0.0f, processor.tracks[trk].outputLevel.load());
        const float db = amp > 0.000001f ? 20.0f * std::log10(amp) : -72.0f;
        const float level = juce::jlimit(0.0f, 1.0f, (db + 54.0f) / 54.0f);
        meterPeakHold[static_cast<size_t>(trk)] = juce::jmax(level, meterPeakHold[static_cast<size_t>(trk)] - 0.012f);
    }

    if (activeVolPopupTrack >= 0 && (juce::Time::getMillisecondCounterHiRes() - lastVolDragMs) > 900.0) {
        activeVolPopupTrack = -1;
    }

    std::array<bool, 128> pressedNotes{};
    for (int n = 0; n < 128; ++n)
        pressedNotes[static_cast<size_t>(n)] = processor.livePressedNotes[static_cast<size_t>(n)].load();
    pianoKeyboard.setLivePressedNotes(pressedNotes);
    if (zoneRoutingWindow != nullptr && zoneRoutingWindow->isVisible())
        zoneRoutingWindow->refresh();

    const int curStartMode = processor.arrangerStartMode.load();
    if (startModeSelector.getSelectedId() != curStartMode + 1)
        startModeSelector.setSelectedId(curStartMode + 1, juce::dontSendNotification);
    const int currentChordMode = juce::jlimit(0, 4, processor.chordMode.load());
    if (chordModeSelector.getSelectedId() != currentChordMode + 1)
        chordModeSelector.setSelectedId(currentChordMode + 1, juce::dontSendNotification);
    holdModeBtn.setToggleState(curStartMode == static_cast<int>(ArrangerStartMode::HoldToPlay), juce::dontSendNotification);
    splitPointMarker.setSplitPoints(processor.splitPoint.load(), processor.soloSplitPoint1.load(), processor.soloSplitPoint2.load());
    pianoKeyboard.setZoneSplits(processor.splitPoint.load(), processor.soloSplitPoint1.load(), processor.soloSplitPoint2.load());
    if (dawSyncButton.getToggleState() != processor.dawSync.load())
        dawSyncButton.setToggleState(processor.dawSync.load(), juce::dontSendNotification);
    tempoSlider.setEnabled(!processor.dawSync.load());
    for (int i = 0; i < kStyleSectionCount; ++i)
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
    const float scale = juce::jmin(getWidth() / 1600.0f, getHeight() / virtH) * uiScale;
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

    // SCREEN 1 (Display only: Style / Part / Variation matrix, expanded to fill left side cleanly)
    const juce::Rectangle<float> scr1(68.0f, 70.0f, 550.0f, 326.0f);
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
    g.drawText("Style: " + processor.loadedStyleName, static_cast<int>(scr1.getX() + 36.0f), static_cast<int>(scr1.getY() + 7.0f), 260, 20, juce::Justification::left, true);
    g.drawText(juce::String(static_cast<int>(processor.tempoBPM.load())), static_cast<int>(scr1.getRight() - 62.0f), static_cast<int>(scr1.getY() + 7.0f), 40, 20, juce::Justification::right);

    // Featured style card
    const juce::Rectangle<float> heroCard(scr1.getX() + 10.0f, scr1.getY() + 36.0f, scr1.getWidth() - 20.0f, 60.0f);
    juce::ColourGradient heroGrad(juce::Colour(0xff132e4f), heroCard.getX(), heroCard.getY(), juce::Colour(0xff081220), heroCard.getRight(), heroCard.getBottom(), false);
    g.setGradientFill(heroGrad);
    g.fillRoundedRectangle(heroCard, 6.0f);
    g.setColour(juce::Colour(0xff2563eb).withAlpha(0.7f));
    g.drawRoundedRectangle(heroCard, 6.0f, 1.0f);
    g.setColour(juce::Colours::white);
    g.setFont(juce::Font(juce::FontOptions(15.0f).withStyle("Bold")));
    g.drawText("Arranger Engine", static_cast<int>(heroCard.getX() + 16.0f), static_cast<int>(heroCard.getY() + 9.0f), 260, 22, juce::Justification::left);
    g.setColour(juce::Colour(0xff93c5fd));
    g.setFont(juce::Font(juce::FontOptions(11.0f)));
    g.drawText("Section: " + getSectionName(processor.currentSection), static_cast<int>(heroCard.getX() + 16.0f), static_cast<int>(heroCard.getY() + 32.0f), 260, 18, juce::Justification::left);

    // Show only sections actually present in the loaded style.
    for (int i = 0; i < visibleSectionCount; ++i) {
        const auto section = visibleSectionTypes[static_cast<size_t>(i)];
        const auto r = partTiles[static_cast<size_t>(i)];
        juce::String label;
        switch (section) {
            case SectionType::Intro1: label = "INTRO A"; break;
            case SectionType::Intro2: label = "INTRO B"; break;
            case SectionType::Intro3: label = "INTRO C"; break;
            case SectionType::MainA:  label = "VAR 1\nMAIN A"; break;
            case SectionType::MainB:  label = "VAR 2\nMAIN B"; break;
            case SectionType::MainC:  label = "VAR 3\nMAIN C"; break;
            case SectionType::MainD:  label = "VAR 4\nMAIN D"; break;
            case SectionType::FillA:  label = "FILL AA"; break;
            case SectionType::FillB:  label = "FILL BB"; break;
            case SectionType::FillC:  label = "FILL CC"; break;
            case SectionType::FillD:  label = "FILL DD"; break;
            case SectionType::Outro1: label = "ENDING A"; break;
            case SectionType::Outro2: label = "ENDING B"; break;
            case SectionType::Outro3: label = "ENDING C"; break;
            case SectionType::Break: label = "BREAK"; break;
        }
        const bool selected = (processor.currentSection == section);
        g.setColour(selected ? juce::Colour(0xff1d4ed8) : juce::Colour(0xff0f2238));
        g.fillRoundedRectangle(r, 4.0f);
        g.setColour(selected ? juce::Colour(0xff60a5fa) : juce::Colour(0xff1e3a5f));
        g.drawRoundedRectangle(r, 4.0f, 1.0f);
        g.setColour(juce::Colours::white);
        g.setFont(juce::Font(juce::FontOptions(10.0f).withStyle("Bold")));
        g.drawFittedText(label, r.toNearestInt().reduced(2), juce::Justification::centred, 2);
    }
    if (visibleSectionCount == 0) {
        g.setColour(juce::Colour(0xff94a3b8));
        g.setFont(juce::Font(juce::FontOptions(12.0f)));
        g.drawFittedText("No style sections detected", juce::Rectangle<int>(scr1.getX() + 12.0f, scr1.getY() + 112.0f,
                         scr1.getWidth() - 24.0f, 70), juce::Justification::centred, 2);
    }

    // SCREEN 2 (Right of display: ONLY mixer OR arranger section view, switched by rightViewToggleRect)
    const juce::Rectangle<float> scr2(630.0f, 70.0f, 908.0f, 326.0f);
    g.setColour(juce::Colour(0xff050911));
    g.fillRoundedRectangle(scr2, 8.0f);
    g.setColour(juce::Colour(0xff334155));
    g.drawRoundedRectangle(scr2, 8.0f, 2.0f);
    g.setColour(juce::Colour(0xff0d1f36));
    g.fillRoundedRectangle(scr2.getX() + 4.0f, scr2.getY() + 4.0f, scr2.getWidth() - 8.0f, 28.0f, 5.0f);

    g.setColour(juce::Colour(0xff93c5fd));
    g.setFont(juce::Font(juce::FontOptions(10.0f).withStyle("Bold")));
    g.drawText(mixerBankMode == 0 ? "SOLO SOUND MIXER" : "ARRANGER STYLE MIXER",
               642, 74, 500, 20, juce::Justification::left);
    {
        static const char* soloBankNames[8]  = { "T1", "T2", "T3", "T4", "T5", "T6", "T7", "T8" };
        const int slotCount = (mixerBankMode == 0) ? 3 : getActiveStyleTrackCount();
        const float colW = (scr2.getWidth() - 24.0f) / static_cast<float>(juce::jmax(1, slotCount));

        if (mixerBankMode == 1 && slotCount == 0) {
            g.setColour(juce::Colour(0xff94a3b8));
            g.setFont(juce::Font(juce::FontOptions(18.0f).withStyle("Bold")));
            g.drawFittedText("LOAD A STYLE TO DISPLAY ITS ARRANGER TRACKS",
                             scr2.toNearestInt().reduced(24), juce::Justification::centred, 2);
        }

        for (int i = 0; i < slotCount; ++i) {
            const int trk = getBoundTrackForSlot(i);
            const float cx = scr2.getX() + 12.0f + i * colW;
            const juce::Rectangle<float> slot(cx + 4.0f, scr2.getY() + 40.0f, colW - 8.0f, scr2.getHeight() - 52.0f);
            g.setColour(juce::Colour(0xff0c1624));
            g.fillRoundedRectangle(slot, 5.0f);
            g.setColour(juce::Colour(0xff1e3a5f));
            g.drawRoundedRectangle(slot, 5.0f, 1.0f);

            const juce::String label = (mixerBankMode == 0)
                ? juce::String(soloBankNames[juce::jlimit(0, 7, trk)])
                : styleTrackLabels[static_cast<size_t>(juce::jlimit(0, 7, i))].upToFirstOccurrenceOf("\n", false, false);
            g.setColour(juce::Colour(0xffe2e8f0));
            g.setFont(juce::Font(juce::FontOptions(10.5f).withStyle("Bold")));
            g.drawText(label, static_cast<int>(slot.getX()), static_cast<int>(slot.getY() + 4.0f), static_cast<int>(slot.getWidth()), 18, juce::Justification::centred);

            const juce::Rectangle<float> meter(slot.getCentreX() - 10.0f, slot.getY() + 26.0f, 20.0f, slot.getHeight() - 150.0f);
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
        }
    }

    // Hardware transport & section bar above keyboard
    const juce::Rectangle<float> barRect(54.0f, 412.0f, 1492.0f, 64.0f);
    g.setColour(juce::Colour(0xff12161c));
    g.fillRoundedRectangle(barRect, 5.0f);
    g.setColour(juce::Colour(0xff475569));
    g.drawRoundedRectangle(barRect, 5.0f, 1.0f);

    g.setColour(juce::Colour(0xffcbd5e1));
    g.setFont(juce::Font(juce::FontOptions(9.0f).withStyle("Bold")));
    g.drawText("START MODE", 764, 415, 160, 12, juce::Justification::centred);
    g.drawText("HOLD", 936, 415, 86, 12, juce::Justification::centred);
    g.drawText("START / STOP", 1054, 415, 96, 12, juce::Justification::centred);
    g.drawText("TEMPO", 1418, 415, 110, 12, juce::Justification::centred);

    // The redundant Fill, arrow and bracket transport mini-buttons were removed.
    // Main START / STOP button remains the single transport control.

    // Pitch bend and modulation sit beside the lower-left edge of the enlarged keyboard.
    // In compact mode they retain their original upper-left position.
    const float wheelPitchY = keyboardVisible ? 666.0f : 506.0f;
    const float wheelModY   = keyboardVisible ? 684.0f : 506.0f;
    const float wheelBayY   = keyboardVisible ? 642.0f : 476.0f;
    const float wheelBayH   = keyboardVisible ? 228.0f : 214.0f;
    const juce::Rectangle<float> wheelBay(14.0f, wheelBayY, 128.0f, wheelBayH);
    juce::ColourGradient wbGrad(juce::Colour(0xff2c3138), wheelBay.getX(), wheelBay.getY(), juce::Colour(0xff11151b), wheelBay.getRight(), wheelBay.getBottom(), false);
    g.setGradientFill(wbGrad);
    g.fillRoundedRectangle(wheelBay, 8.0f);
    for (int w = 0; w < 2; ++w) {
        const float wx = 32.0f + w * 54.0f;
        const float wy = (w == 0 ? wheelPitchY : wheelModY);
        const float wh = (w == 0 ? 178.0f : 160.0f);
        g.setColour(juce::Colour(0xff070a0e));
        g.fillRoundedRectangle(wx, wy, 36.0f, wh, 5.0f);
        g.setColour(juce::Colour(0xff38bdf8));
        g.fillRoundedRectangle(wx + 3.0f, wy + wh * 0.44f, 30.0f, 18.0f, 3.0f);
        g.setColour(juce::Colour(0xffcbd5e1));
        g.setFont(juce::Font(juce::FontOptions(9.0f).withStyle("Bold")));
        g.drawText(w == 0 ? "PITCH" : "MOD", static_cast<int>(wx - 4), static_cast<int>(wy - 19.0f), 44, 14, juce::Justification::centred);
    }

    // Zone 1-3 routing is displayed in its own resizable floating window.

    // Chord readout pill above keyboard left corner
    g.setColour(juce::Colour(0xff34d399));
    g.setFont(juce::Font(juce::FontOptions(12.0f).withStyle("Bold")));
    g.drawText("CHORD: " + processor.currentChord.name, 148, 456, 220, 18, juce::Justification::left);
}

void TyrosArrangerEditor::paintOverChildren(juce::Graphics& g) {
    const float virtH = keyboardVisible ? 930.0f : 700.0f;
    const float scale = juce::jmin(getWidth() / 1600.0f, getHeight() / virtH) * uiScale;
    const float ox = (getWidth() - 1600.0f * scale) * 0.5f, oy = (getHeight() - virtH * scale) * 0.5f;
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
    const float virtH = keyboardVisible ? 930.0f : 700.0f;
    const float scale = juce::jmin(getWidth() / 1600.0f, getHeight() / virtH) * uiScale;
    const float ox = (getWidth() - 1600.0f * scale) * 0.5f, oy = (getHeight() - virtH * scale) * 0.5f;
    const juce::Point<float> p((e.position.x - ox) / juce::jmax(0.01f, scale),
                               (e.position.y - oy) / juce::jmax(0.01f, scale));

    for (int i = 0; i < visibleSectionCount; ++i) {
        if (partTiles[static_cast<size_t>(i)].contains(p)) {
            processor.requestSection(visibleSectionTypes[static_cast<size_t>(i)]);
            repaint();
            return;
        }
    }

}

void TyrosArrangerEditor::rebuildVisibleSectionTiles() {
    for (auto& tile : partTiles) tile = {};
    visibleSectionCount = 0;
    for (int i = 0; i < kStyleSectionCount; ++i) {
        const auto section = static_cast<SectionType>(i);
        if (processor.styParser.hasSection(section))
            visibleSectionTypes[static_cast<size_t>(visibleSectionCount++)] = section;
    }

    if (visibleSectionCount == 0) return;
    constexpr float x = 78.0f;
    constexpr float y = 174.0f;
    constexpr float totalWidth = 530.0f;
    constexpr float gapX = 5.0f;
    constexpr float gapY = 6.0f;
    constexpr float tileWidth = (totalWidth - 3.0f * gapX) / 4.0f;
    constexpr float maxTileHeight = 60.0f;
    const int rows = (visibleSectionCount + 3) / 4;
    const float tileHeight = juce::jmin(maxTileHeight, (204.0f - (rows - 1) * gapY) / rows);

    for (int i = 0; i < visibleSectionCount; ++i) {
        const int col = i % 4;
        const int row = i / 4;
        partTiles[static_cast<size_t>(i)] = {
            x + col * (tileWidth + gapX),
            y + row * (tileHeight + gapY),
            tileWidth,
            tileHeight
        };
    }
}

void TyrosArrangerEditor::resized() {
    const float virtH = keyboardVisible ? 930.0f : 700.0f;
    const float scale = juce::jmin(getWidth() / 1600.0f, getHeight() / virtH) * uiScale;
    const float ox = (getWidth() - 1600.0f * scale) * 0.5f, oy = (getHeight() - virtH * scale) * 0.5f;
    auto toScreen = [&](float px, float py, float pw, float ph) {
        return juce::Rectangle<int>(juce::roundToInt(ox + px * scale), juce::roundToInt(oy + py * scale),
                                    juce::jmax(1, juce::roundToInt(pw * scale)), juce::jmax(1, juce::roundToInt(ph * scale)));
    };

    for (auto& selector : soloZoneSelectors)
        selector.setVisible(false);

    for (int i = 0; i < 16; ++i) {
        trackNameLabels[i].setVisible(false);
        trackToneLabels[i].setVisible(false);
        soloButtons[i].setVisible(false);
        muteButtons[i].setVisible(false);
        volSliders[i].setVisible(false);
        panSliders[i].setVisible(false);
        octaveTransposeSelectors[i].setVisible(false);
        pluginSelectButtons[i].setVisible(false);
        pluginOpenButtons[i].setVisible(false);
    }

    // Screen 1 section tiles are rebuilt from the currently loaded style.
    rebuildVisibleSectionTiles();

    // Section & Transport buttons above keyboard (including visible startModeSelector & holdModeBtn)
    for (int i = 0; i < kStyleSectionCount; ++i)
        sectionButtons[i].setVisible(false);

    breakBtnRect      = { 548.0f, 430.0f, 56.0f, 34.0f };
    startModeSelector.setVisible(true);
    startModeSelector.setBounds(toScreen(764.0f, 430.0f, 160.0f, 34.0f));
    chordModeSelector.setVisible(true);
    chordModeSelector.setBounds(toScreen(610.0f, 430.0f, 144.0f, 34.0f));
    holdModeBtn.setVisible(true);
    holdModeBtn.setBounds(toScreen(936.0f, 430.0f, 86.0f, 34.0f));
    startStopBtn.setBounds(toScreen(1054.0f, 428.0f, 96.0f, 38.0f));
    transportPlayRect = { 1164.0f, 430.0f, 42.0f, 34.0f };
    transportStopRect = { 1212.0f, 430.0f, 42.0f, 34.0f };
    tempoSlider.setBounds(toScreen(1430.0f, 422.0f, 86.0f, 52.0f));
    dawSyncButton.setBounds(toScreen(1320.0f, 432.0f, 100.0f, 28.0f));

    // When the keyboard is open, place the performance wheels beside its lower edge.
    // Pitch bend is deliberately a little higher than modulation for easier access.
    const float wheelPitchY = keyboardVisible ? 666.0f : 506.0f;
    const float wheelModY   = keyboardVisible ? 684.0f : 506.0f;
    pitchWheelSlider.setBounds(toScreen(35.0f, wheelPitchY, 30.0f, 178.0f));
    modulationWheelSlider.setBounds(toScreen(89.0f, wheelModY, 30.0f, 160.0f));

    // Top-right utility buttons
    uiScaleSelector.setBounds(toScreen(944.0f, 24.0f, 76.0f, 26.0f));
    loadStyBtn.setBounds(toScreen(1156.0f, 24.0f, 108.0f, 26.0f));
    scanPluginsBtn.setBounds(toScreen(1272.0f, 24.0f, 104.0f, 26.0f));
    vstOptionsBtn.setBounds(toScreen(1384.0f, 24.0f, 114.0f, 26.0f));
    keyboardToggleBtn.setBounds(toScreen(1026.0f, 24.0f, 122.0f, 26.0f));
    scanStatusLabel.setBounds(toScreen(382.0f, 42.0f, 760.0f, 20.0f));

    // Two stable, dedicated mixer views; no click-through painted hit regions.
    arrangerMixerBtn.setBounds(toScreen(1168.0f, 74.0f, 172.0f, 24.0f));
    soloSoundsBtn.setBounds(toScreen(1348.0f, 74.0f, 180.0f, 24.0f));

    // 3 Solo Layer toggles + VST selectors + track selectors
    const float zoneY = 482.0f;
    for (int z = 0; z < 3; ++z) {
        const float zx = 64.0f + z * 498.0f;
        soloZoneBoxes[static_cast<size_t>(z)] = { zx, zoneY, 484.0f, 44.0f };
        layerEnableButtons[static_cast<size_t>(z)].setBounds(toScreen(zx + 216.0f, zoneY + 8.0f, 62.0f, 28.0f));
        layerPluginButtons[static_cast<size_t>(z)].setBounds(toScreen(zx + 284.0f, zoneY + 8.0f, 54.0f, 28.0f));
        // The redundant T1/T2/T3 combo boxes above the keyboard are intentionally hidden.
        // Their routing values remain stored and continue to drive the three live zones.
        soloZoneSelectors[static_cast<size_t>(z)].setVisible(false);
    }

    // Mixer lives EXCLUSIVELY on the right side of the display:
    // Solo bank follows the three configured live layers; arranger bank follows the active style channels.
    const int activeCount = rightPanelArrangerView ? 0 : ((mixerBankMode == 0) ? 3 : getActiveStyleTrackCount());
    static const char* soloNames[8]  = { "T1", "T2", "T3", "T4", "T5", "T6", "T7", "T8" };
    const float mixX = 642.0f, mixY = 112.0f, mixW = 884.0f, mixH = 276.0f;
    const float colW = mixW / static_cast<float>(juce::jmax(1, activeCount));
    for (int i = 0; i < activeCount; ++i) {
        const int trk = getBoundTrackForSlot(i);
        const float tx = mixX + i * colW;
        trackNameLabels[i].setVisible(true);
        trackToneLabels[i].setVisible(true);
        const juce::String lbl = (mixerBankMode == 0)
            ? juce::String(soloNames[juce::jlimit(0, 7, trk)])
            : styleTrackLabels[static_cast<size_t>(juce::jlimit(0, 7, i))].upToFirstOccurrenceOf("\n", false, false);
        const juce::String toneName = (mixerBankMode == 1)
            ? styleTrackLabels[static_cast<size_t>(juce::jlimit(0, 7, i))].fromFirstOccurrenceOf("\n", false, false)
            : ((processor.tracks[trk].hostedPluginName != "INT")
                ? processor.tracks[trk].hostedPluginName : juce::String("Internal Synth"));
        trackNameLabels[i].setText(lbl, juce::dontSendNotification);
        trackToneLabels[i].setText(toneName, juce::dontSendNotification);
        trackNameLabels[i].setBounds(toScreen(tx + 2.0f, mixY + 1.0f, colW - 4.0f, 18.0f));
        trackToneLabels[i].setBounds(toScreen(tx + 2.0f, mixY + 19.0f, colW - 4.0f, 16.0f));
        soloButtons[i].setVisible(true);
        soloButtons[i].setToggleState(processor.tracks[trk].solo.load(), juce::dontSendNotification);
        soloButtons[i].setBounds(toScreen(tx + 4.0f, mixY + 38.0f, (colW - 10.0f) * 0.5f, 20.0f));
        muteButtons[i].setVisible(true);
        muteButtons[i].setToggleState(processor.tracks[trk].muted.load(), juce::dontSendNotification);
        muteButtons[i].setBounds(toScreen(tx + 6.0f + (colW - 10.0f) * 0.5f, mixY + 38.0f, (colW - 10.0f) * 0.5f, 20.0f));
        volSliders[i].setVisible(true);
        volSliders[i].setValue(processor.tracks[trk].volume.load(), juce::dontSendNotification);
        volSliders[i].setBounds(toScreen(tx + 12.0f, mixY + 60.0f, colW - 24.0f, 126.0f));
        panSliders[i].setVisible(true);
        panSliders[i].setValue(processor.tracks[trk].pan.load(), juce::dontSendNotification);
        panSliders[i].setBounds(toScreen(tx + (colW - 54.0f) * 0.5f, mixY + 178.0f, 54.0f, 48.0f));
        octaveTransposeSelectors[i].setVisible(true);
        octaveTransposeSelectors[i].setSelectedId(
            juce::jlimit(-24, 24, processor.tracks[trk].octaveTranspose.load()) + 25,
            juce::dontSendNotification);
        octaveTransposeSelectors[i].setBounds(toScreen(tx + 5.0f, mixY + 228.0f, colW - 10.0f, 18.0f));
        pluginSelectButtons[i].setVisible(true);
        pluginSelectButtons[i].setButtonText(processor.tracks[trk].hostedPluginName);
        pluginSelectButtons[i].setBounds(toScreen(tx + 4.0f, mixY + mixH - 30.0f, colW - 30.0f, 22.0f));
        pluginOpenButtons[i].setVisible(true);
        pluginOpenButtons[i].setBounds(toScreen(tx + colW - 24.0f, mixY + mixH - 30.0f, 20.0f, 22.0f));
    }

    // Six-octave keyboard: C2 through B7 (42 white keys). Widening the window
    // increases key width instead of extending past MIDI 108 and duplicating notes.
    pianoKeyboard.setKeySpan(36, 42);
    pianoKeyboard.setZoneSplits(processor.splitPoint.load(), processor.soloSplitPoint1.load(), processor.soloSplitPoint2.load());
    const auto kbRect = toScreen(148.0f, 548.0f, 1404.0f, 362.0f);
    pianoKeyboard.setVisible(keyboardVisible);
    splitPointMarker.setVisible(keyboardVisible);
    pianoKeyboard.setBounds(kbRect);
    splitPointMarker.setBounds(kbRect.getX(), kbRect.getY() - juce::roundToInt(26.0f * scale),
                                kbRect.getWidth(), juce::roundToInt(24.0f * scale));
    splitPointMarker.setSplitPoints(processor.splitPoint.load(), processor.soloSplitPoint1.load(), processor.soloSplitPoint2.load());
}
