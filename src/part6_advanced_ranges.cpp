#include "part6_advanced_ranges.hpp"

#include <ranges>

namespace lab11::part6 {

namespace {
bool isMultipleOfThree(int x) {
    return x % 3 == 0;
}

long long squareValue(int x) {
    return static_cast<long long>(x) * static_cast<long long>(x);
}
} // namespace

SequenceSummary analyzeMultiplesOfThreeSquares(int startInclusive, int endExclusive) {
    if (startInclusive >= endExclusive) {
        return SequenceSummary{0LL, std::nullopt};
    }

    // Формуємо лінивий конвеєр над діапазоном std::views::iota(startInclusive, endExclusive)
    // без створення жодних проміжних контейнерів.
    auto pipeline = std::views::iota(startInclusive, endExclusive)
        | std::views::filter(isMultipleOfThree)
        | std::views::transform(squareValue);

    long long totalSum = sumRange(pipeline);
    std::optional<double> avg = averageRange(pipeline);

    return SequenceSummary{totalSum, avg};
}

} // namespace lab11::part6
