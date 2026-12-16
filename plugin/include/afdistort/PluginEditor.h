#pragma once

#include "PluginProcessor.h"
#include "BinaryData.h"
#include "juce_graphics/juce_graphics.h"
#include "juce_gui_basics/juce_gui_basics.h"

typedef juce::AudioProcessorValueTreeState::SliderAttachment SliderAttachment;


struct AssetData
{
	const char* data;
	int size;
};


class OtherLookAndFeel : juce::LookAndFeel_V4
{
public:
    OtherLookAndFeel() { setColour(juce::Slider::thumbColourId, juce::Colours::red); }

    void drawRotarySlider(juce::Graphics& g, int x, int y, int width, int height,
                          float sliderPos, const float rotaryStartAngle, const float rotaryEndAngle,
                          juce::Slider&) override
    {
        auto radius = (float) juce::jmin (width / 2, height / 2) - 4.0f;
        auto centreX = (float) x + (float) width * 0.5f;
        auto centreY = (float) y + (float) height * 0.5f;
        auto rx = centreX - radius;
        auto ry = centreY - radius;
        auto rw = radius * 2.0f;
        auto angle = rotaryStartAngle + sliderPos * (rotaryEndAngle - rotaryStartAngle);

        g.setColour(juce::Colours::orange);
        g.fillEllipse(rx, ry, rw, rw);

        g.setColour(juce::Colours::red);
        g.drawEllipse(rx, ry, rw, rw, 1.0f);

        juce::Path p;
        auto pointerLength = radius * 0.33f;
        auto pointerThickness = 2.0f;
        p.addRectangle(-pointerThickness * 0.5f, -radius, pointerThickness, pointerLength);
        p.applyTransform(juce::AffineTransform::rotation(angle).translated(centreX, centreY));
        g.setColour(juce::Colours::yellow);
        g.fillPath(p);
    }

private:

};


class KnobLookAndFeel : public juce::LookAndFeel_V4
{
public:
	void setImages(const std::array<juce::Image, 61>* imgs);
	void drawRotarySlider(juce::Graphics& g, int x, int y, int width, int height,
                          float sliderPos, float rotaryStartAngle, float rotaryEndAngle,
                          juce::Slider& slider) override;
private:
	const std::array<juce::Image, 61>* images = nullptr;
};


//==============================================================================
class DistortionAudioProcessorEditor final : public juce::AudioProcessorEditor
{
public:
    explicit DistortionAudioProcessorEditor (DistortionAudioProcessor&, juce::AudioProcessorValueTreeState& vts);
    ~DistortionAudioProcessorEditor() override;

    //==============================================================================
    void paint (juce::Graphics&) override;
    void resized() override;

private:
    // This reference is provided as a quick way for your editor to
    // access the processor object that created it.
    DistortionAudioProcessor& processorRef;
    juce::ImageComponent background;
    juce::ImageComponent drive_lb;
    juce::ImageComponent tone_lb;
    juce::ImageComponent output_lb;
    juce::ImageButton bypass_btn;
    KnobLookAndFeel klf;

    juce::Image bg_img = juce::ImageCache::getFromMemory(
        assets::background_png,
        assets::background_pngSize
    );

    juce::Image drive_lb_img = juce::ImageCache::getFromMemory(
        assets::drivelb_PNG,
        assets::drivelb_PNGSize
    );

    juce::Image tone_lb_img = juce::ImageCache::getFromMemory(
        assets::tonelb_PNG,
        assets::tonelb_PNGSize
    );

    juce::Image output_lb_img = juce::ImageCache::getFromMemory(
        assets::outputlb_PNG,
        assets::outputlb_PNGSize
    );

    juce::Image bypass_npressed_img = juce::ImageCache::getFromMemory(
        assets::bypassnpressed_png,
        assets::bypassnpressed_pngSize
    );

    juce::Image bypass_pressed_img = juce::ImageCache::getFromMemory(
        assets::bypasspressed_png,
        assets::bypasspressed_pngSize
    );

