#pragma once

#include "PluginProcessor.h"
#include "BinaryData.h"
#include "juce_graphics/juce_graphics.h"
#include "juce_gui_basics/juce_gui_basics.h"

typedef juce::AudioProcessorValueTreeState::SliderAttachment SliderAttachment;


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
