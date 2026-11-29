/* Copyright (c) 2025, Christian Ahrens
 *
 * This file is part of Mema <https://github.com/ChristianAhrens/Mema>
 *
 * This tool is free software; you can redistribute it and/or modify it under
 * the terms of the GNU Lesser General Public License version 3.0 as published
 * by the Free Software Foundation.
 *
 * This tool is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS
 * FOR A PARTICULAR PURPOSE.  See the GNU Lesser General Public License for more
 * details.
 *
 * You should have received a copy of the GNU Lesser General Public License
 * along with this tool; if not, write to the Free Software Foundation, Inc.,
 * 51 Franklin Street, Fifth Floor, Boston, MA 02110-1301 USA.
 */

#include "WaveformAudioComponent.h"

#include "../MemaMoAppConfiguration.h" // include to enable trigger cfg dump

#include <CustomLookAndFeel.h>


namespace Mema
{

//==============================================================================
class CustomPaintingAudioVisualiserComponent : public juce::AudioVisualiserComponent
{
public:
    //==============================================================================
    CustomPaintingAudioVisualiserComponent(int initialNumChannels)
        : juce::AudioVisualiserComponent(initialNumChannels) {};
    virtual ~CustomPaintingAudioVisualiserComponent() = default;

    void setColours(juce::Colour tc,  juce::Colour bc, juce::Colour wc, juce::Colour lc = juce::Colours::transparentBlack)
    {
        m_lineColour = lc;
        m_trackColour = tc;
        m_waveformColour = wc;
        
        juce::AudioVisualiserComponent::setColours(bc, wc);
    };

