#pragma once

#include <charconv>
#include <limits>
#include <random>
#include <stdexcept>
#include <string>
#include <vector>

struct Group {
    int count;
    int sides;
    int modifier = 0;
};

using Specification = std::vector<Group>;

inline void validate(const Specification& groups) {
    if (groups.empty()) throw std::invalid_argument("Empty specification");
    long long low = 0, high = 0;
    for (const Group& g : groups) {
        if (g.count <= 0 || g.sides <= 0)
            throw std::invalid_argument("Count and sides must be positive");
        low += static_cast<long long>(g.count) + g.modifier;
        high += static_cast<long long>(g.count) * g.sides + g.modifier;
        if (low < std::numeric_limits<int>::min() || high > std::numeric_limits<int>::max())
            throw std::overflow_error("Possible subtotal outside int range");
    }
}

inline Specification parseDice(const std::string& text) {
    const char* p = text.data();
    const char* end = p + text.size();
    auto number = [&]() {
        int value;
        auto result = std::from_chars(p, end, value);
        if (result.ec != std::errc{})
            throw std::invalid_argument("Expected an integer in int range");
        p = result.ptr;
        return value;
    };

    Specification groups;
    while (true) {
        Group g{number(), 0};
        if (p == end || *p != 'd') throw std::invalid_argument("Expected d");
        ++p;
        g.sides = number();
        if (p != end && (*p == '+' || *p == '-')) {
            if (*p == '+') {
                ++p;
                if (p != end && *p == '-') throw std::invalid_argument("Double sign");
            }
            g.modifier = number();
        }
        groups.push_back(g);
        if (p == end) break;
        if (*p != ',') throw std::invalid_argument("Expected comma");
        ++p;
    }
    validate(groups);
    return groups;
}

inline std::string formatDice(const Specification& groups) {
    validate(groups);
    std::string result;
    for (const Group& g : groups) {
        if (!result.empty()) result += ',';
        result += std::to_string(g.count) + "d" + std::to_string(g.sides);
        if (g.modifier > 0) result += '+';
        if (g.modifier != 0) result += std::to_string(g.modifier);
    }
    return result;
}

inline int dice(const Specification& groups, std::mt19937& rng) {
    validate(groups);
    long long total = 0;
    for (const Group& g : groups) {
        std::uniform_int_distribution<int> roll(1, g.sides);
        for (int i = 0; i < g.count; ++i) total += roll(rng);
        total += g.modifier;
    }
    return static_cast<int>(total);
}

inline int dice(const Specification& groups) {
    static std::mt19937 rng(std::random_device{}());
    return dice(groups, rng);
}

inline int dice(const std::string& text) {
    return dice(parseDice(text));
}
