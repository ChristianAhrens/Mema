# Renders a sheet of the basic blocks in Dark and Light with every accent:
#   cmake -S Tools/ThemeSheet -B build/sheet -DCMAKE_BUILD_TYPE=Release && cmake --build build/sheet -j8
#   build/sheet/ThemeSheet_artefacts/Release/ThemeSheet.app/Contents/MacOS/ThemeSheet ThemeSheet.png
cmake_minimum_required(VERSION 3.22)
project(ThemeSheet VERSION 1.0.0 LANGUAGES CXX C)

set(MEMA_ROOT ${CMAKE_CURRENT_LIST_DIR}/../..)
add_subdirectory(${MEMA_ROOT}/submodules/JUCE JUCE)

juce_add_gui_app(ThemeSheet PRODUCT_NAME ThemeSheet)
target_sources(ThemeSheet PRIVATE
  ${CMAKE_CURRENT_LIST_DIR}/ThemeSheet.cpp
  "${MEMA_ROOT}/Source/MemaProcessor/AbstractProcessorData.cpp"
  "${MEMA_ROOT}/Source/MemaProcessor/ProcessorLevelData.cpp"
  "${MEMA_ROOT}/Source/MemaProcessor/ProcessorSpectrumData.cpp"
  "${MEMA_ROOT}/Source/MemaProcessor/ProcessorAudioSignalData.cpp"
  "${MEMA_ROOT}/Source/MemaProcessor/ProcessorDataAnalyzer.cpp"
  "${MEMA_ROOT}/Source/MemaProcessor/MemaCommanders.cpp"
  "${MEMA_ROOT}/Source/MemaAppConfiguration.cpp"
  "${MEMA_ROOT}/submodules/JUCE-AppBasics/Source/AppConfigurationBase.cpp"
  "${MEMA_ROOT}/Source/MemaClientCommon/MemaClientControlComponentBase.cpp"
  "${MEMA_ROOT}/Source/MemaClientCommon/FaderbankControlComponent.cpp"
  "${MEMA_ROOT}/Source/MemaClientCommon/TwoDFieldOutputComponent.cpp"
  "${MEMA_ROOT}/Source/MemaProcessorEditor/MeterbridgeComponent.cpp"
  "${MEMA_ROOT}/Source/MemaProcessorEditor/AbstractAudioVisualizer.cpp"
  "${MEMA_ROOT}/Source/MemaClientCommon/TwoDFieldMultisliderComponent.cpp"
  "${MEMA_ROOT}/submodules/JUCE-AppBasics/Source/TwoDFieldBase.cpp"
  "${MEMA_ROOT}/submodules/JUCE-AppBasics/Source/ToggleStateSlider.cpp"
  "${MEMA_ROOT}/submodules/JUCE-AppBasics/Source/FixedFontTextEditor.cpp"
  "${MEMA_ROOT}/submodules/JUCE-AppBasics/Source/ServiceTopologyTreeView.cpp"
  "${MEMA_ROOT}/submodules/JUCE-AppBasics/Source/ServiceTopologyManager.cpp"
  "${MEMA_ROOT}/submodules/JUCE-AppBasics/Source/CustomLookAndFeel.cpp")
target_compile_definitions(ThemeSheet PRIVATE JUCE_MODAL_LOOPS_PERMITTED=1 JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0 JUCE_STANDALONE_APPLICATION=1)
target_include_directories(ThemeSheet PRIVATE ${MEMA_ROOT}/Source ${MEMA_ROOT}/submodules/JUCE-AppBasics/Source ${MEMA_ROOT}/submodules/JUCE-AppBasics)
target_link_libraries(ThemeSheet PRIVATE juce::juce_audio_basics juce::juce_audio_devices juce::juce_audio_formats juce::juce_audio_processors juce::juce_audio_processors_headless juce::juce_audio_utils juce::juce_core juce::juce_data_structures juce::juce_dsp juce::juce_events juce::juce_graphics juce::juce_gui_basics juce::juce_gui_extra juce::juce_recommended_config_flags)
juce_generate_juce_header(ThemeSheet)
juce_add_binary_data(MemaBin SOURCES ${MEMA_ROOT}/Resources/MemaDefault.config)
target_link_libraries(ThemeSheet PRIVATE MemaBin)