    //==============================================================================
    void paintChannel(juce::Graphics& g, juce::Rectangle<float> area,
        const Range<float>* levels, int numLevels, int nextSample) override
    {
        auto margin = area.getHeight() * 0.05f;
        margin = jlimit(1.0f, 3.0f, margin);

        area.reduce(margin, margin);

        // the strip is a recessed box with rounded corners and a faint centre line
        g.setColour(m_trackColour);
        g.fillRoundedRectangle(area, static_cast<float>(JUCEAppBasics::Theme::Size::plateRadius));
        g.setColour(m_lineColour.withMultipliedAlpha(JUCEAppBasics::Theme::Alpha::separator));
        g.drawHorizontalLine(juce::roundToInt(area.getCentreY()), area.getX() + 4.0f, area.getRight() - 4.0f);

        juce::Path p;
        getChannelAsPath(p, levels, numLevels, nextSample);

        g.setColour(m_waveformColour);
        g.fillPath(p, juce::AffineTransform::fromTargetPoints(0.0f, -1.0f, area.getX(), area.getY(),
            0.0f, 1.0f, area.getX(), area.getBottom(),
            (float)numLevels, -1.0f, area.getRight(), area.getY()));
    }

private:
    juce::Colour m_trackColour = juce::Colours::white;
    juce::Colour m_lineColour = juce::Colours::transparentBlack;
    juce::Colour m_waveformColour = juce::Colours::grey;
};


//==============================================================================
WaveformAudioComponent::WaveformAudioComponent()
    : AbstractAudioVisualizer()
{
    m_waveformsComponent = std::make_unique<CustomPaintingAudioVisualiserComponent>(m_numVisibleChannels);
    m_waveformsComponent->setBufferSize(2048);
    m_waveformsComponent->setRepaintRate(20);
    addAndMakeVisible(m_waveformsComponent.get());

    m_chNumSelButton = std::make_unique<juce::DrawableButton>("SelectChannelcount", juce::DrawableButton::ButtonStyle::ImageFitted);
    m_chNumSelButton->setTooltip("Select number of visible channels.");
    m_chNumSelButton->onClick = [this] {
        juce::PopupMenu settingsMenu;
        for (int i = 1; i <= m_numAvailableChannels; i++)
            settingsMenu.addItem(i, juce::String(i));
        settingsMenu.showMenuAsync(juce::PopupMenu::Options(), [=](int selectedId) {
            if (selectedId < 1)
                return; // menu was dismissed without a selection, keep the current channel count
            setNumVisibleChannels(selectedId);
            if (JUCEAppBasics::AppConfigurationBase::getInstance())
                JUCEAppBasics::AppConfigurationBase::getInstance()->triggerConfigurationDump(false);
        });
    };
    m_chNumSelButton->setAlwaysOnTop(true);
    m_chNumSelButton->setColour(juce::DrawableButton::ColourIds::backgroundColourId, juce::Colours::transparentBlack);
    m_chNumSelButton->setColour(juce::DrawableButton::ColourIds::backgroundOnColourId, juce::Colours::transparentBlack);
    addAndMakeVisible(m_chNumSelButton.get());

    lookAndFeelChanged();
}

WaveformAudioComponent::~WaveformAudioComponent()
{
}

void WaveformAudioComponent::paint(Graphics& g)
{
    AbstractAudioVisualizer::paint(g);

    auto visuArea = getLocalBounds();
    auto legendArea = visuArea.removeFromRight(m_legendWidth);

    // fill legend area background
    g.setColour(getLookAndFeel().findColour(juce::ResizableWindow::backgroundColourId));
    g.fillRect(legendArea);

    // draw legend, simply number the waveforms from 1..n
    if (m_numVisibleChannels > 0)
    {
        g.setFont(JUCEAppBasics::Theme::Type::body);
        const auto textColour = getLookAndFeel().findColour(juce::TextButton::textColourOnId);
        auto singleWaveformHeight = legendArea.getHeight() / m_numVisibleChannels;
        for (int i = 1; i <= m_numVisibleChannels; ++i)
        {
            const auto hasSignal = static_cast<size_t>(i) <= m_channelHasSignal.size() && m_channelHasSignal[static_cast<size_t>(i - 1)];
            g.setColour(hasSignal ? textColour : textColour.withMultipliedAlpha(JUCEAppBasics::Theme::Alpha::mutedText));
            g.drawText(juce::String(i), legendArea.removeFromTop(singleWaveformHeight), juce::Justification::centred, true);
        }
    }
}

void WaveformAudioComponent::resized()
{
    auto bounds = getLocalBounds();
    auto visuArea = bounds;
    auto legendArea = visuArea.removeFromRight(m_legendWidth);
    ignoreUnused(legendArea);

    if (m_waveformsComponent)
        m_waveformsComponent->setBounds(visuArea);

    if (m_chNumSelButton)
        m_chNumSelButton->setBounds(bounds.removeFromBottom(22).removeFromLeft(22));

    AbstractAudioVisualizer::resized();
}

void WaveformAudioComponent::lookAndFeelChanged()
{
    if (m_waveformsComponent)
        m_waveformsComponent->setColours(
            getLookAndFeel().findColour(juce::Slider::backgroundColourId),
            getLookAndFeel().findColour(juce::ResizableWindow::backgroundColourId),
            getLookAndFeel().findColour(JUCEAppBasics::CustomLookAndFeel::MeteringRmsColourId),
            getLookAndFeel().findColour(JUCEAppBasics::CustomLookAndFeel::SurfaceLineColourId));

    auto chNumSelButtonDrawable = juce::Drawable::createFromSVGString(BinaryData::waves24px_svg);
    chNumSelButtonDrawable->replaceColour(juce::Colours::black, getLookAndFeel().findColour(juce::TextButton::ColourIds::textColourOnId));
    m_chNumSelButton->setImages(chNumSelButtonDrawable.get());
}

void WaveformAudioComponent::processingDataChanged(AbstractProcessorData* data)
{
    if (!data)
        if (!data)
            return;

    switch (data->GetDataType())
    {
    case AbstractProcessorData::AudioSignal:
    {
        ProcessorAudioSignalData* sd = static_cast<ProcessorAudioSignalData*>(data);
        if (sd->GetChannelCount() > 0)
        {
            if (m_numAvailableChannels != sd->getNumChannels())
            {
                auto init = (0 == m_numAvailableChannels) && (1 == m_numVisibleChannels);
                m_numAvailableChannels = sd->getNumChannels();
                if (init)
                    setNumVisibleChannels(m_numAvailableChannels);
            }
            if (m_waveformsComponent)
            {
                m_waveformsComponent->pushBuffer(*sd);
            }

            // the channel numbers are muted while a channel is silent
            auto changed = false;
            m_channelHasSignal.resize(static_cast<size_t>(sd->getNumChannels()), false);
            for (int ch = 0; ch < sd->getNumChannels(); ++ch)
            {
                const auto hasSignal = sd->getMagnitude(ch, 0, sd->getNumSamples()) > 0.0001f;
                if (hasSignal != m_channelHasSignal[static_cast<size_t>(ch)])
                {
                    m_channelHasSignal[static_cast<size_t>(ch)] = hasSignal;
                    changed = true;
                }
            }
            if (changed)
                repaint();
        }
        else
            break;
        notifyChanges();
        break;
    }
    case AbstractProcessorData::Level:
    case AbstractProcessorData::Spectrum:
    case AbstractProcessorData::Invalid:
    default:
        break;
    }
}

void WaveformAudioComponent::setNumVisibleChannels(int numChannels)
{
    m_numVisibleChannels = numChannels;
    if (m_waveformsComponent)
        m_waveformsComponent->setNumChannels(numChannels);
}

int WaveformAudioComponent::getNumVisibleChannels()
{
    return m_numVisibleChannels;
}


}
