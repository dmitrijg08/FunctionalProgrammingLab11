#include "part4_pipelines.hpp"

#include <algorithm>
#include <iterator>
#include <numeric>
#include <ranges>

namespace lab11::part4 {

namespace {
// Іменовані чисті функції для повторно використовуваної логіки обох конвеєрів.
bool isGreaterThanTen(int x) {
    return x > 10;
}

long long decreaseByTwo(int x) {
    return static_cast<long long>(x) - 2;
}
} // namespace

long long processPipelineClassic(const std::vector<int>& source) {
    // Етап 1 (Фільтрація): відбираємо елементи > 10 у проміжний вектор за допомогою std::copy_if.
    std::vector<int> filtered;
    std::copy_if(
        source.begin(),
        source.end(),
        std::back_inserter(filtered),
        isGreaterThanTen
    );

    // Етап 2 (Перетворення): зменшуємо кожен відібраний елемент на 2 через std::transform
    // із збереженням у другий проміжний вектор.
    std::vector<long long> transformed(filtered.size());
    std::transform(
        filtered.begin(),
        filtered.end(),
        transformed.begin(),
        decreaseByTwo
    );

    // Етап 3 (Агрегування): обчислюємо суму за допомогою std::accumulate.
    // Початкове значення 0LL гарантує накопичення в типі long long (0 для порожнього результату).
    return std::accumulate(transformed.begin(), transformed.end(), 0LL);
}

long long processPipelineRanges(const std::vector<int>& source) {
    // Формування лінивого конвеєра через std::views::filter та std::views::transform.
    // На цьому етапі проміжні контейнери НЕ створюються і жодні обчислення ще не виконуються.
    // Матеріалізація у проміжний контейнер для цього завдання не потрібна, оскільки
    // немає операцій, що вимагають модифікації діапазону (наприклад, сортування чи std::unique).
    auto pipeline = source
        | std::views::filter(isGreaterThanTen)
        | std::views::transform(decreaseByTwo);

    // Фактичне виконання операцій фільтрації та перетворення відбувається саме тут —
    // поелементно під час ітерування діапазону pipeline всередині std::accumulate.
    return std::accumulate(pipeline.begin(), pipeline.end(), 0LL);
}

} // namespace lab11::part4
