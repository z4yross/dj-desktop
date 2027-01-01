#include "infrastructure/opendeezer/Json.h"

#include <cmath>
#include <cstdint>

namespace dj::opendeezer::json
{
namespace
{
void appendUtf8(std::string &out, std::uint32_t code)
{
    const auto put = [&out](std::uint32_t byte) { out += static_cast<char>(byte); };
    if (code < 0x80)
        return put(code);
    if (code < 0x800)
    {
        put(0xC0 | (code >> 6));
        return put(0x80 | (code & 0x3F));
    }
    if (code < 0x10000)
    {
        put(0xE0 | (code >> 12));
        put(0x80 | ((code >> 6) & 0x3F));
        return put(0x80 | (code & 0x3F));
    }
    put(0xF0 | (code >> 18));
    put(0x80 | ((code >> 12) & 0x3F));
    put(0x80 | ((code >> 6) & 0x3F));
    put(0x80 | (code & 0x3F));
}

class Reader
{
  public:
    explicit Reader(std::string_view source) : text(source) {}

    auto document() -> std::optional<Value>
    {
        Value root;
        if (!value(root, 0))
            return {};
        skipSpace();
        if (at != text.size())
            return {};
        return root;
    }

  private:
    [[nodiscard]] auto peek() const -> char { return at < text.size() ? text[at] : '\0'; }

    void skipSpace()
    {
        while (at < text.size() &&
               (text[at] == ' ' || text[at] == '\t' || text[at] == '\n' || text[at] == '\r'))
            ++at;
    }

    auto literal(std::string_view word) -> bool
    {
        if (text.substr(at, word.size()) != word)
            return false;
        at += word.size();
        return true;
    }

    auto value(Value &out, int depth) -> bool
    {
        skipSpace();
        switch (peek())
        {
        case '{':
            return depth < kMaxDepth && object(out, depth + 1);
        case '[':
            return depth < kMaxDepth && array(out, depth + 1);
        case '"':
            out.kind = Value::Kind::string;
            return string(out.string);
        case 't':
            out.kind = Value::Kind::boolean;
            out.boolean = true;
            return literal("true");
        case 'f':
            out.kind = Value::Kind::boolean;
            return literal("false");
        case 'n':
            return literal("null");
        default:
            out.kind = Value::Kind::number;
            return number(out.number);
        }
    }

    auto object(Value &out, int depth) -> bool
    {
        out.kind = Value::Kind::object;
        ++at;
        skipSpace();
        if (peek() == '}')
            return ++at, true;
        for (;;)
        {
            skipSpace();
            std::string name;
            if (peek() != '"' || !string(name))
                return false;
            skipSpace();
            if (peek() != ':')
                return false;
            ++at;
            Value member;
            if (!value(member, depth))
                return false;
            out.names.push_back(std::move(name));
            out.items.push_back(std::move(member));
            skipSpace();
            if (peek() == '}')
                return ++at, true;
            if (peek() != ',')
                return false;
            ++at;
        }
    }

    auto array(Value &out, int depth) -> bool
    {
        out.kind = Value::Kind::array;
        ++at;
        skipSpace();
        if (peek() == ']')
            return ++at, true;
        for (;;)
        {
            Value element;
            if (!value(element, depth))
                return false;
            out.items.push_back(std::move(element));
            skipSpace();
            if (peek() == ']')
                return ++at, true;
            if (peek() != ',')
                return false;
            ++at;
        }
    }

    auto hex4(std::uint32_t &code) -> bool
    {
        if (text.size() - at < 4)
            return false;
        code = 0;
        for (int i = 0; i < 4; ++i)
        {
            const auto c = text[at++];
            const auto digit = c >= '0' && c <= '9'   ? c - '0'
                               : c >= 'a' && c <= 'f' ? c - 'a' + 10
                               : c >= 'A' && c <= 'F' ? c - 'A' + 10
                                                      : -1;
            if (digit < 0)
                return false;
            code = code * 16 + static_cast<std::uint32_t>(digit);
        }
        return true;
    }

    auto unicodeEscape(std::string &out) -> bool
    {
        std::uint32_t code{};
        if (!hex4(code))
            return false;
        if (code >= 0xDC00 && code <= 0xDFFF)
            return false;
        if (code >= 0xD800 && code <= 0xDBFF)
        {
            std::uint32_t low{};
            if (!literal("\\u") || !hex4(low) || low < 0xDC00 || low > 0xDFFF)
                return false;
            code = 0x10000 + ((code - 0xD800) << 10) + (low - 0xDC00);
        }
        appendUtf8(out, code);
        return true;
    }

