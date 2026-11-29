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

#include "MemaUIComponent.h"
#include <CustomLookAndFeel.h>

#include <AboutComponent.h>
#include <CustomAboutItem.h>

#include <AppConfigurationBase.h>

//==============================================================================
class LoadBar : public juce::Component
{
public:
    LoadBar(juce::String label, bool showPercent = true, bool showMax = true) : juce::Component::Component() { m_label = label; m_showPercent = showPercent; m_showMax = showMax; }
    ~LoadBar() {}

    //==============================================================================
    void paint(Graphics& g) override
    {
        auto margin = 1.0f;

        auto bounds = getLocalBounds().toFloat();
        const auto radius = float(JUCEAppBasics::Theme::Size::controlRadius);

        // recessed track, the bars are clipped to its rounded shape
        g.setColour(getLookAndFeel().findColour(JUCEAppBasics::CustomLookAndFeel::SurfaceTrackColourId));
        g.fillRoundedRectangle(bounds, radius);

        juce::Path clipPath;
        clipPath.addRoundedRectangle(bounds, radius);
        g.saveState();
        g.reduceClipRegion(clipPath);

        auto barBounds = bounds.reduced(0.0f);

        auto loadBarHeight = barBounds.getHeight();
        if (!m_loadsPercent.empty())
            loadBarHeight = (barBounds.getHeight() / m_loadsPercent.size());
        
        auto avgLoad = 0;
        auto maxLoad = 0;
        int i = 0;
        for (auto & loadPercentKV : m_loadsPercent)
        {
            auto loadPercent = loadPercentKV.second;
            auto alert = m_alerts[loadPercentKV.first];
            
            auto normalPercent = loadPercent;
            auto warningPercent = 0;
            auto criticalPercent = 0;
            if (loadPercent > 75)
            {
                normalPercent = 75;
                warningPercent = loadPercent - normalPercent;
            }
            if (loadPercent > 95)
            {
                warningPercent = 20;
                criticalPercent = loadPercent - normalPercent - warningPercent;
            }
            if (loadPercent >= 100)
            {
                criticalPercent = 5;
            }

            auto individualBarBounds = barBounds.removeFromTop(loadBarHeight);
            if (i < m_loadsPercent.size()-1)
                individualBarBounds.removeFromBottom(margin);

            if (alert)
            {
                g.setColour(getLookAndFeel().findColour(JUCEAppBasics::CustomLookAndFeel::StateAlertColourId));
                g.fillRect(individualBarBounds);
            }
            else
            {
                g.setColour(getLookAndFeel().findColour(JUCEAppBasics::CustomLookAndFeel::MeteringRmsColourId));
                g.fillRect(individualBarBounds.removeFromLeft(individualBarBounds.getWidth() * (float(normalPercent) / 100.0f)));
                if (warningPercent > 0)
                {
                    g.setColour(getLookAndFeel().findColour(JUCEAppBasics::CustomLookAndFeel::StateWarningColourId));
                    g.fillRect(individualBarBounds.removeFromLeft(individualBarBounds.getWidth() * (float(warningPercent) / 25.0f)));
                }
                if (criticalPercent > 0)
                {
                    g.setColour(getLookAndFeel().findColour(JUCEAppBasics::CustomLookAndFeel::StateCriticalColourId));
                    g.fillRect(individualBarBounds.removeFromLeft(individualBarBounds.getWidth() * (float(criticalPercent) / 5.0f)));
                }
            }

            avgLoad += loadPercent;
            if (maxLoad < loadPercent)
                maxLoad = loadPercent;
            i++;
        }

        if (!m_loadsPercent.empty())
            avgLoad /= int(m_loadsPercent.size());

        g.restoreState();

        auto labelText = m_label;
        if (m_showPercent)
            labelText += juce::String(" ") + juce::String(m_showMax ? maxLoad : avgLoad) + juce::String("%");

        g.setColour(getLookAndFeel().findColour(juce::TextButton::ColourIds::textColourOnId));
        g.drawText(labelText, bounds, juce::Justification::centred);
    };
    void mouseUp(const MouseEvent& event) override
    {
        if (contains(event.position))
            JUCEAppBasics::ServiceTopologyManager::showServiceTopologyMenu(m_sessionTopology);
    };

