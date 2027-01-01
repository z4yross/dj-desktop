#pragma once
#include "infrastructure/opendeezer/Protocol.h"

#include <juce_core/juce_core.h>

namespace dj::app
{
// Address and integration token of the local OpenDeezer. Message thread only.
// A null file disables persistence, as in isolated tests. The token is never logged.
class OpenDeezerSettings final
{
  public:
    explicit OpenDeezerSettings(const juce::File &target) : file(target) {}
    static auto location() -> juce::File;
    [[nodiscard]] auto load() const -> opendeezer::Connection;
    // Expects a normalized address and a valid or empty token.
    [[nodiscard]] auto save(const opendeezer::Connection &connection) const -> bool;

  private:
    juce::File file;
};
} // namespace dj::app
