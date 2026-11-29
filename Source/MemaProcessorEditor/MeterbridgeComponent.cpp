/* Copyright (c) 2024-2025, Christian Ahrens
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

#include "MeterbridgeComponent.h"

#include <numeric>

#include <CustomLookAndFeel.h>

namespace Mema
{

//==============================================================================
MeterbridgeComponent::MeterbridgeComponent()
    : AbstractAudioVisualizer()
{
    setUsesValuesInDB(true);
    setRefreshFrequency(15);

#ifdef DEBUG_LEVELDATA
    auto p = 0.001f;
    auto r = 0.01f;
    auto h = 0.1f;

    Mema::ProcessorLevelData::LevelVal l1(p, r, h, -90.0f);
    Mema::ProcessorLevelData::LevelVal l2(p, r, h, -10.0f);
    Mema::ProcessorLevelData::LevelVal l3(p, r, h, -70.0f);
    Mema::ProcessorLevelData::LevelVal l4(p, r, h, -50.0f);

    auto p1 = l1.GetFactorPEAKdB();
    auto r1 = l1.GetFactorRMSdB();
    auto h1 = l1.GetFactorHOLDdB();

    auto p2 = l2.GetFactorPEAKdB();
    auto r2 = l2.GetFactorRMSdB();
    auto h2 = l2.GetFactorHOLDdB();

    auto p3 = l3.GetFactorPEAKdB();
    auto r3 = l3.GetFactorRMSdB();
    auto h3 = l3.GetFactorHOLDdB();

    auto p4 = l4.GetFactorPEAKdB();
    auto r4 = l4.GetFactorRMSdB();
    auto h4 = l4.GetFactorHOLDdB();
#endif
}

MeterbridgeComponent::MeterbridgeComponent(Direction direction)
    : MeterbridgeComponent()
{
    setDirection(direction);
}

MeterbridgeComponent::~MeterbridgeComponent()
{

}

namespace
{
constexpr int scaleGutterWidth = 24;    ///< width of the column that holds the scale labels or the channel numbers
constexpr int labelStripHeight = 14;    ///< height of the strip below the bars (channel numbers or scale labels)
constexpr int minSizeForLabels = 60;    ///< below this size of the component the labels are left out, only the grid is drawn

/** The tick marks of the level scale: position in 0..1 along the bars and the label. */
std::vector<std::pair<float, juce::String>> getScaleTicks(bool usesValuesInDB)
{
    auto ticks = std::vector<std::pair<float, juce::String>>();
    if (usesValuesInDB)
    {
        const auto mindB = static_cast<float>(ProcessorDataAnalyzer::getGlobalMindB());
        const auto maxdB = static_cast<float>(ProcessorDataAnalyzer::getGlobalMaxdB());
        for (auto dB : { 0, -6, -12, -24, -48, -80 })
            ticks.push_back({ (static_cast<float>(dB) - mindB) / (maxdB - mindB), juce::String(dB) });
    }
    else
    {
        ticks = { { 0.0f, "0" }, { 0.5f, "0.5" }, { 1.0f, "1" } };
    }
    return ticks;
}
}

MeterbridgeComponent::Layout MeterbridgeComponent::getLayout() const
{
    auto bounds = getLocalBounds();
    const auto withNumbers = m_showScale && getWidth() >= minSizeForLabels && getHeight() >= minSizeForLabels;
    const auto withLabels = withNumbers && m_scaleLabels != ScaleLabels::None;

    Layout layout;
    layout.withLabels = withLabels;
    layout.withNumbers = withNumbers;
    if (m_direction == Direction::Horizontal)
    {
        // vertical bars side by side: scale labels on the left or right, channel numbers below the bars
        const auto gutter = withLabels ? scaleGutterWidth : 0;
        layout.scaleArea = m_scaleLabels == ScaleLabels::Right ? bounds.removeFromRight(gutter) : bounds.removeFromLeft(gutter);
        layout.numberArea = bounds.removeFromBottom(withNumbers ? labelStripHeight : 0);
    }
    else
    {
        // horizontal bars stacked: channel numbers on the left, scale labels below the bars
        layout.numberArea = bounds.removeFromLeft(withNumbers ? scaleGutterWidth : 0);
        layout.scaleArea = bounds.removeFromBottom(withLabels ? labelStripHeight : 0);
    }
    // keep the bars clear of the baseline
    if (m_showScale)
    {
        if (m_direction == Direction::Horizontal)
            bounds.removeFromBottom(1);
        else
            bounds.removeFromLeft(1);
    }
    layout.barsArea = bounds;
    return layout;
}

