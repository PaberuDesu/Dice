#include "Dice.h"
#include <fstream>
#include <iomanip>
#include <iostream>

// Перебираем исходы только для шести небольших экспериментов.
void enumerate(int remaining, int sides, int sum, std::vector<int>& ways) {
    if (remaining == 0) {
        ++ways[sum];
        return;
    }
    for (int face = 1; face <= sides; ++face)
        enumerate(remaining - 1, sides, sum + face, ways);
}

void experiment() {
    constexpr int trials = 1000000;
    std::mt19937 rng(42);
    std::ofstream out("results.csv");
    out << "dice,sum,hits,trials,ways,outcomes\n";
    for (int sides : {6, 10}) {
        for (int count = 1; count <= 3; ++count) {
            Specification spec{{count, sides}};
            std::vector<int> hits(count * sides + 1), ways(count * sides + 1);
            for (int i = 0; i < trials; ++i) ++hits[dice(spec, rng)];

            enumerate(count, sides, 0, ways);
            int outcomes = 1;
            for (int i = 0; i < count; ++i) outcomes *= sides;
            std::cout << '\n' << formatDice(spec) << "   observed   exact\n";
            for (int sum = count; sum <= count * sides; ++sum) {
                out << formatDice(spec) << ',' << sum << ',' << hits[sum] << ','
                    << trials << ',' << ways[sum] << ',' << outcomes << '\n';
                double percent = 100.0 * hits[sum] / trials;
                std::cout << std::fixed << std::setprecision(2) << std::setw(3) << sum
                          << std::setw(10) << percent << "%" << std::setw(8)
                          << 100.0 * ways[sum] / outcomes << "%  "
                          << std::string(static_cast<int>(percent * 3 + 0.5), '#') << '\n';
            }
        }
    }
    if (!out.flush()) throw std::runtime_error("Cannot write results.csv");
}

int main(int argc, char** argv) {
    try {
        if (argc == 2 && std::string(argv[1]) == "--stats") {
            experiment();
            return 0;
        }
        if (argc > 2) throw std::invalid_argument("Usage: dice [2d6+2,3d10 | --stats]");
        std::string text;
        if (argc == 2) text = argv[1];
        else {
            std::cout << "Dice (example: 2d6+2,3d10): ";
            if (!std::getline(std::cin, text)) return 1;
        }
        auto groups = parseDice(text);
        std::cout << formatDice(groups) << " = " << dice(groups) << '\n';
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << '\n';
        return 1;
    }
}
