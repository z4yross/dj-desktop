#include "app/OpenDeezerHttp.h"

#include "infrastructure/opendeezer/Json.h"

#include <juce_core/juce_core.h>

#include <vector>

namespace dj::app
{
namespace
{
constexpr int kTimeoutMs = 8000;
constexpr int kChunkBytes = 64 * 1024;
constexpr auto kMaxBodyBytes = static_cast<std::int64_t>(opendeezer::json::kMaxBytes);

auto readHead(juce::WebInputStream &stream) -> opendeezer::Head
{
    opendeezer::Head head;
    head.status = stream.getStatusCode();
    const auto headers = stream.getResponseHeaders();
    head.format = headers["X-OpenDeezer-Format"].toStdString();
    head.preview = headers["X-OpenDeezer-Preview"].trim() == "1";
    head.length = stream.getTotalLength();
    return head;
}
} // namespace

auto OpenDeezerHttp::get(const std::string &url, const std::string &token, std::stop_token stop,
                         const Sink &sink) -> opendeezer::Exchange
{
    opendeezer::Exchange exchange;
    if (stop.stop_requested())
        return exchange;
    juce::WebInputStream stream{juce::URL{juce::String::fromUTF8(url.c_str())}, false};
    stream.withExtraHeaders("Authorization: Bearer " + juce::String::fromUTF8(token.c_str()))
        .withConnectionTimeout(kTimeoutMs)
        .withNumRedirectsToFollow(0);
    // Unblocks a pending connect or read when the owner cancels or shuts down.
    const std::stop_callback abort{stop, [&stream] { stream.cancel(); }};
    if (!stream.connect(nullptr) || stream.isError() || stop.stop_requested())
        return exchange;
    exchange.head = readHead(stream);
    const auto &head = exchange.head;
    const bool streaming = sink && (head.status == 200 || head.status == 206);
    if (streaming && !sink(head, {}))
        return exchange;
    std::vector<char> buffer(static_cast<std::size_t>(kChunkBytes));
    std::int64_t received{};
    for (;;)
    {
        const auto count = stream.read(buffer.data(), kChunkBytes);
        if (stop.stop_requested() || count < 0)
            return exchange;
        if (count == 0)
            break;
        const std::span<const char> chunk{buffer.data(), static_cast<std::size_t>(count)};
        received += count;
        if (streaming ? !sink(head, chunk) : received > kMaxBodyBytes)
            return exchange;
        if (!streaming)
            exchange.body.append(chunk.data(), chunk.size());
    }
    exchange.complete = head.length < 0 || received == head.length;
    return exchange;
}
} // namespace dj::app