void MeterbridgeComponent::drawScale(juce::Graphics& g, const juce::Colour& lineColour, const juce::Colour& textColour)
{
    const auto layout = getLayout();
    const auto bars = layout.barsArea.toFloat();
    const auto ticks = getScaleTicks(getUsesValuesInDB());
    const auto labelHeight = JUCEAppBasics::Theme::Type::visuCaption + 3.0f;
    g.setFont(JUCEAppBasics::Theme::Type::visuCaption);

    // labels that would collide on a short or narrow meter are left out; the end labels have priority, then the ones far from the ends
    std::vector<bool> showLabel(ticks.size(), false);
    {
        const auto alongLength = m_direction == Direction::Horizontal ? bars.getHeight() : bars.getWidth();
        const auto minSeparation = m_direction == Direction::Horizontal ? labelHeight : 24.0f;
        std::vector<size_t> order(ticks.size());
        std::iota(order.begin(), order.end(), size_t(0));
        auto distanceToEnds = [&](size_t i) { return (i == 0 || i == ticks.size() - 1) ? 2.0f : juce::jmin(ticks[i].first, 1.0f - ticks[i].first); };
        std::stable_sort(order.begin(), order.end(), [&](size_t a, size_t b) { return distanceToEnds(a) > distanceToEnds(b); });
        std::vector<float> shownPositions;
        for (auto i : order)
        {
            const auto position = ticks[i].first * alongLength;
            if (std::all_of(shownPositions.begin(), shownPositions.end(), [&](float other) { return std::abs(other - position) >= minSeparation; }))
            {
                showLabel[i] = true;
                shownPositions.push_back(position);
            }
        }
    }

    for (size_t tickIndex = 0; tickIndex < ticks.size(); ++tickIndex)
    {
        const auto& tick = ticks[tickIndex];
        if (m_direction == Direction::Horizontal)
        {
            const auto y = bars.getBottom() - tick.first * bars.getHeight();
            g.setColour(lineColour.withMultipliedAlpha(JUCEAppBasics::Theme::Alpha::separator));
            g.drawHorizontalLine(juce::roundToInt(y), bars.getX(), bars.getRight());
            if (layout.withLabels && showLabel[tickIndex])
            {
                const auto labelY = juce::jlimit(0.0f, static_cast<float>(getHeight()) - labelHeight, y - 0.5f * labelHeight);
                g.setColour(textColour);
                if (m_scaleLabels == ScaleLabels::Right)
                    g.drawText(tick.second, juce::Rectangle<float>(bars.getRight() + 3.0f, labelY, static_cast<float>(scaleGutterWidth - 3), labelHeight), juce::Justification::centredLeft);
                else
                    g.drawText(tick.second, juce::Rectangle<float>(0.0f, labelY, static_cast<float>(scaleGutterWidth - 3), labelHeight), juce::Justification::centredRight);
            }
        }
        else
        {
            const auto x = bars.getX() + tick.first * bars.getWidth();
            g.setColour(lineColour.withMultipliedAlpha(JUCEAppBasics::Theme::Alpha::separator));
            g.drawVerticalLine(juce::roundToInt(x), bars.getY(), bars.getBottom());
            if (layout.withLabels && showLabel[tickIndex])
            {
                const auto labelW = 24.0f;
                const auto labelX = juce::jlimit(bars.getX(), bars.getRight() - labelW, x - 0.5f * labelW);
                g.setColour(textColour);
                g.drawText(tick.second, juce::Rectangle<float>(labelX, bars.getBottom() + 1.0f, labelW, labelHeight), juce::Justification::centred);
            }
        }
    }

    // a simple baseline, softer than the labels so it does not compete with the bars
    g.setColour(textColour.withMultipliedAlpha(JUCEAppBasics::Theme::Alpha::mutedText));
    if (m_direction == Direction::Horizontal)
        g.drawHorizontalLine(juce::roundToInt(bars.getBottom()), bars.getX(), bars.getRight());
    else
        g.drawVerticalLine(juce::roundToInt(bars.getX()) - 1, bars.getY(), bars.getBottom());
}


