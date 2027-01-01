#pragma once
#include "infrastructure/opendeezer/Protocol.h"

#include <juce_core/juce_core.h>

namespace dj::app
{
// What went wrong and what the user can do about it.
[[nodiscard]] auto openDeezerIssue(opendeezer::Failure failure) -> juce::String;
} // namespace dj::app
