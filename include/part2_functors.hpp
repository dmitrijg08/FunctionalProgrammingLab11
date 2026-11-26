#pragma once

#include <cstddef>
#include <vector>

namespace lab11::part2 {

// Варіант 2: Функціональний об'єкт (функтор) LessThan.
// Перевіряє, чи менше передане число за задане порогове значення threshold_.
class LessThan {
private:
    int threshold_;

public:
    explicit LessThan(int x) : threshold_(x) {}

    // Константний operator(), оскільки перевірка не змінює внутрішній стан функтора.
    bool operator()(int value) const {
        return value < threshold_;
    }

    int threshold() const {
        return threshold_;
    }
};

// Підрахунок елементів менших за x за допомогою функтора LessThan та std::count_if.
std::size_t countLessThanFunctor(const std::vector<int>& source, int x);

// Відбір елементів менших за x за допомогою функтора LessThan та std::copy_if.
std::vector<int> filterLessThanFunctor(const std::vector<int>& source, int x);

// Еквівалентний підрахунок за допомогою лямбда-виразу та std::count_if.
std::size_t countLessThanLambda(const std::vector<int>& source, int x);

// Еквівалентний відбір за допомогою лямбда-виразу та std::copy_if.
std::vector<int> filterLessThanLambda(const std::vector<int>& source, int x);

} // namespace lab11::part2