void MeterbridgeComponent::resized()
{
    AbstractAudioVisualizer::resized();
}

void MeterbridgeComponent::paint(Graphics& g)
{
	// (Our component is opaque, so we must completely fill the background with a solid colour)
	if (m_roundedCorners)
	{
		g.fillAll(getLookAndFeel().findColour(juce::Slider::backgroundColourId));
		g.setColour(getLookAndFeel().findColour(juce::ResizableWindow::backgroundColourId));
		g.fillRoundedRectangle(getLocalBounds().toFloat(), static_cast<float>(JUCEAppBasics::Theme::Size::plateRadius));
	}
	else
		g.fillAll(getLookAndFeel().findColour(juce::ResizableWindow::backgroundColourId));

    const auto channelCount = static_cast<unsigned long>(m_channelCount);
    if (0 == channelCount)
        return;

    const auto layout = getLayout();
    const auto bars = layout.barsArea.toFloat();
    if (bars.isEmpty())
        return;

    // the scale is cheap to draw (a few lines and labels): drawing it directly measured faster than blitting a cached image of
    // the whole component, especially with the software renderer
    if (m_showScale)
        drawScale(g, getLookAndFeel().findColour(JUCEAppBasics::CustomLookAndFeel::SurfaceLineColourId), getLookAndFeel().findColour(juce::TextButton::textColourOffId));

    const auto& laf = getLookAndFeel();
    const auto peakColour = laf.findColour(JUCEAppBasics::CustomLookAndFeel::ColourIds::MeteringPeakColourId);
    const auto rmsColour = laf.findColour(JUCEAppBasics::CustomLookAndFeel::ColourIds::MeteringRmsColourId);
    const auto holdColour = laf.findColour(JUCEAppBasics::CustomLookAndFeel::ColourIds::MeteringHoldColourId);
    const auto textColour = laf.findColour(juce::TextButton::textColourOnId);

    const auto holdLineWidth = 2.0f;
    const auto horizontal = m_direction == Direction::Horizontal;
    const auto alongLength = horizontal ? bars.getHeight() : bars.getWidth();       // length of a full bar
    const auto acrossLength = horizontal ? bars.getWidth() : bars.getHeight();      // extent over which the bars are arranged
    const auto spacing = acrossLength / static_cast<float>((2 * channelCount) + 1);
    const auto thickness = (acrossLength - static_cast<float>(channelCount) * spacing) / static_cast<float>(channelCount);
    auto offset = 0.5f * spacing;

    g.setFont(JUCEAppBasics::Theme::Type::body);
    for (unsigned long i = 1; i <= channelCount; ++i)
    {
        auto level = m_levelData.GetLevel(i);
        float peakLength{ 0 }, rmsLength{ 0 }, holdLength{ 0 };
        if (getUsesValuesInDB())
        {
            peakLength = alongLength * level.GetFactorPEAKdB();
            rmsLength = alongLength * level.GetFactorRMSdB();
            holdLength = alongLength * level.GetFactorHOLDdB();
        }
        else
        {
            peakLength = alongLength * level.peak;
            rmsLength = alongLength * level.rms;
            holdLength = alongLength * level.hold;
        }

        // bars: peak, rms in front, hold line
        if (horizontal)
        {
            const auto left = bars.getX() + offset;
            g.setColour(peakColour);
            g.fillRect(juce::Rectangle<float>(left, bars.getBottom() - peakLength, thickness, peakLength));
            g.setColour(rmsColour);
            g.fillRect(juce::Rectangle<float>(left, bars.getBottom() - rmsLength, thickness, rmsLength));
            if (holdLength >= 1.0f)
            {
                g.setColour(holdColour);
                g.fillRect(juce::Rectangle<float>(left, juce::jlimit(bars.getY(), bars.getBottom() - holdLineWidth, bars.getBottom() - holdLength - 0.5f * holdLineWidth), thickness, holdLineWidth));
            }
        }
        else
        {
            const auto top = bars.getY() + offset;
            g.setColour(peakColour);
            g.fillRect(juce::Rectangle<float>(bars.getX(), top, peakLength, thickness));
            g.setColour(rmsColour);
            g.fillRect(juce::Rectangle<float>(bars.getX(), top, rmsLength, thickness));
            if (holdLength >= 1.0f)
            {
                g.setColour(holdColour);
                g.fillRect(juce::Rectangle<float>(juce::jlimit(bars.getX(), bars.getRight() - holdLineWidth, bars.getX() + holdLength - 0.5f * holdLineWidth), top, holdLineWidth, thickness));
            }
        }

        // channel number: below the bar (beside it for horizontal bars), muted while there is no signal. Without room for
        // labels it is drawn over the end of the bar area as before.
        const auto hasSignal = level.peak > 0.0f || level.rms > 0.0f;
        g.setColour(hasSignal ? textColour : textColour.withMultipliedAlpha(JUCEAppBasics::Theme::Alpha::mutedText));
        if (horizontal)
        {
            const auto numberArea = layout.withNumbers ? layout.numberArea.toFloat() : juce::Rectangle<float>(bars.getX(), bars.getBottom() - spacing - 2.0f, bars.getWidth(), spacing);
            g.drawText(juce::String(i), juce::Rectangle<float>(bars.getX() + offset - 0.5f * spacing, numberArea.getY(), thickness + spacing, numberArea.getHeight()), juce::Justification::centred);
        }
        else
        {
            const auto numberWidth = layout.withNumbers ? layout.numberArea.toFloat().getWidth() : 0.5f * bars.getWidth();
            const auto numberLeft = layout.withNumbers ? layout.numberArea.toFloat().getX() : bars.getX();
            g.drawText(juce::String(i), juce::Rectangle<float>(numberLeft, bars.getY() + offset, numberWidth, thickness), juce::Justification::centred);
        }

        offset += thickness + spacing;
    }
}

