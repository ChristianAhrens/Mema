/* Copyright (c) 2024, Christian Ahrens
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

#include "../MemaProcessor/MemaCommanders.h"
#include "../MemaProcessor/ProcessorDataAnalyzer.h"

#include <CustomLookAndFeel.h>


namespace Mema
{

/** @class CrosspointComponent @brief Individual node in the crosspoint matrix — draggable to set gain, clickable to toggle enable. */
class CrosspointComponent : public juce::Component
{
public:
    using CrosspointIdent = std::pair<int, int>;

    static constexpr auto pi = juce::MathConstants<float>::pi;
    static constexpr auto arcStartRad = 0.0f;

public:
    CrosspointComponent(const CrosspointIdent& ident) : juce::Component::Component() { m_ident = ident; }
    ~CrosspointComponent() {}

    const CrosspointIdent& getIdent() { return m_ident; }

    //==============================================================================
    void paint(Graphics& g) override
    {
        // all states lie on one scale: ring (off), partly filled (gain) and filled (unity), the inner fill in the accent, the ring neutral
        auto& laf = getLookAndFeel();
        const auto accent = laf.findColour(JUCEAppBasics::CustomLookAndFeel::ColourIds::MeteringRmsColourId);
        const auto textColour = laf.findColour(juce::TextButton::ColourIds::textColourOnId);
        const auto lineColour = laf.findColour(JUCEAppBasics::CustomLookAndFeel::SurfaceLineColourId);

        if (!isEnabled())
            g.beginTransparencyLayer(JUCEAppBasics::Theme::Alpha::disabled);

        auto bounds = getLocalBounds().reduced(2).toFloat();
        if (m_checked)
        {
            auto circleBounds = bounds.reduced(2);
            auto centre = circleBounds.getCentre();
            const auto factor = m_isDragging ? m_tempFactorWhileDragging : m_factor;
            g.setColour(accent);
            if (factor >= 1.0f)
            {
                g.fillEllipse(circleBounds);
            }
            else
            {
                juce::Path p;
                p.addCentredArc(centre.getX(),
                    centre.getY(),
                    0.25f * circleBounds.getWidth(),
                    0.25f * circleBounds.getHeight(),
                    0.0f,
                    arcStartRad,
                    arcStartRad + 2.0f * pi * factor,
                    true);
                g.strokePath(p, { 0.5f * circleBounds.getWidth(), juce::PathStrokeType::mitered });
            }

            // the outline stays neutral, only the inner part carries the accent
            g.setColour(textColour);
            g.drawEllipse(bounds, 1.0f);
        }
        else if (m_isHovered && isEnabled())
        {
            g.setColour(textColour);
            g.drawEllipse(bounds, 1.5f);
        }
        else
        {
            g.setColour(lineColour);
            g.drawEllipse(bounds, 1.0f);
        }

        if (!isEnabled())
            g.endTransparencyLayer();

#if !funktioniertnochtnicht
        if (m_isDragging)
        {
            g.setColour(getLookAndFeel().findColour(juce::TextButton::ColourIds::textColourOnId));
            g.setFont(g.getCurrentFont().withStyle(juce::Font::FontStyleFlags::bold).withHeight(0.4f * getHeight()));
            g.drawFittedText(juce::String(juce::Decibels::gainToDecibels(m_factor, static_cast<float>(ProcessorDataAnalyzer::getGlobalMindB())), 1) + " dB", getLocalBounds(), juce::Justification::centred, 1);
        }
#endif
    }

    //==============================================================================
    void setChecked(bool checked)
    {
        m_checked = checked;
        repaint();
    }
    void toggleChecked()
    {
        setChecked(!m_checked);

        if (m_checked && m_factor == 0.0f)
            setFactor(1.0f);

        if (onCheckedChanged)
            onCheckedChanged(m_checked, this);
        if (onFactorChanged)
            onFactorChanged(m_factor, this);
    }

    //==============================================================================
    void setFactor(float factor)
    {
        m_factor = factor;
        repaint();
    }
    float getFactor()
    {
        return m_factor;
    }

