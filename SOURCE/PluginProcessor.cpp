#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================
GrainMasterProcessor::GrainMasterProcessor()
    : AudioProcessor(_getBusesProperties())
    , apvts(*this, nullptr, "Parameters", _createParameterLayout())
{
    _initParameterListeners();
    _buildGraph();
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
    mGraph.enableAllBuses();

    juce::AudioProcessor::BusesLayout layout;
    layout.inputBuses.add  (juce::AudioChannelSet::stereo());
    layout.outputBuses.add (juce::AudioChannelSet::stereo());
    mGraph.setBusesLayout (layout);

    mGraph.setPlayConfigDetails (2, 2, sampleRate, samplesPerBlock);
    mGraph.prepareToPlay (sampleRate, samplesPerBlock);
}

void GrainMasterProcessor::releaseResources()
{
    mGraph.releaseResources();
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
    juce::ScopedNoDenormals noDenormals;
    mGraph.processBlock (buffer, midiMessages);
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
    return layout;
}

void GrainMasterProcessor::_initParameterListeners()
{
}

GrainShifterProcessor* GrainMasterProcessor::getGrainShifter()
{
    if (auto* node = mGraph.getNodeForId (mGrainShifterNodeID))
        return dynamic_cast<GrainShifterProcessor*> (node->getProcessor());
    return nullptr;
}

juce::AudioProcessor::BusesProperties GrainMasterProcessor::_getBusesProperties()
{
    return BusesProperties()
        .withInput("Input", juce::AudioChannelSet::stereo(), true)
        .withOutput("Output", juce::AudioChannelSet::stereo(), true);
}

void GrainMasterProcessor::_buildGraph()
{
    mGraph.clear();

    mGraph.setBusesLayout ({ { juce::AudioChannelSet::stereo() },
                             { juce::AudioChannelSet::stereo() } });

    mAudioInputNodeID = mGraph.addNode (std::make_unique<juce::AudioProcessorGraph::AudioGraphIOProcessor> (
        juce::AudioProcessorGraph::AudioGraphIOProcessor::audioInputNode))->nodeID;

    mAudioOutputNodeID = mGraph.addNode (std::make_unique<juce::AudioProcessorGraph::AudioGraphIOProcessor> (
        juce::AudioProcessorGraph::AudioGraphIOProcessor::audioOutputNode))->nodeID;

    mGrainShifterNodeID = mGraph.addNode (std::make_unique<GrainShifterProcessor>())->nodeID;

    for (int ch = 0; ch < 2; ++ch)
    {
        mGraph.addConnection ({{ mAudioInputNodeID,    ch }, { mGrainShifterNodeID, ch }});
        mGraph.addConnection ({{ mGrainShifterNodeID,  ch }, { mAudioOutputNodeID,  ch }});
    }
}

//==============================================================================
// This creates new instances of the plugin
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new GrainMasterProcessor();
}
