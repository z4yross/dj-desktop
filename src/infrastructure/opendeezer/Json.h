#pragma once
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace dj::opendeezer::json
{
// A parsed document. Object members keep their order in names and items.
struct Value
{
    enum class Kind
    {
        null,
        boolean,
        number,
        string,
        array,
        object
    };
    Kind kind{Kind::null};
    bool boolean{};
    double number{};
    std::string string;
    std::vector<Value> items;
    std::vector<std::string> names;

    [[nodiscard]] auto find(std::string_view name) const -> const Value *;
    [[nodiscard]] auto text(std::string_view name) const -> std::string;
    [[nodiscard]] auto flag(std::string_view name) const -> bool;
    [[nodiscard]] auto count(std::string_view name) const -> std::optional<double>;
    [[nodiscard]] auto list(std::string_view name) const -> const std::vector<Value> &;
};

inline constexpr std::size_t kMaxBytes = 4U * 1024U * 1024U;
inline constexpr int kMaxDepth = 12;

[[nodiscard]] auto validUtf8(std::string_view text) -> bool;
// Strict RFC 8259 reader for replies of a local service. Rejects oversized or deeply nested
// input, invalid UTF-8 and anything after the document.
[[nodiscard]] auto parse(std::string_view text) -> std::optional<Value>;
} // namespace dj::opendeezer::json