    //==============================================================================
    void mouseEnter(const MouseEvent&) override
    {
        m_isHovered = true;
        repaint();
    }
    void mouseExit(const MouseEvent&) override
    {
        m_isHovered = false;
        repaint();
    }
    void mouseUp(const MouseEvent& e) override
    {
        if (!m_isDragging && getLocalBounds().contains(e.getPosition()))
            toggleChecked();

        if (m_isDragging)
        {
            m_factor = m_tempFactorWhileDragging;
            if (onFactorChanged)
                onFactorChanged(m_factor, this);
            m_isDragging = false;

#if funktioniertnochnicht
            if (auto claf = dynamic_cast<JUCEAppBasics::CustomLookAndFeel*>(&getLookAndFeel()))
                claf->setMouseCursor(juce::MouseCursor(juce::MouseCursor::StandardCursorType::NoCursor));
#endif
        }
    }
    void mouseDrag(const MouseEvent& e) override
    {
        auto offset = e.getOffsetFromDragStart();
        if (std::abs(offset.getY()) > 1)
        {
            m_isDragging = true;

            m_tempFactorWhileDragging = jlimit(0.0f, 1.0f, m_factor - (offset.getY() / 800.0f));

#if funktioniertnochnicht
            if (auto claf = dynamic_cast<JUCEAppBasics::CustomLookAndFeel*>(&getLookAndFeel()))
            {
                juce::Image cursorImage(juce::Image::PixelFormat::ARGB, 35, 15, true);
                juce::Graphics g(cursorImage);
                g.setColour(getLookAndFeel().findColour(juce::TextButton::ColourIds::textColourOnId));
                g.drawSingleLineText(juce::String(juce::Decibels::gainToDecibels(m_factor, static_cast<float>(ProcessorDataAnalyzer::getGlobalMindB()))) + " dB", 0, 0);
                claf->setMouseCursor(juce::MouseCursor(cursorImage, 0, 0));
            }
#endif

            DBG(juce::String(__FUNCTION__) << " " << int(m_ident.first) << "/" << int(m_ident.second) << " new factor: " << m_tempFactorWhileDragging);

            repaint();

            if (onFactorChanged)
                onFactorChanged(m_tempFactorWhileDragging, this);
        }
    }

    std::function<void(bool, CrosspointComponent*)> onCheckedChanged;
    std::function<void(float, CrosspointComponent*)> onFactorChanged;

private:
    bool m_checked = false;
    float m_factor = 1.0f;
    float m_tempFactorWhileDragging = 1.0f;
    CrosspointIdent m_ident = { -1, -1 };
    bool m_isDragging = false;
    bool m_isHovered = false;
};

/** @class CrosspointsControlComponent @brief Matrix grid component showing and controlling all input×output crosspoints. */
class CrosspointsControlComponent : public juce::Component,
    public MemaCrosspointCommander
{
public:
    CrosspointsControlComponent();
    ~CrosspointsControlComponent();

    //==============================================================================
    void paint (Graphics&) override;
    void resized() override;

    //==============================================================================
    void setCrosspointEnabledValue(std::uint16_t input, std::uint16_t output, bool enabledState, int userId = -1) override;
    void setCrosspointFactorValue(std::uint16_t input, std::uint16_t output, float factor, int userId = -1) override;

    //==============================================================================
    std::function<void()> onBoundsRequirementChange;
    juce::Rectangle<int> getRequiredSize();

    //==============================================================================
    void setIOCount(std::uint16_t inputCount, std::uint16_t outputCount) override;

private:
    //==============================================================================
    std::map<std::uint16_t, std::map<std::uint16_t, bool>> m_crosspointEnabledValues;
    std::map<std::uint16_t, std::map<std::uint16_t, float>> m_crosspointFactorValues;
    std::map<std::uint16_t, std::map<std::uint16_t, std::unique_ptr<CrosspointComponent>>> m_crosspointComponent;

    //==============================================================================
    juce::Grid  m_matrixGrid;

    std::pair<int, int> m_ioCount{ std::make_pair(-1, -1) };

    static constexpr int s_nodeSize = 24;
    static constexpr double s_nodeGap = 1;
    
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (CrosspointsControlComponent)
};

}
