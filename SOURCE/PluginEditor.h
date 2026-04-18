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

    // Timer callback for updating the UI
    void timerCallback() override;

private:
    GrainMasterProcessor& mProcessor;

    // UI Components
    std::unique_ptr<juce::Label> mVersionLabel;
    std::unique_ptr<juce::Slider> mGainSlider;
    std::unique_ptr<juce::Label> mGainLabel;

    // Parameter attachments
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> mGainAttachment;

    //==============================================================================
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(GrainMasterEditor)
};
