/* Copyright (c) 2026, Christian Ahrens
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
#include <JuceHeader.h>
#include <MemaProcessorEditor/MeterbridgeComponent.h>
#include <CustomLookAndFeel.h>

using namespace Mema;

//==============================================================================
// The level scale (dB labels and grid lines) and the channel numbers are drawn inside the component and in their own
// areas, not over the bars: for the vertical bars the labels are in a column on the left and the numbers in a strip
// below, for the horizontal bars the numbers are in a column on the left and the labels in a strip below.
class MeterbridgeScaleTest : public juce::UnitTest
{
public:
    MeterbridgeScaleTest() : juce::UnitTest ("MeterbridgeComponent: scale and channel numbers are drawn in their own areas", "Mema") {}

    // number of pixels in the area that differ from the background
    static int countNonBackgroundPixels (MeterbridgeComponent& c, juce::Rectangle<int> area, juce::Colour background)
    {
        auto image = c.createComponentSnapshot (c.getLocalBounds(), false, 1.0f);
        auto count = 0;
        for (auto y = area.getY(); y < area.getBottom(); ++y)
            for (auto x = area.getX(); x < area.getRight(); ++x)
                if (image.getPixelAt (x, y) != background)
                    ++count;
        return count;
    }

    void runTest() override
    {
        JUCEAppBasics::CustomLookAndFeel laf (JUCEAppBasics::CustomLookAndFeel::PS_Dark);
        auto background = laf.findColour (juce::ResizableWindow::backgroundColourId);

        beginTest ("Vertical bars: scale labels in the left column, channel numbers in the strip below (there is no signal)");
        {
            MeterbridgeComponent c (MeterbridgeComponent::Direction::Horizontal);
            c.setLookAndFeel (&laf);
            c.setChannelCount (8);
            c.setBounds (0, 0, 240, 300);
            expect (countNonBackgroundPixels (c, { 0, 0, 24, 286 }, background) > 50, "scale labels not found in the left column");
            expect (countNonBackgroundPixels (c, { 24, 286, 216, 14 }, background) > 50, "channel numbers not found below the bars");
            c.setLookAndFeel (nullptr);
        }

        beginTest ("Horizontal bars: channel numbers in the left column, scale labels in the strip below");
        {
            MeterbridgeComponent c (MeterbridgeComponent::Direction::Vertical);
            c.setLookAndFeel (&laf);
            c.setChannelCount (8);
            c.setBounds (0, 0, 300, 240);
            expect (countNonBackgroundPixels (c, { 0, 0, 24, 226 }, background) > 50, "channel numbers not found in the left column");
            expect (countNonBackgroundPixels (c, { 24, 226, 276, 14 }, background) > 50, "scale labels not found below the bars");
            c.setLookAndFeel (nullptr);
        }

        beginTest ("A small meter bridge draws the grid but no labels");
        {
            MeterbridgeComponent c (MeterbridgeComponent::Direction::Horizontal);
            c.setLookAndFeel (&laf);
            c.setChannelCount (1);
            c.setBounds (0, 0, 40, 50);
            expect (countNonBackgroundPixels (c, { 0, 0, 40, 50 }, background) > 0, "no scale grid drawn");
            c.setLookAndFeel (nullptr);
        }
    }
};

static MeterbridgeScaleTest meterbridgeScaleTest;
