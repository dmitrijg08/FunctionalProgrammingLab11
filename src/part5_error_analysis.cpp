#include "part5_error_analysis.hpp"

#include <algorithm>

namespace lab11::part5 {

std::vector<int> removeNegativeFixed(const std::vector<int>& source) {
    // Працюємо з копією, щоб не змінювати вхідний вектор.
    std::vector<int> v = source;

    // Виправлення 1 (C++20/23): std::erase_if фізично видаляє елементи та зменшує v.size().
    // Еквівалентна класична ідіома erase-remove:
    //   v.erase(std::remove_if(v.begin(), v.end(), [](int x) { return x < 0; }), v.end());
    std::erase_if(v, [](int x) {
        return x < 0;
    });

    return v;
}

std::pair<int, int> demonstrateLambdaCapture() {
    int k = 2;

    // Захоплення за значенням: у замиканні зберігається копія k == 2.
    auto byValue = [k](int x) {
        return x * k;
    };

    // Захоплення за посиланням: замикання звертається до зовнішньої змінної k.
    auto byRef = [&k](int x) {
        return x * k;
    };

    k = 10;

    // byValue(3) == 6, byRef(3) == 30.
    return {byValue(3), byRef(3)};
}

std::vector<int> makeSampleVector() {
    return {3, 1, 4};
}

std::optional<int> findMaxSafely() {
    // Виправлення: зберігаємо тимчасовий вектор в іменованій змінній, щоб подовжити
    // час його життя на весь період використання ітератора it.
    auto numbers = makeSampleVector();
    auto it = std::ranges::max_element(numbers);

    if (it == numbers.end()) {
        return std::nullopt;
    }
    return *it;
}

std::optional<double> computeTask4Average() {
    auto r = std::views::iota(1, 31)
        | std::views::filter([](int x) { return x % 3 == 0; })
        | std::views::transform([](int x) { return x * x; });

    return average(r);
}

} // namespace lab11::part5
