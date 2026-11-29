# Mema Changelog
All notable changes to Mema will be documented in this file.

The format is based on [Keep a Changelog](http://keepachangelog.com/en/1.0.0/)
and this project adheres to [Semantic Versioning](http://semver.org/spec/v2.0.0.html).

## [Unreleased]

## [1.0.0] 2026-11-29
Mema, Mema.Mo and Mema.Re reach version 1.0.0 with a completely redesigned look and new Linux packages.

### Added
- Linux: deb (Debian, Ubuntu, Raspberry Pi OS) and rpm (Fedora, openSUSE) packages for x64 and arm64 that install the required libraries by themselves and add Mema, Mema.Mo and Mema.Re with their icons to the application menu
- Mema.Mo: faint level rings in the 2D fields, a dB scale on the meter bridge and a quiet dB reference in the spectrum
- Mema.Mo and Mema.Re: the toolbar buttons in the upper left corner sit on a see-through plate

### Changed
- Redesigned look of all three apps: rounded buttons with outline mute buttons and accent-filled select buttons, redrawn sliders, combo boxes, tick boxes, scroll bars, tabs, text fields and tree views, and the accent for the Mema crosspoints, load bars and level meters
- Mema: the toolbar buttons and the plug-in row sit on plates
- Mema.Mo: spectrum, waveform, meter and 2D field areas are rounded boxes; the spectrum draws the peak graph with a fill below it
- Mema.Re: the loudspeaker names of the panning view are drawn outside the input knobs
- Linux downloads are packages instead of zip files with a script to install the dependencies

### Fixed
- Mema.Mo: the two circles of a 2D field and their channel names no longer overlap at some window shapes
- Mema.Mo and Mema.Re: Join session is only enabled while a session that can be joined is selected

## [0.12.0] 2026-11-28
### Added
- Buttons, sliders, combo boxes, tick boxes and scroll bars now show hover, pressed, focus and disabled states, identical in Mema, Mema.Mo and Mema.Re

### Changed
- Mema is now a menu bar app without Dock icon on macOS
- Mema, Mema.Mo and Mema.Re share one consistent look; tooltips, links, popup menus and call outs follow the light or dark palette and stay readable
- The accent colour is stored by name; an accent colour saved by an earlier version resets to green
- Mema.Re plug-in controls start with the small controls size, like the other control formats
- Updated to JUCE 9.0.6

### Fixed
- Mema.Mo and Mema.Re no longer reconnect in a loop after Mema rejected the connection or stay connected after a corrupt message; they report it once and return to service discovery
- Mema no longer sends a change back to the client it came from, no longer reloads the plug-in when a UI setting changes and no longer shows NLoad bars of disconnected clients
- Mema fits the usable screen (the crosspoint matrix scrolls), shows the vertical meterbridge range text and has a close button in its Linux window
- Mema.Re: mute clicks change only the clicked mute, ADM-OSC mute changes reach Mema, the 2D panning field sends nothing without user action, settings menu actions apply once and first start uses the right defaults; matrix rotaries follow the accent colour
- Mema.Mo: the channel count is kept when its menu is dismissed (COUNT=0 shows an empty waveform), the 2D output field follows channel configuration changes and the spectrum channel count button no longer covers channel 1
- Fullscreen detection works on iOS, Android and Linux

## [0.11.1] 2026-09-09
### Added
- Added unit testing infrastructure, incl. basic Mema, Mema.Mo and Mema.Re unittest coverage

### Changed
- Changed CI from AppVeyor to Github Workflows
- Changed submodule JUCE to tag 9.0.2

### Fixed
- Fixed Mema.Re remote control networking
- Fixed ProcessorDataAnalyzer level/spectrum reading stale buffer data

## [0.11.0] 2026-09-03
### Added

### Changed
- Changed submodule JUCE to new major release 9
- Changed submodule NanoOcp to latest JUCEless release

### Fixed
- Fixed Mema.Re panning sharpness to allow input to single output panning (Github issue #6)

## [0.10.6] 2026-05-30
### Added
- Added option to show plug-in UI when using Mema in CLI mode (--headless)

### Changed
- Changed github pages deployment to dedicated product page and deploy doxygen to subdirectory
- Changed submodule JUCE to tag 8.0.13

### Fixed
- Fixed Mema.Mo and Mema.Re iOS launchscreen icons
- Fixed macOS/iOS app liquid-glass icons to comply with macOS/iOS/iPadOS 26 mask (finally make use of .icon assets supported by JUCE 8.0.13)
- Fixed Mema segfault on Linux (ALSA) when using device channel configs with disabled indices or with class complient mode usb interfaces and low channel counts

## [0.10.5] 2026-04-26
### Added
- Added Mema plug-in config (enabled, pre/post, remote control params) to CLI interface

### Changed

### Fixed
- Fixed Mema losing the entire audio config (incl. plug-in setup) in case of only the chosen audio device being temporarily unavailable
- Fixed audio interruption when changing ui settings

## [0.10.4] 2026-04-12
### Added
- Added Mema plug-in post+enable state remote control possibility and added support for this to Mema.Re
- Added Mema plug-in parameter control user sorting and added support for parameter order to Mema.Re

### Changed

### Fixed
- Fixed Mema plug-in parameter popup displaying of long list of items by adding scrollable viewport
- Fixed Mema plug-in hosting to support all possible channelset formats with given device channel count (pre/post dependant)

## [0.10.3] 2026-03-29
### Added

### Changed
- Changed Mema.Re plug-in parameters UI layouting to be aspect ratio respecting and centered

### Fixed
- Fixed Mema.Re continuous plug-in parameters resetting to defaults on new connection
- Fixed Mema.Re blank plug-in parameters UI when initially connecting to Mema
- Fixed Mema.Re stale crosspoint/mute data from previous sessions obscuring the displayed initial UI values
- Fixed Mema.Re distorted 2D Field circle painting
- Fixed Mema plug-in parameter reinitializing/resetting and broadcasting to connected clients on plug-in (re-)load
- Fixed Mema UI crosspoints toggle issue

## [0.10.2] 2026-03-26
### Added

### Changed
- Changed VS build to statically link vs runtime
- Changed company website and about dialog link to github pages
- Changed metering audio tap-in to be pre-plugin for 'pre' setting and post-plugin for 'post' setting, incl. README documentation

### Fixed
- Fixed Mema plug-in pre/post processing and potential incorrect initialization and buffer processing
- Fixed iOS native device insets handling (e.g. iPad top-bar overlap) by integrating updated JUCE-AppBasics
- Fixed broken VS2022 CI and github pages content deployment

## [0.10.1] 2026-03-15
### Added
- Added comandline parameter --noupdates to Mema, Mema.Mo and Mema.Re to prevent automatic search for updates and resulting popup notification
- Added comandline parameter --noconfigui to Mema.Mo and Mema.Re to hide the upper-left-corner config ui elements
- Added simple CLI menu interface to Mema when running in headless mode (--headless) incl. README documentation

### Changed

### Fixed

## [0.10.0] 2026-03-02
### Added
- Added Mema plug-in parameter remote control
- Added Mema.Mo spectrum visualizer
- Added Mema.Re plug-in control
- Added Mema.Mo and Mema.Re fullscreen toggling support (Windows, Linux, macOS)
- Added Mema, Mema.Mo, Mema.Re UI colouring option 'Laser'

### Changed
- Updated JUCE framework to 8.0.12
- Changed Windows default deployment to VisualStudio2026

### Fixed
- Fixed Mema.Re not updation control parameters correctly upon intial connection to Mema

## [0.9.0] 2025-12-07
### Added
- Added support for 'ServiceTopology' management for detection and connection inbetween Mema, Mema.Mo and Mema.Re

### Changed
- Updated JUCE framework to 8.0.11
- Changed Mema.Mo background color to align with Mema.Re and Mema appearance

### Fixed
- Fixed 'Follow Mema' lookAndFeel setting for Mema.Mo and Mema.Re
- Fixed Mema standalone window not being cleaned up when triggered as fanout
- Fixed lost Mema.Re control colour setting for 'Anni pink'
- Fixed Linux CI

## [0.8.0] 2025-09-26
### Added
- Added Mema.Re ADM-OSC external control support
- Added Mema configuration save/load option
- Added quadrophonic output channel layout support to Mema.Mo and Mema.Re

### Changed
- Changed Mema, Mema.Mo, Mema.Re app icons to IconComposer created liquidGlass design
- Changed Mema.Mo and Mema.Re default UI sizes (macOS, Windows)
- Changed submodule JUCE to tag 8.0.10
- Changed Mema behavior to reset patch to unity when selecting different audio IO device

### Fixed
- Fixed potential Mema access violation when changing the audio device setup
- Fixed Mema.Re UI layouting when in faderbank mode and changing IO control direction

## [0.7.0] 2025-08-16
### Added
- Added Mema.Re panning control to be available in s,m,l sizing
- Added Mema.Mo waveform visualization channel cound selection to be persisted in xml config

### Changed
- Changed Mema.Mo waveform visualizer track separation
- Changed readme contents to include more Mema.Re related infos and overall update

### Fixed
- Fixed Mema UI custom lookandfeel availability for pluginloader popup
- Fixed Mema.Re panning control sharpness edit focus grab and UI area resizing

## [0.6.3] 2025-08-04
### Added

### Changed
- Changed Mema.Re input position sharpness parameter to be a per-input parameter

### Fixed
- Fixed Mema.Mo and Mema.Re to be able to connect to Mema instances while running on the same UNIX host
- Fixed Mema to correctly forward client control data to other connected clients
- Fixed Mema.Re 2D surround field panner to distribute inputs in a full circle by default and preserve manually modified positions
- Fixed Mema.Re 2D surround field panner input position stacking order and painting
- Fixed Mema.Mo and Mema.Re to allow new Mema instance selection on manual disconnect

## [0.6.2] 2025-07-27
### Added
- Added Mema.Mo waveform visualizer option
- Added Mema.Re 2D surround field panner, incl. sharpness parameter

### Changed

### Fixed

## [0.6.1] 2025-07-07
### Added
- Added Mema.Mo and Mema.Re coexistance awareness to prompt the user with discovery inavailablity when running at the same time

### Changed
- Updated JUCE framework to 8.0.8

### Fixed
- Fixed Mema crash when currently used audio device is removed from host

## [0.6.0] 2025-07-02
### Added
- Added new Mema client app - Mema.Re

### Changed
- Added service-to-connect to info to UI when clients are waiting to connect to Mema

### Fixed
- Fixed AudioBufferMessage data serialization when sending to clients

## [0.5.1] 2025-05-24
### Added
- Added Mema.Mo persistent configuration to restore UI and connection state after restart or connection loss

### Changed

### Fixed
- Fixed Mema crash on darkmode change

## [0.5.0] 2025-05-04
### Added
- Added plug-in processing switchability pre/post matrix
- Added plug-in state saving to and restoring from xml configuration
- Added storing MemaProcessor processing config state to and restore from xml (crosspoints + mutes)
- Added button to reset matrix to unity and unmute all IOs to UI

### Changed
- Changed Mema to be a CalloutBox from menubar, incl. major code refactoring to enable this
- Changed macOS DiskImage deployment to generate custom image for mounting
- Changed Mema / Mema.Mo icons to comply with general app icon scheme

### Fixed
- Fixed automatic Mema.Mo app hibernation (esp. of interest on iOS)
- Fixed processing for small buffer sizes (buffers smaller than a centisecond worth auf samples)

## [0.4.2] 2025-02-09
### Added
- Added metering colour selection to Mema and Mema.Mo
- Added manual LookAndFeel selection to Mema in addtion to automatic
- Added level processing to Mema routing matrix
- Added routing matrix level control to Mema UI

### Changed

### Fixed
- Fixed occasional unexpected Mema app termination on macOS when Mema.Mo instances disconnect

## [0.4.1] 2025-01-19
### Added
- Added saving/loading active plugin information to/from configuration file
- Added button to toggle showing Mema as standalone window
- Added macOS taskbar options menu to toggle showing mema as standalone window
- Added 9.1.6 channel layout to supported monitoring formats of Mema.Mo

### Changed
- Changed Mema.Mo default style to dark
- Changed JUCE framework version to tag 8.0.6

### Fixed
- Fixed Mema visibility toggling by fixing grabbing keyboard focus when shown
- Fixed Mema on Linux by always showing as standalone window

## [0.4.0] 2025-01-05
### Added
- Added support for optional VST/VST3/AU/LADSPA/LV2 plugin processing of audio signal before handing over to in routing matrix to Mema

### Changed
- Changed Mema.Mo 2D Field visualization to use a 5px levelmeter basewith for when singled out channel levels would otherwise remain invisible

### Fixed
- Fixed Mema main UI popup positioning to avoid offscreen area for large routing matrix sizes
- Fixed and streamlined levelmetering to consistent -80dBFS...0dBFS

## [0.3.2] 2024-12-05
### Added
- Added configurable 2D surround field visualization to Mema.Mo

### Changed

### Fixed
- Fixed Mema crosspoint patch to not be reset to unity when new Mema.Mo connections are established

## [0.3.1] 2024-11-23
### Added
- Added automatic update detection

### Changed

### Fixed

## [0.3.0] 2024-11-16
### Added

### Changed
- Project is now called 'Mema' accompanied by 'Mema.Mo' app

### Fixed
- Fixed storing and loading audio IO setup to config file

## [0.2.2] 2024-11-13
### Added
- Added visualization of network connections load incl. ovl to MenuBarMatrix
- Added support for portrait UI layout to MenuBarMatrixMonitor

### Changed

### Fixed
- Fixed potential macOS silent crash by checking network connection connected state before sending

## [0.2.1] 2024-11-06
### Added
- Added support for multiple MenuBarMatrixMontor connections to single MenuBarMatrix instance
- Added network decoupling from UI incl. dedicated network load monitoring per connection

### Changed

### Fixed
- Fixed MenuBarMatrix service advertisement for Windows

## [0.2.0] 2024-11-01
### Added
- Added improved README contents
- Added AppVeyor CI for macOS/Windows/Linux

### Changed
- Changed macOS app Sandbox to on
- Improved performance

### Fixed
- Fixed macOS, iOS provisioning
- Fixed typo and UI sizing issues

## [0.1.1] 2024-10-26
### Added
- Added capability to manually select LookAndFeel to MenuBarMatrixMonitor
- Added capability to manually disconnect from host to MenuBarMatrixMonitor

### Changed

### Fixed
- Fixed automated build environment for macOS, Windows, Linux
- Fixed incorrect link to github in MenuBarMatrixMonitor 'about'

## [0.1.0] 2024-10-23
### Added
- Initially added MenuBarMatrix toolbar audio rooting tool, incl. TCP/IP remote monitoring interface
- Initially added MenuBarMatrixMonitor Desktop-, Mobile- and Embedded-App to connect to MenuBarMatrix instances to provide level metering

### Changed

### Fixed
