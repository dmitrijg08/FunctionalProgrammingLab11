#include "part1_lambdas_stl.hpp"
#include "part2_functors.hpp"
#include "part3_pure_immutability.hpp"
#include "part4_pipelines.hpp"
#include "part5_error_analysis.hpp"
#include "part6_advanced_ranges.hpp"

#include <algorithm>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

namespace {

// Відокремлена функція виведення колекції з використанням std::for_each (вимога Частини 1).
void printVector(const std::string& label, const std::vector<int>& v) {
    std::cout << label << "[";
    bool first = true;
    std::for_each(v.begin(), v.end(), [&first](int x) {
        if (!first) {
            std::cout << ", ";
        }
        std::cout << x;
        first = false;
    });
    std::cout << "] (size=" << v.size() << ")\n";
}

} // namespace

int main() {
    std::cout << "====================================================================\n";
    std::cout << "  ЛАБОРАТОРНА РОБОТА №11 — ФУНКЦІОНАЛЬНЕ ПРОГРАМУВАННЯ В C++23\n";
    std::cout << "  Виконав: Гусак Дмитро Олегович | Варіант №2\n";
    std::cout << "====================================================================\n\n";

    // ---------------- ЧАСТИНА 1 ----------------
    std::cout << "[Частина 1 | Варіант 2] Унікальні значення за зростанням (STL + лямбди)\n";
    const std::vector<int> data1{7, 2, 9, 2, -3, 7, 5, 1, -3, 9, 4};
    const std::vector<int> uniqueSorted = lab11::part1::getUniqueSortedValues(data1);
    printVector("  Початковий вектор : ", data1);
    printVector("  Унікальні (зрост.): ", uniqueSorted);
    const std::vector<int> emptyVec{};
    printVector("  Порожній вектор   : ", lab11::part1::getUniqueSortedValues(emptyVec));
    std::cout << "\n";

    // ---------------- ЧАСТИНА 2 ----------------
    std::cout << "[Частина 2 | Варіант 2] Функтор LessThan vs Лямбда-вираз\n";
    const std::vector<int> data2{3, 12, 7, 10, -5, 18, 9, 0, 15};
    constexpr int threshold = 10;
    printVector("  Вхідний вектор    : ", data2);
    std::cout << "  Поріг x           : " << threshold << "\n";
    std::cout << "  Функтор LessThan  : count = "
              << lab11::part2::countLessThanFunctor(data2, threshold) << " | ";
    printVector("елементи = ", lab11::part2::filterLessThanFunctor(data2, threshold));
    std::cout << "  Лямбда-вираз      : count = "
              << lab11::part2::countLessThanLambda(data2, threshold) << " | ";
    printVector("елементи = ", lab11::part2::filterLessThanLambda(data2, threshold));
    std::cout << "\n";

    // ---------------- ЧАСТИНА 3 ----------------
    std::cout << "[Частина 3 | Варіант 2] Чиста функція видалення останнього елемента\n";
    const std::vector<int> data3{10, 20, 30, 40, 50};
    printVector("  Вхідний вектор ДО виклику    : ", data3);
    const std::vector<int> withoutLast = lab11::part3::removeLastElement(data3);
    printVector("  Результат (новий вектор)     : ", withoutLast);
    printVector("  Вхідний вектор ПІСЛЯ виклику : ", data3);
    printVector("  Перевірка для порожнього     : ", lab11::part3::removeLastElement(emptyVec));
    std::cout << "\n";

    // ---------------- ЧАСТИНА 4 ----------------
    std::cout << "[Частина 4 | Варіант 2] Конвеєр (>10 -> -2 -> сума): STL vs std::ranges\n";
    const std::vector<int> data4{4, 15, 10, 22, 8, 13, 30, -2, 11};
    const long long sumClassic = lab11::part4::processPipelineClassic(data4);
    const long long sumRanges = lab11::part4::processPipelineRanges(data4);
    printVector("  Вхідний вектор       : ", data4);
    std::cout << "  Класичний STL        : " << sumClassic << "\n";
    std::cout << "  std::ranges/views    : " << sumRanges << "\n";
    std::cout << "  Збіг результатів     : " << (sumClassic == sumRanges ? "ТАК" : "НІ") << "\n";
    std::cout << "  Для порожнього       : STL=" << lab11::part4::processPipelineClassic(emptyVec)
              << ", ranges=" << lab11::part4::processPipelineRanges(emptyVec) << "\n\n";

    // ---------------- ЧАСТИНА 5 ----------------
    std::cout << "[Частина 5 | Завдання 1-4] Виправлені реалізації типових помилок\n";
    const std::vector<int> v5{1, -2, 3, -4, 5};
    const std::vector<int> v5Fixed = lab11::part5::removeNegativeFixed(v5);
    printVector("  Завдання 1 (до видалення)    : ", v5);
    printVector("  Завдання 1 (std::erase_if)   : ", v5Fixed);

    const auto [valCapture, refCapture] = lab11::part5::demonstrateLambdaCapture();
    std::cout << "  Завдання 2 (byValue, byRef)  : " << valCapture << " " << refCapture << "\n";

    const auto maxVal = lab11::part5::findMaxSafely();
    std::cout << "  Завдання 3 (max без dangling): "
              << (maxVal ? std::to_string(*maxVal) : "відсутній") << "\n";

    const auto avgTask4 = lab11::part5::computeTask4Average();
    std::cout << "  Завдання 4 (average views)   : ";
    if (avgTask4) {
        std::cout << std::fixed << std::setprecision(2) << *avgTask4 << "\n";
    } else {
        std::cout << "відсутнє (std::nullopt)\n";
    }
    const auto avgEmpty = lab11::part5::average(emptyVec);
    std::cout << "  Завдання 4 (порожній діап.)  : "
              << (avgEmpty ? std::to_string(*avgEmpty) : "std::nullopt") << "\n\n";

    // ---------------- ЧАСТИНА 6 ----------------
    std::cout << "[Частина 6 | Варіант 2 (Додаткове)] iota(1,101) | кратні 3 | квадрати\n";
    const auto summary = lab11::part6::analyzeMultiplesOfThreeSquares(1, 101);
    std::cout << "  Сума квадратів (кратних 3)   : " << summary.sumOfSquares << "\n";
    std::cout << "  Середнє арифметичне квадратів: ";
    if (summary.averageOfSquares) {
        std::cout << std::fixed << std::setprecision(2) << *summary.averageOfSquares << "\n";
    } else {
        std::cout << "std::nullopt\n";
    }
    const auto emptySummary = lab11::part6::analyzeMultiplesOfThreeSquares(1, 1);
    std::cout << "  Порожній діапазон iota(1,1)  : сума=" << emptySummary.sumOfSquares
              << ", середнє=" << (emptySummary.averageOfSquares ? "є" : "std::nullopt") << "\n";

    std::cout << "\n====================================================================\n";
    std::cout << "  Усі завдання лабораторної роботи №11 успішно виконано.\n";
    std::cout << "====================================================================\n";
    return 0;
}
