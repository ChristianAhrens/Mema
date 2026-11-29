# Measures the paint cost of the heaviest views. To compare with an earlier revision, export that revision of Mema and of
# JUCE-AppBasics with git archive and point MEMA_ROOT and APPBASICS_ROOT at them:
#   cmake -S Tools/PaintBenchmark -B build/bench -DCMAKE_BUILD_TYPE=Release [-DMEMA_ROOT=... -DAPPBASICS_ROOT=...]
#   cmake --build build/bench -j8 && build/bench/Bench_artefacts/Release/Bench
cmake_minimum_required(VERSION 3.22)
project(PaintBenchmark VERSION 1.0.0 LANGUAGES CXX C)

set(MEMA_ROOT ${CMAKE_CURRENT_LIST_DIR}/../.. CACHE PATH "Mema checkout or export")
set(APPBASICS_ROOT ${MEMA_ROOT}/submodules/JUCE-AppBasics CACHE PATH "JUCE-AppBasics checkout or export")
add_subdirectory(${CMAKE_CURRENT_LIST_DIR}/../../submodules/JUCE JUCE)

juce_add_gui_app(Bench PRODUCT_NAME Bench)
target_sources(Bench PRIVATE
  ${CMAKE_CURRENT_LIST_DIR}/PaintBenchmark.cpp
  "${MEMA_ROOT}/Source/MemaProcessor/AbstractProcessorData.cpp"
  "${MEMA_ROOT}/Source/MemaProcessor/ProcessorLevelData.cpp"
  "${MEMA_ROOT}/Source/MemaProcessor/ProcessorSpectrumData.cpp"
  "${MEMA_ROOT}/Source/MemaProcessor/ProcessorAudioSignalData.cpp"
  "${MEMA_ROOT}/Source/MemaProcessor/ProcessorDataAnalyzer.cpp"
  "${MEMA_ROOT}/Source/MemaProcessor/MemaCommanders.cpp"
  "${MEMA_ROOT}/Source/MemaAppConfiguration.cpp"
  "${APPBASICS_ROOT}/Source/AppConfigurationBase.cpp"
  "${MEMA_ROOT}/Source/MemaClientCommon/MemaClientControlComponentBase.cpp"
  "${MEMA_ROOT}/Source/MemaClientCommon/FaderbankControlComponent.cpp"
  "${MEMA_ROOT}/Source/MemaClientCommon/TwoDFieldOutputComponent.cpp"
  "${MEMA_ROOT}/Source/MemaProcessorEditor/MeterbridgeComponent.cpp"
  "${MEMA_ROOT}/Source/MemaProcessorEditor/AbstractAudioVisualizer.cpp"
  "${MEMA_ROOT}/Source/MemaClientCommon/TwoDFieldMultisliderComponent.cpp"
  "${APPBASICS_ROOT}/Source/TwoDFieldBase.cpp"
  "${APPBASICS_ROOT}/Source/ToggleStateSlider.cpp"
  "${APPBASICS_ROOT}/Source/FixedFontTextEditor.cpp"
  "${APPBASICS_ROOT}/Source/ServiceTopologyTreeView.cpp"
  "${APPBASICS_ROOT}/Source/ServiceTopologyManager.cpp"
  "${APPBASICS_ROOT}/Source/CustomLookAndFeel.cpp"
  "${MEMA_ROOT}/Source/MemaProcessorEditor/CrosspointsControlComponent.cpp")
target_compile_definitions(Bench PRIVATE JUCE_MODAL_LOOPS_PERMITTED=1 JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0 JUCE_STANDALONE_APPLICATION=1)
target_include_directories(Bench PRIVATE ${MEMA_ROOT}/Source ${APPBASICS_ROOT}/Source ${APPBASICS_ROOT})
target_link_libraries(Bench PRIVATE juce::juce_audio_basics juce::juce_audio_devices juce::juce_audio_formats juce::juce_audio_processors juce::juce_audio_processors_headless juce::juce_audio_utils juce::juce_core juce::juce_data_structures juce::juce_dsp juce::juce_events juce::juce_graphics juce::juce_gui_basics juce::juce_gui_extra juce::juce_recommended_config_flags)
juce_generate_juce_header(Bench)
juce_add_binary_data(MemaBin SOURCES ${MEMA_ROOT}/Resources/MemaDefault.config)
target_link_libraries(Bench PRIVATE MemaBin)
