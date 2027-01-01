#pragma once
#include "infrastructure/opendeezer/Client.h"

namespace dj::app
{
// HTTP adapter over JUCE's native stream. Blocking: call it from a worker thread only.
class OpenDeezerHttp final : public opendeezer::Transport
{
  public:
    auto get(const std::string &url, const std::string &token, std::stop_token stop,
             const Sink &sink = {}) -> opendeezer::Exchange override;
};
} // namespace dj::app
