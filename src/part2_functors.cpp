#include "part2_functors.hpp"

#include <algorithm>
#include <iterator>

namespace lab11::part2 {

std::size_t countLessThanFunctor(const std::vector<int>& source, int x) {
    return static_cast<std::size_t>(
        std::count_if(source.begin(), source.end(), LessThan(x))
    );
}

std::vector<int> filterLessThanFunctor(const std::vector<int>& source, int x) {
    std::vector<int> result;
    std::copy_if(
        source.begin(),
        source.end(),
        std::back_inserter(result),
        LessThan(x)
    );
    return result;
}

std::size_t countLessThanLambda(const std::vector<int>& source, int x) {
    // Еквівалентний лямбда-вираз із захопленням порога x за значенням.
    auto isLessThan = [x](int value) {
        return value < x;
    };

    return static_cast<std::size_t>(
        std::count_if(source.begin(), source.end(), isLessThan)
    );
}

std::vector<int> filterLessThanLambda(const std::vector<int>& source, int x) {
    std::vector<int> result;
    std::copy_if(
        source.begin(),
        source.end(),
        std::back_inserter(result),
        [x](int value) {
            return value < x;
        }
    );
    return result;
}

} // namespace lab11::part2