    //==============================================================================
    void setSessionTopology(const JUCEAppBasics::SessionServiceTopology& sessionTopology)
    {
        m_sessionTopology = sessionTopology;
    }

    //==============================================================================
    void setLoadPercent(int loadPercent, int id = 0)
    {
        m_loadsPercent[id] = loadPercent;
        repaint();
    };
    void setAlert(bool alert, int id = 0)
    {
        m_alerts[id] = alert;
        repaint();
    };
    /** Drops all loads/alerts whose id is not in the given list, e.g. of connections that are gone. */
    void retainLoads(const std::vector<int>& ids)
    {
        auto removed = false;
        for (auto iter = m_loadsPercent.begin(); iter != m_loadsPercent.end();)
        {
            if (std::find(ids.begin(), ids.end(), iter->first) == ids.end())
            {
                m_alerts.erase(iter->first);
                iter = m_loadsPercent.erase(iter);
                removed = true;
            }
            else
                ++iter;
        }
        if (removed)
            repaint();
    };

private:
    std::map<int, int> m_loadsPercent;
    std::map<int, bool> m_alerts;
    juce::String m_label;
    bool m_showPercent = false;
    bool m_showMax = false;
    JUCEAppBasics::SessionServiceTopology m_sessionTopology;
};

//==============================================================================
class EmptySpace :public juce::Component
{
public:
    EmptySpace() : juce::Component::Component() {}
    ~EmptySpace() {}

    //==============================================================================
    void paint(Graphics& g) override
    {
        g.fillAll(getLookAndFeel().findColour(juce::ResizableWindow::backgroundColourId));
    };
};

