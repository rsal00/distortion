#include "afdistort/PluginProcessor.h"
#include "juce_graphics/juce_graphics.h"
#include "afdistort/PluginEditor.h"

//==============================================================================
DistortionAudioProcessorEditor::DistortionAudioProcessorEditor (DistortionAudioProcessor& p, juce::AudioProcessorValueTreeState& vts)
    : AudioProcessorEditor (&p), processorRef (p), valueTreeState(vts)
{
    juce::ignoreUnused (processorRef);

    background.setImage(bg_img);
    drive_lb.setImage(drive_lb_img);
    tone_lb.setImage(tone_lb_img);
    output_lb.setImage(output_lb_img);

    bypass_btn.setImages(false, true, true,
    	bypass_npressed_img, 1.0f, juce::Colours::transparentBlack,
     	bypass_npressed_img, 1.0f, juce::Colours::transparentBlack,
      	bypass_pressed_img, 1.0f, juce::Colours::transparentBlack
    );
    bypass_btn.setClickingTogglesState(true);


    size_t i = 0;
    for (const auto& asset : knobAssets)
    {
    	juce::Image k = juce::ImageCache::getFromMemory(
     		asset.data, asset.size
     	);
     	knob_imgs[i] = k;
      	i++;
    }
    klf.setImages(&knob_imgs);


    // Drive slider
    drive_sl.setSliderStyle(juce::Slider::SliderStyle::RotaryHorizontalVerticalDrag);
    drive_sl.setTextBoxStyle(juce::Slider::NoTextBox, true, 100, 25);
    drive_sl.setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(92, 22, 22));
    drive_sl.setColour(juce::Slider::rotarySliderFillColourId, juce::Colour(224, 0, 0));
    drive_sl.setColour(juce::Slider::thumbColourId, juce::Colour(224, 0, 0));
    drive_sl.setPopupDisplayEnabled(true, false, this);
    drive_sl.setRange(0.0, 30.0, 0.5);
    drive_sl.setName("Drive level");
    drive_sl.setTextValueSuffix(" dB");
    drive_sl.setLookAndFeel(&klf);

    // driveAttachment.reset(new SliderAttachment{valueTreeState, "drive", drive_sl});

    // Tone slider
    tone_sl.setSliderStyle(juce::Slider::SliderStyle::RotaryHorizontalVerticalDrag);
    tone_sl.setTextBoxStyle(juce::Slider::NoTextBox, true, 100, 25);
    tone_sl.setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(92, 22, 22));
    tone_sl.setColour(juce::Slider::rotarySliderFillColourId, juce::Colour(224, 0, 0));
    tone_sl.setColour(juce::Slider::thumbColourId, juce::Colour(224, 0, 0));
    tone_sl.setPopupDisplayEnabled(true, false, this);
    tone_sl.setRange(20.0, 20000.0, 2);
    tone_sl.setName("Tone level");
    tone_sl.setTextValueSuffix(" Hz");
    tone_sl.setLookAndFeel(&klf);

    // Output slider
    output_sl.setSliderStyle(juce::Slider::SliderStyle::RotaryHorizontalVerticalDrag);
    output_sl.setTextBoxStyle(juce::Slider::NoTextBox, true, 100, 25);
    output_sl.setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(92, 22, 22));
    output_sl.setColour(juce::Slider::rotarySliderFillColourId, juce::Colour(224, 0, 0));
    output_sl.setColour(juce::Slider::thumbColourId, juce::Colour(224, 0, 0));
    output_sl.setPopupDisplayEnabled(true, false, this);
    output_sl.setRange(-20.0, 20.0, 0.5);
    output_sl.setValue(-2.0);
    output_sl.setName("Output level");
    output_sl.setTextValueSuffix(" dB");
    output_sl.setLookAndFeel(&klf);

    // Bypass button
    bypass_btn.setColour(juce::ToggleButton::tickColourId, juce::Colour(255, 255, 255));

    // Visualizer
    processorRef.signalView.setColours(juce::Colour(153, 0, 0), juce::Colour(92, 22, 22));

    addAndMakeVisible(background);
    addAndMakeVisible(bypass_btn);
    addAndMakeVisible(processorRef.signalView);

    // Make sliders visible
    addAndMakeVisible(drive_sl);
    addAndMakeVisible(tone_sl);
    addAndMakeVisible(output_sl);

    // Make label images visible
    addAndMakeVisible(drive_lb);
    addAndMakeVisible(tone_lb);
    addAndMakeVisible(output_lb);

    addAndMakeVisible(bypass_btn);

    // Make sure that before the constructor has finished, you've set the
    // editor's size to whatever you need it to be.
    setSize(540, 270);
}

DistortionAudioProcessorEditor::~DistortionAudioProcessorEditor()
{
	drive_sl.setLookAndFeel(nullptr);
}

//==============================================================================
void DistortionAudioProcessorEditor::paint (juce::Graphics& g)
{
    // other.drawRotarySlider(g, getWidth() / 2, 5, 120, 90, 10, 20, 20, drive_sl);
}

void DistortionAudioProcessorEditor::resized()
{
    // This is generally where you'll want to lay out the positions of any
    // subcomponents in your editor..
    const auto bounds = getLocalBounds();
    background.setBounds(bounds);

    processorRef.signalView.setBounds({10, 10, 270, 210});

    // bypass_btn.setBounds({500, 200, 120, 90});

    drive_sl.setBounds({getWidth() / 2, 5, 120, 90});
    tone_sl.setBounds({getWidth() - 130, 5, 120, 90});
    output_sl.setBounds({getWidth() - 200, getHeight() - 130, 120, 90});

    drive_lb.setBounds({getWidth() / 2 + 10, 90, 100, 25});
    tone_lb.setBounds({getWidth() - 120, 90, 100, 25});
    output_lb.setBounds({getWidth() - 190, getHeight() - 45, 100, 25});

    bypass_btn.setBounds({480, 220, 50, 50});
}


void KnobLookAndFeel::setImages(const std::array<juce::Image, 61>* imgs) { images = imgs; }

void KnobLookAndFeel::drawRotarySlider(juce::Graphics& g, int x, int y, int width, int height,
                        float sliderPos, float rotaryStartAngle, float rotaryEndAngle,
                        juce::Slider& slider)
{
    if (images == nullptr || images->empty()) return;

    const int frameCount = static_cast<int>(images->size());
    const int frame = juce::jlimit(0, frameCount - 1,
                                    juce::roundToInt(sliderPos * (frameCount - 1)));

    const auto& img = (*images)[frame];
    if (!img.isValid()) return;

    auto bounds = juce::Rectangle<int>(x, y, width, height).toFloat();
    g.drawImage(img, bounds, juce::RectanglePlacement::centred);
}
