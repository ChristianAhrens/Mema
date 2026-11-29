// Renders a sheet of the basic blocks (select, mute, tick box, combo box, crosspoint, level meter) in Dark and Light with every
// accent, to check the colours and the text on the accent by eye. Pass the output file as the first command line argument.
#include <JuceHeader.h>
#include "MemaProcessorEditor/MeterbridgeComponent.h"
#include "MemaProcessorEditor/CrosspointsControlComponent.h"
#include "CustomLookAndFeel.h"

struct Row : public juce::Component {
    juce::TextButton sel{"Select"}, mute{"M"}, off{"Off"};
    juce::ToggleButton tick{"Tick"};
    juce::ComboBox combo;
    Mema::CrosspointComponent xp{ {0,0} };
    Mema::MeterbridgeComponent meter{ Mema::MeterbridgeComponent::Direction::Horizontal };
    Row() {
        sel.setClickingTogglesState(true); sel.setToggleState(true, juce::dontSendNotification);
        mute.setClickingTogglesState(true); mute.setToggleState(true, juce::dontSendNotification);
        tick.setToggleState(true, juce::dontSendNotification);
        combo.addItem("Combo", 1); combo.setSelectedId(1);
        xp.setChecked(true); xp.setFactor(0.6f);
        meter.setChannelCount(4);
        Mema::ProcessorLevelData d;
        for (int i = 1; i <= 4; ++i) { auto g = juce::Decibels::decibelsToGain(-6.0f * i); d.SetLevel(i, Mema::ProcessorLevelData::LevelVal(g * 1.2f, g, g * 1.4f, -80.0f)); }
        meter.processingDataChanged(&d);
        for (auto* c : std::initializer_list<juce::Component*>{ &sel, &mute, &off, &tick, &combo, &xp, &meter }) addAndMakeVisible(c);
    }
    void paint(juce::Graphics& g) override { g.fillAll(findColour(juce::ResizableWindow::backgroundColourId)); }
    void resized() override {
        auto b = getLocalBounds().reduced(6);
        sel.setBounds(b.removeFromLeft(60)); b.removeFromLeft(6);
        mute.setBounds(b.removeFromLeft(30)); b.removeFromLeft(6);
        off.setBounds(b.removeFromLeft(40)); b.removeFromLeft(6);
        tick.setBounds(b.removeFromLeft(50)); b.removeFromLeft(6);
        combo.setBounds(b.removeFromLeft(80)); b.removeFromLeft(6);
        xp.setBounds(b.removeFromLeft(36)); b.removeFromLeft(6);
        meter.setBounds(b.removeFromLeft(120));
    }
};

class App : public juce::JUCEApplication {
public:
    const juce::String getApplicationName() override { return "shot"; }
    const juce::String getApplicationVersion() override { return "1"; }
    void initialise(const juce::String& commandLine) override {
        const int rowH = 72, rowW = 460;
        juce::Image sheet(juce::Image::ARGB, 2 * rowW * 2, JUCEAppBasics::Theme::numAccentColours * rowH * 2, true);
        juce::Graphics sg(sheet);
        int col = 0;
        for (auto style : { JUCEAppBasics::CustomLookAndFeel::PS_Dark, JUCEAppBasics::CustomLookAndFeel::PS_Light })
        {
            for (int a = 0; a < JUCEAppBasics::Theme::numAccentColours; ++a)
            {
                JUCEAppBasics::CustomLookAndFeel laf(style);
                laf.setAccentColour(JUCEAppBasics::Theme::getAccentColour(JUCEAppBasics::Theme::getAccentColourByIndex(a)));
                Row r; r.setLookAndFeel(&laf);
                r.sel.setColour(juce::TextButton::buttonOnColourId, laf.findColour(JUCEAppBasics::CustomLookAndFeel::MeteringRmsColourId));
                r.mute.setColour(juce::TextButton::buttonOnColourId, laf.findColour(JUCEAppBasics::CustomLookAndFeel::StateMuteColourId));
                JUCEAppBasics::CustomLookAndFeel::markAsMuteButton(r.mute);
                r.setSize(rowW, rowH);
                auto img = r.createComponentSnapshot(r.getLocalBounds(), true, 2.0f);
                sg.drawImageAt(img, col * rowW * 2, a * rowH * 2);
                r.setLookAndFeel(nullptr);
            }
            ++col;
        }
        juce::File out(commandLine.unquoted().isNotEmpty() ? juce::File::getCurrentWorkingDirectory().getChildFile(commandLine.unquoted()) : juce::File::getCurrentWorkingDirectory().getChildFile("ThemeSheet.png"));
        out.deleteFile();
        juce::FileOutputStream os(out);
        juce::PNGImageFormat().writeImageToStream(sheet, os);
        quit();
    }
    void shutdown() override {}
};
START_JUCE_APPLICATION(App)