    auto escape(std::string &out) -> bool
    {
        if (at >= text.size())
            return false;
        const auto c = text[at++];
        if (c == 'u')
            return unicodeEscape(out);
        constexpr std::string_view kNames = "\"\\/bfnrt";
        constexpr std::string_view kValues = "\"\\/\b\f\n\r\t";
        const auto index = kNames.find(c);
        if (index == std::string_view::npos)
            return false;
        out += kValues[index];
        return true;
    }

    auto string(std::string &out) -> bool
    {
        ++at;
        while (at < text.size())
        {
            const auto c = text[at++];
            if (c == '"')
                return true;
            if (static_cast<unsigned char>(c) < 0x20)
                return false;
            if (c != '\\')
                out += c;
            else if (!escape(out))
                return false;
        }
        return false;
    }

    auto digits(double &total) -> int
    {
        int read = 0;
        for (; peek() >= '0' && peek() <= '9'; ++at, ++read)
            total = total * 10.0 + (text[at] - '0');
        return read;
    }

    auto number(double &out) -> bool
    {
        const bool negative = peek() == '-';
        if (negative)
            ++at;
        double whole{};
        const auto first = peek();
        const auto wholeDigits = digits(whole);
        if (wholeDigits == 0 || (first == '0' && wholeDigits > 1))
            return false;
        int exponent = 0;
        if (peek() == '.')
        {
            ++at;
            const auto fraction = digits(whole);
            if (fraction == 0)
                return false;
            exponent = -fraction;
        }
        if (peek() == 'e' || peek() == 'E')
        {
            ++at;
            const bool down = peek() == '-';
            if (down || peek() == '+')
                ++at;
            double power{};
            if (digits(power) == 0 || power > 400)
                return false;
            exponent += down ? -static_cast<int>(power) : static_cast<int>(power);
        }
        out = (negative ? -whole : whole) * std::pow(10.0, exponent);
        return std::isfinite(out);
    }

    std::string_view text;
    std::size_t at{};
};

const std::vector<Value> kNoItems{};
} // namespace

auto validUtf8(std::string_view text) -> bool
{
    std::size_t i = 0;
    while (i < text.size())
    {
        const auto lead = static_cast<unsigned char>(text[i]);
        const std::size_t extra = lead < 0x80   ? 0
                                  : lead < 0xC2 ? 9
                                  : lead < 0xE0 ? 1
                                  : lead < 0xF0 ? 2
                                  : lead < 0xF5 ? 3
                                                : 9;
        if (extra > 3 || text.size() - i <= extra)
            return false;
        std::uint32_t code = extra == 0 ? lead : lead & (0x3FU >> extra);
        for (std::size_t k = 1; k <= extra; ++k)
        {
            const auto next = static_cast<unsigned char>(text[i + k]);
            if ((next & 0xC0) != 0x80)
                return false;
            code = (code << 6) | (next & 0x3FU);
        }
        const bool overlong = (extra == 2 && code < 0x800) || (extra == 3 && code < 0x10000);
        if (overlong || code > 0x10FFFF || (code >= 0xD800 && code <= 0xDFFF))
            return false;
        i += extra + 1;
    }
    return true;
}

auto parse(std::string_view text) -> std::optional<Value>
{
    if (text.size() > kMaxBytes || !validUtf8(text))
        return {};
    return Reader{text}.document();
}

auto Value::find(std::string_view name) const -> const Value *
{
    if (kind != Kind::object)
        return nullptr;
    for (std::size_t i = 0; i < names.size(); ++i)
        if (names[i] == name)
            return &items[i];
    return nullptr;
}

auto Value::text(std::string_view name) const -> std::string
{
    const auto *member = find(name);
    return member && member->kind == Kind::string ? member->string : std::string{};
}

auto Value::flag(std::string_view name) const -> bool
{
    const auto *member = find(name);
    return member && member->kind == Kind::boolean && member->boolean;
}

auto Value::count(std::string_view name) const -> std::optional<double>
{
    const auto *member = find(name);
    if (!member || member->kind != Kind::number)
        return {};
    return member->number;
}

auto Value::list(std::string_view name) const -> const std::vector<Value> &
{
    const auto *member = find(name);
    return member && member->kind == Kind::array ? member->items : kNoItems;
}
} // namespace dj::opendeezer::json
