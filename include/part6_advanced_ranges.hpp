#pragma once

#include <cstddef>
#include <numeric>
#include <optional>
#include <ranges>

namespace lab11::part6 {

// Структура-акумулятор для чистого підрахунку суми та кількості без побічних ефектів.
struct RangeStats {
    double sum = 0.0;
    std::size_t count = 0;
};

// Чиста функція обчислення суми елементів довільного діапазону через std::accumulate.
template <std::ranges::input_range R>
long long sumRange(R&& range) {
    return std::accumulate(
        std::ranges::begin(range),
        std::ranges::end(range),
        0LL,
        [](long long acc, auto value) {
            return acc + static_cast<long long>(value);
        }
    );
}

// Чиста функція обчислення середнього арифметичного елементів діапазону.
// Використовує forwarding reference (R&&) та повертає std::optional<double>.
template <std::ranges::input_range R>
std::optional<double> averageRange(R&& range) {
    RangeStats stats = std::accumulate(
        std::ranges::begin(range),
        std::ranges::end(range),
        RangeStats{},
        [](RangeStats acc, auto value) {
            acc.sum += static_cast<double>(value);
            ++acc.count;
            return acc;
        }
    );

    if (stats.count == 0) {
        return std::nullopt;
    }
    return stats.sum / static_cast<double>(stats.count);
}

// Варіант 2 (Частина 6): Обробка діапазону [start, endExclusive) через std::views::iota.
// Відбирає числа, кратні 3, підносить до квадрата, повертає суму та середнє арифметичне.
struct SequenceSummary {
    long long sumOfSquares = 0;
    std::optional<double> averageOfSquares = std::nullopt;
};

SequenceSummary analyzeMultiplesOfThreeSquares(int startInclusive, int endExclusive);

} // namespace lab11::part6
