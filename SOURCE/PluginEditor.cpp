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

    mPitchWindowSizeBox = std::make_unique<juce::ComboBox>("pitch_window_size_box");
    addAndMakeVisible(mPitchWindowSizeBox.get());

    mPitchWindowSizeLabel = std::make_unique<juce::Label>("pitch_window_size_label", "Pitch Window Size");
    mPitchWindowSizeLabel->setJustificationType(juce::Justification::centred);
    addAndMakeVisible(mPitchWindowSizeLabel.get());

    mPitchHopSizeBox = std::make_unique<juce::ComboBox>("pitch_hop_size_box");
    addAndMakeVisible(mPitchHopSizeBox.get());

    mPitchHopSizeLabel = std::make_unique<juce::Label>("pitch_hop_size_label", "Pitch Hop Size");
    mPitchHopSizeLabel->setJustificationType(juce::Justification::centred);
    addAndMakeVisible(mPitchHopSizeLabel.get());

    auto populateChoices = [](juce::ComboBox& box, juce::AudioProcessorValueTreeState& apvts, const juce::String& paramID)
    {
        if (auto* choiceParam = dynamic_cast<juce::AudioParameterChoice*>(apvts.getParameter(paramID)))
            box.addItemList(choiceParam->choices, 1);
    };

    if (auto* shifter = mProcessor.getGrainShifter())
    {
        auto& childApvts = shifter->getAPVTS();

        populateChoices(*mPitchWindowSizeBox, childApvts, "pitch_window_size");
        populateChoices(*mPitchHopSizeBox,    childApvts, "pitch_hop_size");

        mShiftRatioAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
            childApvts, "shift_ratio", *mShiftRatioSlider);

        mThresholdAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
            childApvts, "pitch_threshold", *mThresholdSlider);

        mPitchWindowSizeAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment>(
            childApvts, "pitch_window_size", *mPitchWindowSizeBox);

        mPitchHopSizeAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment>(
            childApvts, "pitch_hop_size", *mPitchHopSizeBox);
    }

    startTimerHz(30);

    setSize(560, 420);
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

    auto content = bounds.reduced(20).withTrimmedTop(60).withTrimmedBottom(24);

    const int rowHeight = content.getHeight() / 2;
    auto topRow    = content.removeFromTop(rowHeight);
    auto bottomRow = content;

    auto layoutSliderCell = [](juce::Rectangle<int> cell, juce::Label& label, juce::Slider& slider)
    {
        label.setBounds(cell.removeFromTop(22));
        slider.setBounds(cell.withSizeKeepingCentre(140, cell.getHeight()));
    };

    auto layoutComboCell = [](juce::Rectangle<int> cell, juce::Label& label, juce::ComboBox& combo)
    {
        const int comboW = 160;
        const int comboH = 28;
        const int labelH = 20;
        const int blockH = labelH + 4 + comboH;
        auto block = cell.withSizeKeepingCentre(comboW, blockH);
        label.setBounds(block.removeFromTop(labelH));
        block.removeFromTop(4);
        combo.setBounds(block.removeFromTop(comboH));
    };

    const int halfW = topRow.getWidth() / 2;
    layoutSliderCell(topRow.removeFromLeft(halfW), *mShiftRatioLabel, *mShiftRatioSlider);
    layoutSliderCell(topRow,                       *mThresholdLabel,  *mThresholdSlider);

    const int halfW2 = bottomRow.getWidth() / 2;
    layoutComboCell(bottomRow.removeFromLeft(halfW2), *mPitchWindowSizeLabel, *mPitchWindowSizeBox);
    layoutComboCell(bottomRow,                         *mPitchHopSizeLabel,    *mPitchHopSizeBox);
}

void GrainMasterEditor::timerCallback()
{
}
