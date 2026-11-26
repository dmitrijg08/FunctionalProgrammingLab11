#pragma once

#include <vector>

namespace lab11::part3 {

// Варіант 2: Чиста функція, яка повертає новий вектор без останнього елемента.
// Якщо початковий вектор порожній, повертає порожній вектор.
// Вхідний вектор передається за const& і не модифікується.
std::vector<int> removeLastElement(const std::vector<int>& source);

} // namespace lab11::part3