    std::array<AssetData, 61> knobAssets {{
    	{assets::knob_1_png, assets::knob_1_pngSize},
     	{assets::knob_2_png, assets::knob_2_pngSize},
      	{assets::knob_3_png, assets::knob_3_pngSize},
     	{assets::knob_4_png, assets::knob_4_pngSize},
      	{assets::knob_5_png, assets::knob_5_pngSize},
     	{assets::knob_6_png, assets::knob_6_pngSize},
      	{assets::knob_7_png, assets::knob_7_pngSize},
     	{assets::knob_8_png, assets::knob_8_pngSize},
      	{assets::knob_9_png, assets::knob_9_pngSize},
     	{assets::knob_10_png, assets::knob_10_pngSize},
      	{assets::knob_11_png, assets::knob_11_pngSize},
     	{assets::knob_12_png, assets::knob_12_pngSize},
      	{assets::knob_13_png, assets::knob_13_pngSize},
     	{assets::knob_14_png, assets::knob_14_pngSize},
      	{assets::knob_15_png, assets::knob_15_pngSize},
     	{assets::knob_16_png, assets::knob_16_pngSize},
      	{assets::knob_17_png, assets::knob_17_pngSize},
     	{assets::knob_18_png, assets::knob_18_pngSize},
      	{assets::knob_19_png, assets::knob_19_pngSize},
     	{assets::knob_20_png, assets::knob_20_pngSize},
      	{assets::knob_21_png, assets::knob_21_pngSize},
     	{assets::knob_22_png, assets::knob_22_pngSize},
      	{assets::knob_23_png, assets::knob_23_pngSize},
     	{assets::knob_24_png, assets::knob_24_pngSize},
      	{assets::knob_25_png, assets::knob_25_pngSize},
     	{assets::knob_26_png, assets::knob_26_pngSize},
      	{assets::knob_27_png, assets::knob_27_pngSize},
     	{assets::knob_28_png, assets::knob_28_pngSize},
      	{assets::knob_29_png, assets::knob_29_pngSize},
     	{assets::knob_30_png, assets::knob_30_pngSize},
      	{assets::knob_31_png, assets::knob_31_pngSize},
     	{assets::knob_32_png, assets::knob_32_pngSize},
      	{assets::knob_33_png, assets::knob_33_pngSize},
     	{assets::knob_34_png, assets::knob_34_pngSize},
      	{assets::knob_35_png, assets::knob_35_pngSize},
     	{assets::knob_36_png, assets::knob_36_pngSize},
      	{assets::knob_37_png, assets::knob_37_pngSize},
     	{assets::knob_38_png, assets::knob_38_pngSize},
      	{assets::knob_39_png, assets::knob_39_pngSize},
     	{assets::knob_40_png, assets::knob_40_pngSize},
      	{assets::knob_41_png, assets::knob_41_pngSize},
     	{assets::knob_42_png, assets::knob_42_pngSize},
      	{assets::knob_43_png, assets::knob_43_pngSize},
     	{assets::knob_44_png, assets::knob_44_pngSize},
      	{assets::knob_45_png, assets::knob_45_pngSize},
     	{assets::knob_46_png, assets::knob_46_pngSize},
      	{assets::knob_47_png, assets::knob_47_pngSize},
     	{assets::knob_48_png, assets::knob_48_pngSize},
      	{assets::knob_49_png, assets::knob_49_pngSize},
     	{assets::knob_50_png, assets::knob_50_pngSize},
      	{assets::knob_51_png, assets::knob_51_pngSize},
     	{assets::knob_52_png, assets::knob_52_pngSize},
      	{assets::knob_53_png, assets::knob_53_pngSize},
     	{assets::knob_54_png, assets::knob_54_pngSize},
      	{assets::knob_55_png, assets::knob_55_pngSize},
     	{assets::knob_56_png, assets::knob_56_pngSize},
      	{assets::knob_57_png, assets::knob_57_pngSize},
     	{assets::knob_58_png, assets::knob_58_pngSize},
      	{assets::knob_59_png, assets::knob_59_pngSize},
     	{assets::knob_60_png, assets::knob_60_pngSize},
      	{assets::knob_61_png, assets::knob_61_pngSize}
    }};

    std::array<juce::Image, 61> knob_imgs;

    // juce::Slider drive_sl;
    juce::Slider tone_sl;
    juce::Slider output_sl;
    // juce::ToggleButton bypass_btn;

    std::unique_ptr<SliderAttachment> driveAttachment;
    juce::AudioProcessorValueTreeState& valueTreeState;

    OtherLookAndFeel other;
    juce::Slider drive_sl;
    // juce::Slider tone_sl;
    // juce::Slider output_sl;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (DistortionAudioProcessorEditor)
};



// class MySlider : public juce::Slider
// {
// public:
//     MySlider() { setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag); }

// private:
// };
