#pragma once

#include "PluginProcessor.h"

class GrainMasterEditor : public juce::AudioProcessorEditor
                            , public juce::Timer
{
public:
    explicit GrainMasterEditor(GrainMasterProcessor&);
    ~GrainMasterEditor() override;

    //==============================================================================
    void paint(juce::Graphics&) override;
    void resized() override;

    void timerCallback() override;

private:
    GrainMasterProcessor& mProcessor;

    std::unique_ptr<juce::Label>  mVersionLabel;

    std::unique_ptr<juce::Slider> mShiftRatioSlider;
    std::unique_ptr<juce::Label>  mShiftRatioLabel;

    std::unique_ptr<juce::Slider> mThresholdSlider;
    std::unique_ptr<juce::Label>  mThresholdLabel;

    std::unique_ptr<juce::ComboBox> mPitchWindowSizeBox;
    std::unique_ptr<juce::Label>    mPitchWindowSizeLabel;

    std::unique_ptr<juce::ComboBox> mPitchHopSizeBox;
    std::unique_ptr<juce::Label>    mPitchHopSizeLabel;

    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>   mShiftRatioAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>   mThresholdAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> mPitchWindowSizeAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> mPitchHopSizeAttachment;

    //==============================================================================
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(GrainMasterEditor)
};
