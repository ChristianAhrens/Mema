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

#pragma once

#include <JuceHeader.h>

#include "AbstractAudioVisualizer.h"


namespace Mema
{

/** @class MeterbridgeComponent @brief Level-meter bar component supporting horizontal and vertical orientations. */
class MeterbridgeComponent : public AbstractAudioVisualizer
{
public:
    /** @brief Orientation of the meter bars. */
    enum Direction
    {
        Horizontal, ///< Bars grow left-to-right.
        Vertical    ///< Bars grow bottom-to-top.
    };

public:
    MeterbridgeComponent();
    MeterbridgeComponent(Direction direction);
    ~MeterbridgeComponent();

    //==============================================================================
    void paint (Graphics&) override;
    void resized() override;

    //==============================================================================
    void processingDataChanged(AbstractProcessorData* data) override;

    //==============================================================================
    void setDirection(Direction direction);
    /** Shows the level scale (grid, tick labels, baseline and a strip for the channel numbers). On by default; compact uses leave it off. */
    void setShowScale(bool showScale);
    /** Draws the box as a surface with rounded corners that show the parent's gap colour. */
    void setRoundedCorners(bool roundedCorners);
    /** Where the tick labels of the scale are placed. The grid lines are drawn regardless, so that two meters that share
     *  one strip of labels between them (left meter: Right, right meter: None) both show the scale. */
    enum class ScaleLabels { Left, Right, None };
    void setScaleLabels(ScaleLabels scaleLabels);
    void setChannelCount(int channelCount);
    int getChannelCount();

private:
    /** The areas of the component: the bars, the scale labels and the channel numbers. */
    struct Layout
    {
        juce::Rectangle<int> barsArea, scaleArea, numberArea;
        bool withLabels = false;    ///< tick labels are shown
        bool withNumbers = false;   ///< a strip (column) for the channel numbers is reserved
    };
    Layout getLayout() const;

    void drawScale(juce::Graphics& g, const juce::Colour& lineColour, const juce::Colour& textColour);

    ProcessorLevelData  m_levelData;
    Direction m_direction{ Vertical };
    int m_channelCount{ 0 };
    bool m_showScale{ true };
    bool m_roundedCorners{ false };
    ScaleLabels m_scaleLabels{ ScaleLabels::Left };
    
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MeterbridgeComponent)
};

}