namespace Mema
{

MemaUIComponent::MemaUIComponent()
    : juce::Component()
{
    setOpaque(true);

    m_toggleStandaloneWindowButton = std::make_unique<juce::DrawableButton>("Show as standalone window", juce::DrawableButton::ButtonStyle::ImageFitted);
    m_toggleStandaloneWindowButton->setTooltip("Show as standalone window");
    m_toggleStandaloneWindowButton->onClick = [this] { if (onToggleStandaloneWindow) onToggleStandaloneWindow(!m_isStandaloneWindow); };
#if JUCE_LINUX
    m_toggleStandaloneWindowButton->setEnabled(false);
#endif
    addAndMakeVisible(m_toggleStandaloneWindowButton.get());

    m_audioSetupButton = std::make_unique<juce::DrawableButton>("Audio Device Setup", juce::DrawableButton::ButtonStyle::ImageFitted);
    m_audioSetupButton->setTooltip("Audio Device Setup");
    m_audioSetupButton->onClick = [this] {
        if (onAudioSetupMenuClicked) onAudioSetupMenuClicked();
    };
    addAndMakeVisible(m_audioSetupButton.get());

    // default lookandfeel is follow local, therefor none selected
    m_settingsItems[MemaSettingsOption::LookAndFeel_Automatic] = std::make_pair("Automatic", 1);
    m_settingsItems[MemaSettingsOption::LookAndFeel_Dark] = std::make_pair("Dark", 0);
    m_settingsItems[MemaSettingsOption::LookAndFeel_Light] = std::make_pair("Light", 0);
    // default accent colour is green
    for (auto i = 0; i < JUCEAppBasics::Theme::numAccentColours; ++i)
        m_settingsItems[MemaSettingsOption::MeteringColour_First + i] = std::make_pair(JUCEAppBasics::Theme::getAccentMenuName(JUCEAppBasics::Theme::getAccentColourByIndex(i)).toStdString(), 0 == i ? 1 : 0);
    m_appSettingsButton = std::make_unique<juce::DrawableButton>("Application settings", juce::DrawableButton::ButtonStyle::ImageFitted);
    m_appSettingsButton->setTooltip("Application settings");
    m_appSettingsButton->onClick = [this] {
        juce::PopupMenu lookAndFeelSubMenu;
        for (int i = MemaSettingsOption::LookAndFeel_First; i <= MemaSettingsOption::LookAndFeel_Last; i++)
            lookAndFeelSubMenu.addItem(i, m_settingsItems[i].first, true, m_settingsItems[i].second == 1);

        juce::PopupMenu meteringColourSubMenu;
        for (int i = MemaSettingsOption::MeteringColour_First; i <= MemaSettingsOption::MeteringColour_Last; i++)
            meteringColourSubMenu.addItem(i, m_settingsItems[i].first, true, m_settingsItems[i].second == 1);

        juce::PopupMenu settingsMenu;
        settingsMenu.addSubMenu("LookAndFeel", lookAndFeelSubMenu);
        settingsMenu.addSubMenu("Metering colour", meteringColourSubMenu);
        settingsMenu.addSeparator();
        auto loadDrawable = juce::Drawable::createFromSVGString(BinaryData::folder_open24px_svg);
        loadDrawable->replaceColour(juce::Colours::black, getLookAndFeel().findColour(juce::TextButton::ColourIds::textColourOnId));
        settingsMenu.addItem(MemaSettingsOption::LoadConfig, "Load config...", true, false, std::move(loadDrawable));
        auto saveDrawable = juce::Drawable::createFromSVGString(BinaryData::save24px_svg);
        saveDrawable->replaceColour(juce::Colours::black, getLookAndFeel().findColour(juce::TextButton::ColourIds::textColourOnId));
        settingsMenu.addItem(MemaSettingsOption::SaveConfig, "Save config...", true, false, std::move(saveDrawable));
        settingsMenu.addSeparator();
        settingsMenu.addItem(MemaSettingsOption::PairingToken, "Pairing token...", true, false);
        settingsMenu.showMenuAsync(juce::PopupMenu::Options(), [=](int selectedId) { handleSettingsMenuResult(selectedId); });
    };
    addAndMakeVisible(m_appSettingsButton.get());

    m_aboutComponent = std::make_unique<JUCEAppBasics::AboutComponent>(BinaryData::MemaRect_png, BinaryData::MemaRect_pngSize, "https://christianahrens.github.io/Mema");
    m_aboutButton = std::make_unique<juce::DrawableButton>("About", juce::DrawableButton::ButtonStyle::ImageFitted);
    m_aboutButton->setTooltip(juce::String("About ") + juce::JUCEApplication::getInstance()->getApplicationName());
    m_aboutButton->onClick = [this] {
        juce::PopupMenu aboutMenu;
        aboutMenu.addCustomItem(1, std::make_unique<JUCEAppBasics::CustomAboutItem>(m_aboutComponent.get(), juce::Rectangle<int>(250, 250)), nullptr, juce::String("Info about ") + juce::JUCEApplication::getInstance()->getApplicationName());
        aboutMenu.showMenuAsync(juce::PopupMenu::Options());
    };
    addAndMakeVisible(m_aboutButton.get());

    m_powerButton = std::make_unique<juce::DrawableButton>("Quit application", juce::DrawableButton::ButtonStyle::ImageFitted);
    m_powerButton->setTooltip("Quit application");
    m_powerButton->onClick = [this] {
        juce::JUCEApplication::getInstance()->quit();
    };
    addAndMakeVisible(m_powerButton.get());

    // the plate is laid out behind the five icon buttons, which therefore have to stay on top of it
    addAndMakeVisible(m_toolbarPlate);
    for (auto* button : { m_toggleStandaloneWindowButton.get(), m_audioSetupButton.get(), m_appSettingsButton.get(), m_aboutButton.get(), m_powerButton.get() })
        if (button)
            button->setAlwaysOnTop(true);

    m_emptySpace = std::make_unique<EmptySpace>();
    addAndMakeVisible(m_emptySpace.get());

    m_sysLoadBar = std::make_unique<LoadBar>("PLoad");
    addAndMakeVisible(m_sysLoadBar.get());

    m_netHealthBar = std::make_unique<LoadBar>("NLoad");
    addAndMakeVisible(m_netHealthBar.get());

    juce::Desktop::getInstance().addDarkModeSettingListener(this);
    darkModeSettingChanged(); // initially trigger correct colourscheme

}

MemaUIComponent::~MemaUIComponent()
{
    juce::Desktop::getInstance().removeDarkModeSettingListener(this);

    if (onDeleted)
        onDeleted();
}


void MemaUIComponent::setStandaloneWindow(bool standalone)
{
    m_isStandaloneWindow = standalone;

    if (standalone)
    {
        int styleFlags = juce::ComponentPeer::windowHasDropShadow
            | juce::ComponentPeer::windowAppearsOnTaskbar
            | juce::ComponentPeer::windowHasTitleBar;
#if JUCE_LINUX
        // On Linux the standalone window is the primary way to use Mema (a tray icon is not reliably usable, depending on
        // distribution and window manager), so it needs a close button, which quits the application (see userTriedToCloseWindow).
        styleFlags |= juce::ComponentPeer::windowHasCloseButton;
#endif

        setVisible(true);
        addToDesktop(styleFlags);

        lookAndFeelChanged(); // trigger lookandfeel change to update icon (dock vs undock)
    }
    else
    {
        removeFromDesktop();
        setVisible(false);
    }
}

void MemaUIComponent::userTriedToCloseWindow()
{
#if JUCE_LINUX
    // close button of the standalone window (or close request of the window manager): quit the application like the power button does
    juce::JUCEApplication::getInstance()->systemRequestedQuit();
#endif
}

bool MemaUIComponent::isStandaloneWindow()
{
    return m_isStandaloneWindow;
}

void MemaUIComponent::setEditorComponent(juce::Component* editorComponent)
{
    if (m_editorComponent)
        removeChildComponent(m_editorComponent);

    m_editorComponent = editorComponent;

    addAndMakeVisible(editorComponent);
}

void MemaUIComponent::handleEditorSizeChangeRequest(const juce::Rectangle<int>& requestedSize)
{
    auto width = requestedSize.getWidth();
    // toolbar row plus its 1 px gap to the editor (see resized()); without the gap the editor is 1 px short and its matrix scrolls needlessly
    auto height = requestedSize.getHeight() + sc_toolbarHeight + 1;

    const auto minWidth = 2 * sc_loadNetWidth + 5 * sc_buttonSize + 4 * JUCEAppBasics::Theme::Space::xs + 6 * JUCEAppBasics::Theme::Space::s;
    if (width < minWidth)
        width = minWidth;

    // Limit the size to the usable area of the screen (minus room for the callout border and arrow or the window frame).
    // What does not fit is scrolled within the editor.
    if (auto const display = juce::Desktop::getInstance().getDisplays().getPrimaryDisplay())
    {
        width = std::min(width, display->userArea.getWidth() - sc_screenMarginWidth);
        height = std::min(height, display->userArea.getHeight() - sc_screenMarginHeight);
    }

    setSize(width, height);
}

void MemaUIComponent::updateCpuUsageBar(int loadPercent)
{
    if (m_sysLoadBar)
        m_sysLoadBar->setLoadPercent(loadPercent);
}

void MemaUIComponent::updateNetworkUsage(const std::map<int, std::pair<double, bool>>& netLoads)
{
    if (m_netHealthBar)
    {
        std::vector<int> ids;
        for (auto const& netLoad : netLoads)
        {
            ids.push_back(netLoad.first);
            m_netHealthBar->setLoadPercent(int(netLoad.second.first * 100.0), netLoad.first);
            m_netHealthBar->setAlert(netLoad.second.second, netLoad.first);
        }
        m_netHealthBar->retainLoads(ids); // bars of clients that disconnected since the last update disappear
    }
}

void MemaUIComponent::updateSessionServiceTopology(const JUCEAppBasics::SessionServiceTopology& sessionServiceTopology)
{
    if (m_netHealthBar)
        m_netHealthBar->setSessionTopology(sessionServiceTopology);
}

void MemaUIComponent::paint(Graphics &g)
{
    g.fillAll(getLookAndFeel().findColour(JUCEAppBasics::CustomLookAndFeel::SurfaceGapColourId));

    // the toolbar row is a surface of its own: load bars and the plate with the buttons sit on it
    g.setColour(getLookAndFeel().findColour(juce::ResizableWindow::backgroundColourId));
    g.fillRect(getLocalBounds().removeFromTop(sc_toolbarHeight));
}

void MemaUIComponent::resized()
{
    auto safeBounds = getLocalBounds();

    using JUCEAppBasics::Theme::Space::s;
    using JUCEAppBasics::Theme::Space::xs;
    auto toolbarArea = safeBounds.removeFromTop(sc_toolbarHeight);
    auto contentAreaBounds = safeBounds;
    contentAreaBounds.removeFromTop(1);

    // the buttons sit on a plate that reaches s beyond them, so they keep s to the plate edge on top of the s to the window edge
    auto setupElementArea = toolbarArea.reduced(s);
    auto buttonArea = setupElementArea.withTrimmedRight(s);

    // buttons from right
    juce::Component* const buttons[] = { m_powerButton.get(), m_aboutButton.get(), m_appSettingsButton.get(), m_audioSetupButton.get(), m_toggleStandaloneWindowButton.get() };
    for (auto* button : buttons)
    {
        if (button)
            button->setBounds(buttonArea.removeFromRight(sc_buttonSize));
        buttonArea.removeFromRight(xs);
    }
    m_toolbarPlate.fitTo({ m_toggleStandaloneWindowButton.get(), m_audioSetupButton.get(), m_appSettingsButton.get(), m_aboutButton.get(), m_powerButton.get() });
    setupElementArea.setRight(m_toolbarPlate.getX() - s);

    // load bars from left
    if (m_sysLoadBar)
        m_sysLoadBar->setBounds(setupElementArea.removeFromLeft(sc_loadNetWidth));
    setupElementArea.removeFromLeft(s);
    if (m_netHealthBar)
        m_netHealthBar->setBounds(setupElementArea.removeFromLeft(sc_loadNetWidth));
    setupElementArea.removeFromLeft(s);

    // correct-background spacing inbetween
    if (m_emptySpace)
        m_emptySpace->setBounds(setupElementArea);

    if (m_editorComponent)
        m_editorComponent->setBounds(contentAreaBounds);
}

void MemaUIComponent::darkModeSettingChanged()
{
    if (!m_followLocalStyle)
        return;

    if (juce::Desktop::getInstance().isDarkModeActive())
    {
        // go dark
        applyPaletteStyle(JUCEAppBasics::CustomLookAndFeel::PS_Dark);
    }
    else
    {
        // go light
        applyPaletteStyle(JUCEAppBasics::CustomLookAndFeel::PS_Light);
    }

    lookAndFeelChanged();
}

void MemaUIComponent::applyPaletteStyle(const JUCEAppBasics::CustomLookAndFeel::PaletteStyle& paletteStyle)
{
    if (onPaletteStyleChange)
        onPaletteStyleChange(paletteStyle);
}

void MemaUIComponent::lookAndFeelChanged()
{
    auto powerDrawable = juce::Drawable::createFromSVGString(BinaryData::power_settings_24dp_svg);
    powerDrawable->replaceColour(juce::Colours::black, getLookAndFeel().findColour(juce::TextButton::ColourIds::textColourOnId));
    m_powerButton->setImages(powerDrawable.get());

    auto appSettingsButtonDrawable = juce::Drawable::createFromSVGString(BinaryData::settings_24dp_svg);
    appSettingsButtonDrawable->replaceColour(juce::Colours::black, getLookAndFeel().findColour(juce::TextButton::ColourIds::textColourOnId));
    m_appSettingsButton->setImages(appSettingsButtonDrawable.get());

    auto audioSetupButtonDrawable = juce::Drawable::createFromSVGString(BinaryData::tune_24dp_svg);
    audioSetupButtonDrawable->replaceColour(juce::Colours::black, getLookAndFeel().findColour(juce::TextButton::ColourIds::textColourOnId));
    m_audioSetupButton->setImages(audioSetupButtonDrawable.get());

    auto aboutButtonDrawable = juce::Drawable::createFromSVGString(BinaryData::question_mark_24dp_svg);
    aboutButtonDrawable->replaceColour(juce::Colours::black, getLookAndFeel().findColour(juce::TextButton::ColourIds::textColourOnId));
    m_aboutButton->setImages(aboutButtonDrawable.get());

    auto standaloneWindowDrawable = juce::Drawable::createFromSVGString((isStandaloneWindow() ? BinaryData::open_in_new_down_24dp_svg : BinaryData::open_in_new24px_svg));
    standaloneWindowDrawable->replaceColour(juce::Colours::black, getLookAndFeel().findColour(juce::TextButton::ColourIds::textColourOnId));
    m_toggleStandaloneWindowButton->setImages(standaloneWindowDrawable.get());
    
    if (onLookAndFeelChanged)
        onLookAndFeelChanged();

    applyMeteringColour();
}

std::unique_ptr<XmlElement> MemaUIComponent::createStateXml()
{
    auto stateXml = std::make_unique<juce::XmlElement>(MemaAppConfiguration::getTagName(MemaAppConfiguration::TagID::UICONFIG));

    int paletteStyle = -1;
    if (!m_followLocalStyle)
    {
        if (auto customLAF = dynamic_cast<JUCEAppBasics::CustomLookAndFeel*>(&getLookAndFeel()))
            paletteStyle = customLAF->getPaletteStyle();
    }
    stateXml->setAttribute(MemaAppConfiguration::getAttributeName(MemaAppConfiguration::AttributeID::PALETTESTYLE), paletteStyle);
    stateXml->setAttribute(MemaAppConfiguration::getAttributeName(MemaAppConfiguration::AttributeID::METERINGCOLOR),
        JUCEAppBasics::Theme::getAccentName(JUCEAppBasics::Theme::findAccentByColour(m_meteringColour).value_or(JUCEAppBasics::Theme::AccentColour::Green)));

    return stateXml;
}

bool MemaUIComponent::setStateXml(XmlElement* stateXml)
{
    if (!stateXml || (stateXml->getTagName() != MemaAppConfiguration::getTagName(MemaAppConfiguration::TagID::UICONFIG)))
        return false;

    auto paletteStyle = stateXml->getIntAttribute(MemaAppConfiguration::getAttributeName(MemaAppConfiguration::AttributeID::PALETTESTYLE), -1);
    m_followLocalStyle = (-1 == paletteStyle);
    if (m_followLocalStyle)
        darkModeSettingChanged();
    else
        applyPaletteStyle(JUCEAppBasics::CustomLookAndFeel::PaletteStyle(paletteStyle));
    m_settingsItems[MemaSettingsOption::LookAndFeel_Automatic] = std::make_pair("Automatic", -1 == paletteStyle);
    m_settingsItems[MemaSettingsOption::LookAndFeel_Dark] = std::make_pair("Dark", JUCEAppBasics::CustomLookAndFeel::PaletteStyle::PS_Dark == paletteStyle);
    m_settingsItems[MemaSettingsOption::LookAndFeel_Light] = std::make_pair("Light", JUCEAppBasics::CustomLookAndFeel::PaletteStyle::PS_Light == paletteStyle);

    // the accent colour is persisted by name; an unknown value (e.g. a colour string of an older version) falls back to the default
    const auto accent = JUCEAppBasics::Theme::findAccentByName(stateXml->getStringAttribute(MemaAppConfiguration::getAttributeName(MemaAppConfiguration::AttributeID::METERINGCOLOR)).trim())
        .value_or(JUCEAppBasics::Theme::AccentColour::Green);
    setMeteringColour(JUCEAppBasics::Theme::getAccentColour(accent));
    for (auto i = 0; i < JUCEAppBasics::Theme::numAccentColours; ++i)
        m_settingsItems[MemaSettingsOption::MeteringColour_First + i] = std::make_pair(JUCEAppBasics::Theme::getAccentMenuName(JUCEAppBasics::Theme::getAccentColourByIndex(i)).toStdString(), i == static_cast<int>(accent) ? 1 : 0);

    return true;
}

void MemaUIComponent::handleSettingsMenuResult(int selectedId)
{
    if (0 == selectedId)
    {
        return; // nothing selected, dismiss
    }
    else if (MemaSettingsOption::LookAndFeel_First <= selectedId && MemaSettingsOption::LookAndFeel_Last >= selectedId)
    {
        handleSettingsLookAndFeelMenuResult(selectedId);
    }
    else if (MemaSettingsOption::MeteringColour_First <= selectedId && MemaSettingsOption::MeteringColour_Last >= selectedId)
    {
        handleSettingsMeteringColourMenuResult(selectedId);
    }
    else if (MemaSettingsOption::LoadConfig == selectedId)
    {
        if (onLoadConfig) onLoadConfig();
    }
    else if (MemaSettingsOption::SaveConfig == selectedId)
    {
        if (onSaveConfig) onSaveConfig();
    }
    else if (MemaSettingsOption::PairingToken == selectedId)
    {
        showPairingTokenDialog();
    }
    else
        jassertfalse; // unhandled menu entry!?

    if (onSettingsChanged)
        onSettingsChanged();
}

void MemaUIComponent::handleSettingsLookAndFeelMenuResult(int selectedId)
{
    // helper internal function to avoid code clones
    std::function<void(int, int, int)> setSettingsItemsCheckState = [=](int a, int b, int c) {
        m_settingsItems[MemaSettingsOption::LookAndFeel_Automatic].second = a;
        m_settingsItems[MemaSettingsOption::LookAndFeel_Dark].second = b;
        m_settingsItems[MemaSettingsOption::LookAndFeel_Light].second = c;
        };

    switch (selectedId)
    {
    case MemaSettingsOption::LookAndFeel_Automatic:
        setSettingsItemsCheckState(1, 0, 0);
        m_followLocalStyle = true;
        darkModeSettingChanged();
        break;
    case MemaSettingsOption::LookAndFeel_Dark:
        setSettingsItemsCheckState(0, 1, 0);
        m_followLocalStyle = false;
        applyPaletteStyle(JUCEAppBasics::CustomLookAndFeel::PaletteStyle::PS_Dark);
        break;
    case MemaSettingsOption::LookAndFeel_Light:
        setSettingsItemsCheckState(0, 0, 1);
        m_followLocalStyle = false;
        applyPaletteStyle(JUCEAppBasics::CustomLookAndFeel::PaletteStyle::PS_Light);
        break;
    default:
        jassertfalse; // unknown id fed in unintentionally ?!
        break;
    }
}

void MemaUIComponent::handleSettingsMeteringColourMenuResult(int selectedId)
{
    // the settings menu entries are in the order of JUCEAppBasics::Theme::AccentColour
    const auto index = selectedId - MemaSettingsOption::MeteringColour_First;
    if (0 > index || JUCEAppBasics::Theme::numAccentColours <= index)
    {
        jassertfalse; // unknown id fed in unintentionally ?!
        return;
    }

    for (auto i = 0; i < JUCEAppBasics::Theme::numAccentColours; ++i)
        m_settingsItems[MemaSettingsOption::MeteringColour_First + i].second = (i == index) ? 1 : 0;
    setMeteringColour(JUCEAppBasics::Theme::getAccentColour(JUCEAppBasics::Theme::getAccentColourByIndex(index)));
}

void MemaUIComponent::showPairingTokenDialog()
{
    auto currentToken = onGetPairingToken ? onGetPairingToken() : juce::String();

    auto* aw = new juce::AlertWindow("Pairing token",
        "Network clients (Mema.Mo, Mema.Re) must present this token to connect. Leave empty to allow any client (default).",
        juce::MessageBoxIconType::NoIcon);
    aw->addTextEditor("token", currentToken, "Token:");
    aw->addButton("Set", 1, juce::KeyPress(juce::KeyPress::returnKey));
    aw->addButton("Cancel", 0, juce::KeyPress(juce::KeyPress::escapeKey));

    aw->enterModalState(true, juce::ModalCallbackFunction::create([this, aw](int result) {
        if (1 == result && onPairingTokenChanged)
            onPairingTokenChanged(aw->getTextEditorContents("token"));
    }), true);
}

void MemaUIComponent::setMeteringColour(const juce::Colour& meteringColour)
{
    m_meteringColour = meteringColour;

    applyMeteringColour();
}

void MemaUIComponent::applyMeteringColour()
{
    JUCEAppBasics::CustomLookAndFeel::applyAccentColour(getLookAndFeel(), m_meteringColour);
}

} // namespace Mema
