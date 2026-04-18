#include <catch2/catch_test_macros.hpp>

#include "PluginProcessor.h"

TEST_CASE("GrainMasterProcessor reports its plugin name", "[plugin]")
{
    GrainMasterProcessor processor;
    REQUIRE(processor.getName() == juce::String("GrainMaster"));
}
