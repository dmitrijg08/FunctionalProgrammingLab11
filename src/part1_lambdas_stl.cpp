#include "part1_lambdas_stl.hpp"

#include <algorithm>

namespace lab11::part1 {

std::vector<int> getUniqueSortedValues(const std::vector<int>& source) {
    // 1. Створюємо копію вхідного вектора для збереження незмінності оригіналу.
    //    Алгоритми std::sort та std::unique змінюють порядок елементів у переданому діапазоні.
    std::vector<int> result = source;

    // 2. Використовуємо std::sort з лямбда-компаратором для впорядкування за зростанням.
    //    Сортування необхідне перед std::unique, оскільки std::unique усуває лише сусідні повтори.
    std::sort(
        result.begin(),
        result.end(),
        [](int a, int b) {
            return a < b;
        }
    );

    // 3. Використовуємо std::unique з лямбда-предикатом рівності для логічного усунення
    //    сусідніх дублікатів. Алгоритм повертає ітератор на нову логічну межу.
    auto newEnd = std::unique(
        result.begin(),
        result.end(),
        [](int a, int b) {
            return a == b;
        }
    );

    // 4. Фізично видаляємо хвіст із залишковими елементами після нової логічної межі.
    result.erase(newEnd, result.end());

    return result;
}

} // namespace lab11::part1
