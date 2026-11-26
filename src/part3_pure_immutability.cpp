#include "part3_pure_immutability.hpp"

#include <algorithm>
#include <iterator>

namespace lab11::part3 {

std::vector<int> removeLastElement(const std::vector<int>& source) {
    // Коректна обробка порожнього вектора: повертаємо порожній вектор.
    if (source.empty()) {
        return {};
    }

    // Формуємо новий контейнер розміром на 1 менше та копіюємо всі елементи,
    // крім останнього, не змінюючи початковий вектор.
    std::vector<int> result;
    result.reserve(source.size() - 1);

    std::copy(
        source.begin(),
        std::prev(source.end()),
        std::back_inserter(result)
    );

    return result;
}

} // namespace lab11::part3
