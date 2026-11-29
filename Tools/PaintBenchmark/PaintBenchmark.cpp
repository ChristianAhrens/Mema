// Paint cost of the heaviest views, in milliseconds per paint at 2x. Run it on a revision before and after a change and compare;
// set BENCH_SOFTWARE_RENDERER=1 to paint with the software renderer, which is what a Linux target such as the Pi 5 uses.
#include <JuceHeader.h>
#include "MemaClientCommon/TwoDFieldOutputComponent.h"
#include "MemaProcessorEditor/MeterbridgeComponent.h"
#include "MemaProcessorEditor/CrosspointsControlComponent.h"

static double timePaints(juce::Component& c, int n, float scale)
{
    juce::Image img(juce::Image::ARGB, juce::roundToInt(c.getWidth() * scale), juce::roundToInt(c.getHeight() * scale), true, std::getenv("BENCH_SOFTWARE_RENDERER") ? static_cast<const juce::ImageType&>(juce::SoftwareImageType()) : static_cast<const juce::ImageType&>(juce::NativeImageType()));
    for (int i = 0; i < 10; ++i) { juce::Graphics g(img); g.addTransform(juce::AffineTransform::scale(scale)); c.paintEntireComponent(g, true); }
    auto t0 = juce::Time::getHighResolutionTicks();
    for (int i = 0; i < n; ++i) { juce::Graphics g(img); g.addTransform(juce::AffineTransform::scale(scale)); c.paintEntireComponent(g, true); }
    return juce::Time::highResolutionTicksToSeconds(juce::Time::getHighResolutionTicks() - t0) * 1000.0 / n;
}

class App : public juce::JUCEApplication {
public:
    const juce::String getApplicationName() override { return "bench"; }
    const juce::String getApplicationVersion() override { return "1"; }
    void initialise(const juce::String&) override {
        JUCEAppBasics::CustomLookAndFeel laf(JUCEAppBasics::CustomLookAndFeel::PS_Dark);
        laf.setAccentColour(juce::Colours::forestgreen);
        const int n = 300;
        {
            Mema::MeterbridgeComponent c(Mema::MeterbridgeComponent::Direction::Horizontal);
            c.setLookAndFeel(&laf); c.setChannelCount(16); c.setBounds(0, 0, 800, 500);
            Mema::ProcessorLevelData d;
            for (int i = 1; i <= 16; ++i) { auto g = juce::Decibels::decibelsToGain(-3.0f - 4.0f * (i % 8)); d.SetLevel(i, Mema::ProcessorLevelData::LevelVal(g * 1.2f, g, g * 1.4f, -80.0f)); }
            c.processingDataChanged(&d);
            std::printf("meterbridge 16ch 800x500 @2x: %.3f ms/paint\n", timePaints(c, n, 2.0f));
            c.setLookAndFeel(nullptr);
        }
        {
            Mema::TwoDFieldOutputComponent c;
            c.setLookAndFeel(&laf); c.setChannelConfiguration(juce::AudioChannelSet::create7point1point4()); c.setBounds(0, 0, 800, 680);
            Mema::ProcessorLevelData d;
            for (int i = 1; i <= 12; ++i) { auto g = juce::Decibels::decibelsToGain(-3.0f - 5.0f * (i % 6)); d.SetLevel(i, Mema::ProcessorLevelData::LevelVal(g * 1.2f, g, g * 1.4f, -80.0f)); }
            c.processingDataChanged(&d);
            std::printf("2D field 7.1.4 800x680 @2x: %.3f ms/paint\n", timePaints(c, n, 2.0f));
            c.setLookAndFeel(nullptr);
        }
        {
            Mema::CrosspointsControlComponent c;
            c.setLookAndFeel(&laf); c.setIOCount(16, 16); 
            for (int i = 0; i < 16; ++i) for (int o = 0; o < 16; ++o) { c.setCrosspointEnabledValue((uint16_t)i, (uint16_t)o, i == o, -1); c.setCrosspointFactorValue((uint16_t)i, (uint16_t)o, 0.6f, -1); }
            auto sz = c.getRequiredSize(); c.setBounds(0, 0, sz.getWidth(), sz.getHeight());
            std::printf("crosspoints 16x16 %dx%d @2x: %.3f ms/paint\n", sz.getWidth(), sz.getHeight(), timePaints(c, n, 2.0f));
            c.setLookAndFeel(nullptr);
        }
        quit();
    }
    void shutdown() override {}
};
START_JUCE_APPLICATION(App)
