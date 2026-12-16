cmake_minimum_required(VERSION 3.31)

project(Distortion VERSION 0.1.0)

juce_add_plugin(${PROJECT_NAME}
    COMPANY_NAME Aemlyflow
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT FALSE
    NEEDS_MIDI_OUTPUT FALSE
    PLUGIN_MANUFACTURER_CODE AMFW
    PLUGIN_CODE AFDS
    FORMATS AU VST3 Standalone
    PRODUCT_NAME "AFDistort"
    COPY_PLUGIN_AFTER_BUILD TRUE
)

juce_add_binary_data(DistortionAssets
    NAMESPACE assets
    SOURCES
        ../assets/background.png
        ../assets/drive-lb.PNG
        ../assets/tone-lb.PNG
        ../assets/output-lb.PNG
        ../assets/bypass-pressed.png
        ../assets/bypass-npressed.png
        ../assets/knobs/knob_1.png
        ../assets/knobs/knob_2.png
        ../assets/knobs/knob_3.png
        ../assets/knobs/knob_4.png
        ../assets/knobs/knob_5.png
        ../assets/knobs/knob_6.png
        ../assets/knobs/knob_7.png
        ../assets/knobs/knob_8.png
        ../assets/knobs/knob_9.png
        ../assets/knobs/knob_10.png
        ../assets/knobs/knob_11.png
        ../assets/knobs/knob_12.png
        ../assets/knobs/knob_13.png
        ../assets/knobs/knob_14.png
        ../assets/knobs/knob_15.png
        ../assets/knobs/knob_16.png
        ../assets/knobs/knob_17.png
        ../assets/knobs/knob_18.png
        ../assets/knobs/knob_19.png
        ../assets/knobs/knob_20.png
        ../assets/knobs/knob_21.png
        ../assets/knobs/knob_22.png
        ../assets/knobs/knob_23.png
        ../assets/knobs/knob_24.png
        ../assets/knobs/knob_25.png
        ../assets/knobs/knob_26.png
        ../assets/knobs/knob_27.png
        ../assets/knobs/knob_28.png
        ../assets/knobs/knob_29.png
        ../assets/knobs/knob_30.png
        ../assets/knobs/knob_31.png
        ../assets/knobs/knob_32.png
        ../assets/knobs/knob_33.png
        ../assets/knobs/knob_34.png
        ../assets/knobs/knob_35.png
        ../assets/knobs/knob_36.png
        ../assets/knobs/knob_37.png
        ../assets/knobs/knob_38.png
        ../assets/knobs/knob_39.png
        ../assets/knobs/knob_40.png
        ../assets/knobs/knob_41.png
        ../assets/knobs/knob_42.png
        ../assets/knobs/knob_43.png
        ../assets/knobs/knob_44.png
        ../assets/knobs/knob_45.png
        ../assets/knobs/knob_46.png
        ../assets/knobs/knob_47.png
        ../assets/knobs/knob_48.png
        ../assets/knobs/knob_49.png
        ../assets/knobs/knob_50.png
        ../assets/knobs/knob_51.png
        ../assets/knobs/knob_52.png
        ../assets/knobs/knob_53.png
        ../assets/knobs/knob_54.png
        ../assets/knobs/knob_55.png
        ../assets/knobs/knob_56.png
        ../assets/knobs/knob_57.png
        ../assets/knobs/knob_58.png
        ../assets/knobs/knob_59.png
        ../assets/knobs/knob_60.png
        ../assets/knobs/knob_61.png
)

target_sources(${PROJECT_NAME}
    PRIVATE
        source/PluginEditor.cpp
        source/PluginProcessor.cpp
)

target_include_directories(${PROJECT_NAME}
    PRIVATE
        include
        # ${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}_artefacts/JuceLibraryCode
)

target_link_libraries(${PROJECT_NAME}
    PRIVATE
        juce::juce_audio_utils
    PUBLIC
        juce::juce_recommended_config_flags
        juce::juce_recommended_lto_flags
        juce::juce_recommended_warning_flags
)

target_link_libraries(${PROJECT_NAME}
    PRIVATE
        DistortionAssets
        juce::juce_gui_basics
        juce::juce_audio_processors
        juce::juce_dsp
)

target_compile_definitions(${PROJECT_NAME}
    PUBLIC
        JUCE_WEB_BROWSER=0
        JUCE_USE_CURL=0
        JUCE_VST3_CAN_REPLACE_VST2=0
)

if (MSVC)
target_compile_definitions(${PROJECT_NAME}
    PRIVATE
        _SILENCE_CXX23_ALIGNED_STORAGE_DEPRECATION_WARNING
)
endif()
