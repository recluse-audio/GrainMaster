#include "PluginEditor.h"
#include "Util/Version.h"

//==============================================================================
GrainMasterEditor::GrainMasterEditor(GrainMasterProcessor& p)
    : AudioProcessorEditor(&p)
    , mProcessor(p)
{
    mVersionLabel = std::make_unique<juce::Label>("version", "v" BUILD_VERSION_STRING);
    mVersionLabel->setFont(juce::Font(10.0f));
    addAndMakeVisible(mVersionLabel.get());

    mShiftRatioSlider = std::make_unique<juce::Slider>(juce::Slider::Rotary, juce::Slider::TextBoxBelow);
    addAndMakeVisible(mShiftRatioSlider.get());

    mShiftRatioLabel = std::make_unique<juce::Label>("shift_ratio_label", "Shift Ratio");
    mShiftRatioLabel->setJustificationType(juce::Justification::centred);
    addAndMakeVisible(mShiftRatioLabel.get());

    mThresholdSlider = std::make_unique<juce::Slider>(juce::Slider::Rotary, juce::Slider::TextBoxBelow);
    addAndMakeVisible(mThresholdSlider.get());

    mThresholdLabel = std::make_unique<juce::Label>("threshold_label", "Pitch Threshold");
    mThresholdLabel->setJustificationType(juce::Justification::centred);
    addAndMakeVisible(mThresholdLabel.get());

    if (auto* shifter = mProcessor.getGrainShifter())
    {
        mShiftRatioAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
            shifter->getAPVTS(), "shift_ratio", *mShiftRatioSlider);

        mThresholdAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
            shifter->getAPVTS(), "pitch_threshold", *mThresholdSlider);
    }

    startTimerHz(30);

    setSize(500, 320);
}

GrainMasterEditor::~GrainMasterEditor()
{
    stopTimer();
}

//==============================================================================
void GrainMasterEditor::paint(juce::Graphics& g)
{
    g.fillAll(juce::Colour(0xff202020));

    g.setColour(juce::Colours::white);
    g.setFont(juce::Font(24.0f, juce::Font::bold));
    g.drawText("GrainMaster", getLocalBounds().removeFromTop(60), juce::Justification::centred);
}

void GrainMasterEditor::resized()
{
    auto bounds = getLocalBounds();

    mVersionLabel->setBounds(10, getHeight() - 20, 100, 12);

    auto content = bounds.reduced(20).withTrimmedTop(60);

    const int halfW = content.getWidth() / 2;
    auto leftCol  = content.removeFromLeft(halfW);
    auto rightCol = content;

    mShiftRatioLabel->setBounds(leftCol.removeFromTop(24));
    mShiftRatioSlider->setBounds(leftCol.withSizeKeepingCentre(140, 160));

    mThresholdLabel->setBounds(rightCol.removeFromTop(24));
    mThresholdSlider->setBounds(rightCol.withSizeKeepingCentre(140, 160));
}

void GrainMasterEditor::timerCallback()
{
}
