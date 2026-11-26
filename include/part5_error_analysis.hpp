#pragma once

#include <cstddef>
#include <optional>
#include <ranges>
#include <utility>
#include <vector>

namespace lab11::part5 {

// Завдання 1: Виправлена функція фізичного видалення від'ємних елементів (erase-remove / std::erase_if).
std::vector<int> removeNegativeFixed(const std::vector<int>& source);

// Завдання 2: Демонстрація різниці між захопленням за значенням [k] та за посиланням [&k].
std::pair<int, int> demonstrateLambdaCapture();

// Завдання 3: Виправлений пошук максимуму без std::ranges::dangling (збереження тимчасового вектора).
std::vector<int> makeSampleVector();
std::optional<int> findMaxSafely();

// Завдання 4: Виправлена узагальнена функція average для роботи з views (forwarding reference R&&
// з концепцією std::ranges::input_range та поверненням std::optional<double>).
template <std::ranges::input_range R>
std::optional<double> average(R&& r) {
    double sum = 0.0;
    std::size_t n = 0;

    for (auto&& x : r) {
        sum += static_cast<double>(x);
        ++n;
    }

    if (n == 0) {
        return std::nullopt;
    }

    return sum / static_cast<double>(n);
}

// Обчислення середнього для діапазону із Завдання 4 (iota(1,31) | filter(%3==0) | transform(x*x)).
std::optional<double> computeTask4Average();

} // namespace lab11::part5
