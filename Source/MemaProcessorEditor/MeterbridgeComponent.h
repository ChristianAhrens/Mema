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
    void lookAndFeelChanged() override;

    //==============================================================================
    void processingDataChanged(AbstractProcessorData* data) override;

    //==============================================================================
    void setDirection(Direction direction);
    /** Shows the level scale (grid, tick labels, baseline and a strip for the channel numbers). On by default; compact uses leave it off. */
    void setShowScale(bool showScale);
    void setChannelCount(int channelCount);
    int getChannelCount();

private:
    /** The areas of the component: the bars, the scale labels and the channel numbers. */
    struct Layout
    {
        juce::Rectangle<int> barsArea, scaleArea, numberArea;
        bool withLabels = false;
    };
    Layout getLayout() const;

    /** What the cached scale image depends on. */
    struct ScaleCacheKey
    {
        int width{ 0 }, height{ 0 };
        Direction direction{ Vertical };
        bool usesValuesInDB{ true };
        float pixelScale{ 1.0f };
        juce::uint32 lineColour{ 0 }, textColour{ 0 };
        bool operator==(const ScaleCacheKey& other) const
        {
            return width == other.width && height == other.height && direction == other.direction && usesValuesInDB == other.usesValuesInDB
                && pixelScale == other.pixelScale && lineColour == other.lineColour && textColour == other.textColour;
        }
    };
    void updateScaleCache(float pixelScale);

    juce::Image         m_scaleCache;
    ScaleCacheKey       m_scaleCacheKey;
    ProcessorLevelData  m_levelData;
    Direction m_direction{ Vertical };
    int m_channelCount{ 0 };
    bool m_showScale{ true };
    
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MeterbridgeComponent)
};

}