void MeterbridgeComponent::processingDataChanged(AbstractProcessorData* data)
{
    if (!data)
        return;

    switch (data->GetDataType())
    {
    case AbstractProcessorData::Level:
        m_levelData = *(static_cast<ProcessorLevelData*>(data));
        notifyChanges();
        break;
    case AbstractProcessorData::AudioSignal:
    case AbstractProcessorData::Spectrum:
    case AbstractProcessorData::Invalid:
    default:
        break;
    }
}

void MeterbridgeComponent::setDirection(Direction direction)
{
    m_direction = direction;
    repaint();
}

void MeterbridgeComponent::setShowScale(bool showScale)
{
    if (m_showScale == showScale)
        return;
    m_showScale = showScale;
    repaint();
}

void MeterbridgeComponent::setScaleLabels(ScaleLabels scaleLabels)
{
    if (m_scaleLabels == scaleLabels)
        return;
    m_scaleLabels = scaleLabels;
    resized();
    repaint();
}

void MeterbridgeComponent::setRoundedCorners(bool roundedCorners)
{
    m_roundedCorners = roundedCorners;
    repaint();
}

void MeterbridgeComponent::setChannelCount(int channelCount)
{
    m_channelCount = channelCount;
}

int MeterbridgeComponent::getChannelCount()
{
    return m_channelCount;
}


}
