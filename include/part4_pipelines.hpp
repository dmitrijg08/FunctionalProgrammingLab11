#pragma once

#include <vector>

namespace lab11::part4 {

// Варіант 2: Вибрати числа, більші за 10, зменшити кожне з них на 2
// та обчислити суму отриманих значень.

// А. Класична реалізація з алгоритмами STL та проміжними контейнерами.
long long processPipelineClassic(const std::vector<int>& source);

// Б. Реалізація з використанням std::ranges та std::views без проміжних контейнерів.
long long processPipelineRanges(const std::vector<int>& source);

} // namespace lab11::part4
