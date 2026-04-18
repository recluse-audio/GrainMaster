#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================
GrainMasterProcessor::GrainMasterProcessor()
    : AudioProcessor(_getBusesProperties())
    , apvts(*this, nullptr, "Parameters", _createParameterLayout())
{
    _initParameterListeners();
}

GrainMasterProcessor::~GrainMasterProcessor()
{
}

//==============================================================================
const juce::String GrainMasterProcessor::getName() const
{
    return JucePlugin_Name;
}

bool GrainMasterProcessor::acceptsMidi() const
{
   #if JucePlugin_WantsMidiInput
    return true;
   #else
    return false;
   #endif
}

bool GrainMasterProcessor::producesMidi() const
{
   #if JucePlugin_ProducesMidiOutput
    return true;
   #else
    return false;
   #endif
}

bool GrainMasterProcessor::isMidiEffect() const
{
   #if JucePlugin_IsMidiEffect
    return true;
   #else
    return false;
   #endif
}

double GrainMasterProcessor::getTailLengthSeconds() const
{
    return 0.0;
}

int GrainMasterProcessor::getNumPrograms()
{
    return 1;
}

int GrainMasterProcessor::getCurrentProgram()
{
    return 0;
}

void GrainMasterProcessor::setCurrentProgram(int index)
{
    juce::ignoreUnused(index);
}

const juce::String GrainMasterProcessor::getProgramName(int index)
{
    juce::ignoreUnused(index);
    return {};
}

void GrainMasterProcessor::changeProgramName(int index, const juce::String& newName)
{
    juce::ignoreUnused(index, newName);
}

//==============================================================================
void GrainMasterProcessor::prepareToPlay(double sampleRate, int samplesPerBlock)
{
    juce::ignoreUnused(sampleRate, samplesPerBlock);
    // Initialize your audio processing components here
}

void GrainMasterProcessor::releaseResources()
{
    // Release any resources when playback stops
}

bool GrainMasterProcessor::isBusesLayoutSupported(const BusesLayout& layouts) const
{
    // Only support stereo for now
    if (layouts.getMainOutputChannelSet() != juce::AudioChannelSet::stereo())
        return false;

    if (layouts.getMainInputChannelSet() != juce::AudioChannelSet::stereo())
        return false;

    return true;
}

void GrainMasterProcessor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages)
{
    juce::ignoreUnused(midiMessages);
    juce::ScopedNoDenormals noDenormals;

    auto totalNumInputChannels  = getTotalNumInputChannels();
    auto totalNumOutputChannels = getTotalNumOutputChannels();

    // Clear any output channels that don't contain input data
    for (auto i = totalNumInputChannels; i < totalNumOutputChannels; ++i)
        buffer.clear(i, 0, buffer.getNumSamples());

    // Your audio processing code here
}

//==============================================================================
bool GrainMasterProcessor::hasEditor() const
{
    return true;
}

juce::AudioProcessorEditor* GrainMasterProcessor::createEditor()
{
    return new GrainMasterEditor(*this);
}

//==============================================================================
void GrainMasterProcessor::getStateInformation(juce::MemoryBlock& destData)
{
    // Save parameters to XML
    auto state = apvts.copyState();
    std::unique_ptr<juce::XmlElement> xml(state.createXml());
    copyXmlToBinary(*xml, destData);
}

void GrainMasterProcessor::setStateInformation(const void* data, int sizeInBytes)
{
    // Restore parameters from XML
    std::unique_ptr<juce::XmlElement> xmlState(getXmlFromBinary(data, sizeInBytes));

    if (xmlState.get() != nullptr)
        if (xmlState->hasTagName(apvts.state.getType()))
            apvts.replaceState(juce::ValueTree::fromXml(*xmlState));
}

//==============================================================================
void GrainMasterProcessor::parameterChanged(const juce::String& parameterID, float newValue)
{
    juce::ignoreUnused(parameterID, newValue);
    // Handle parameter changes here
}

//==============================================================================
juce::AudioProcessorValueTreeState::ParameterLayout GrainMasterProcessor::_createParameterLayout()
{
    juce::AudioProcessorValueTreeState::ParameterLayout layout;

    // Example parameter - add your own here
    layout.add(std::make_unique<juce::AudioParameterFloat>(
        "gain",           // Parameter ID
        "Gain",           // Parameter name
        juce::NormalisableRange<float>(0.0f, 1.0f, 0.01f),
        0.5f));           // Default value

    return layout;
}

void GrainMasterProcessor::_initParameterListeners()
{
    // Register parameter listeners
    apvts.addParameterListener("gain", this);
}

juce::AudioProcessor::BusesProperties GrainMasterProcessor::_getBusesProperties()
{
    return BusesProperties()
        .withInput("Input", juce::AudioChannelSet::stereo(), true)
        .withOutput("Output", juce::AudioChannelSet::stereo(), true);
}

//==============================================================================
// This creates new instances of the plugin
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new GrainMasterProcessor();
}
