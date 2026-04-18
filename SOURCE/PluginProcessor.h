#pragma once

#include "Util/Juce_Header.h"
#include "PROCESSORS/GRAIN/GrainShifterProcessor.h"

class GrainMasterProcessor : public juce::AudioProcessor
                               , public juce::AudioProcessorValueTreeState::Listener
{
public:
    GrainMasterProcessor();
    ~GrainMasterProcessor() override;

    //==============================================================================
    void prepareToPlay(double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;

    bool isBusesLayoutSupported(const BusesLayout& layouts) const override;

    void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    //==============================================================================
    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override;

    //==============================================================================
    const juce::String getName() const override;

    bool acceptsMidi() const override;
    bool producesMidi() const override;
    bool isMidiEffect() const override;
    double getTailLengthSeconds() const override;

    //==============================================================================
    int getNumPrograms() override;
    int getCurrentProgram() override;
    void setCurrentProgram(int index) override;
    const juce::String getProgramName(int index) override;
    void changeProgramName(int index, const juce::String& newName) override;

    //==============================================================================
    void getStateInformation(juce::MemoryBlock& destData) override;
    void setStateInformation(const void* data, int sizeInBytes) override;

    //==============================================================================
    juce::AudioProcessorValueTreeState& getAPVTS() { return apvts; }

    GrainShifterProcessor* getGrainShifter();

    // Parameter listener callback
    void parameterChanged(const juce::String& parameterID, float newValue) override;

private:
    //==============================================================================
    juce::AudioProcessorValueTreeState apvts;

    juce::AudioProcessorGraph        mGraph;
    juce::AudioProcessorGraph::NodeID mAudioInputNodeID;
    juce::AudioProcessorGraph::NodeID mAudioOutputNodeID;
    juce::AudioProcessorGraph::NodeID mGrainShifterNodeID;

    juce::AudioProcessorValueTreeState::ParameterLayout _createParameterLayout();
    void _initParameterListeners();
    juce::AudioProcessor::BusesProperties _getBusesProperties();
    void _buildGraph();

    //==============================================================================
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(GrainMasterProcessor)
};
