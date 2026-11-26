#include "part1_lambdas_stl.hpp"
#include "part2_functors.hpp"
#include "part3_pure_immutability.hpp"
#include "part4_pipelines.hpp"
#include "part5_error_analysis.hpp"
#include "part6_advanced_ranges.hpp"

#include <cmath>
#include <functional>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

namespace {

void assertTrue(bool condition, const std::string& message) {
    if (!condition) {
        throw std::runtime_error(message);
    }
}

void assertNear(double actual, double expected, double eps, const std::string& message) {
    if (std::fabs(actual - expected) > eps) {
        throw std::runtime_error(
            message + " (expected=" + std::to_string(expected) +
            ", actual=" + std::to_string(actual) + ")"
        );
    }
}

void testPart1UniqueSorted() {
    const std::vector<int> original{5, 2, 5, -1, 2, 8, -1, 0};
    const std::vector<int> copyBefore = original;
    const auto res = lab11::part1::getUniqueSortedValues(original);
    const std::vector<int> expected{-1, 0, 2, 5, 8};

    assertTrue(res == expected, "Unique sorted values mismatch");
    assertTrue(original == copyBefore, "Original vector was modified");
    assertTrue(lab11::part1::getUniqueSortedValues({}).empty(), "Empty vector must return empty");
}

void testPart2FunctorVsLambda() {
    const std::vector<int> data{1, 10, 5, 20, -3, 9, 10};
    const auto fCount = lab11::part2::countLessThanFunctor(data, 10);
    const auto lCount = lab11::part2::countLessThanLambda(data, 10);
    const auto fVec = lab11::part2::filterLessThanFunctor(data, 10);
    const auto lVec = lab11::part2::filterLessThanLambda(data, 10);
    const std::vector<int> expected{1, 5, -3, 9};

    assertTrue(fCount == 4 && lCount == 4, "Count mismatch");
    assertTrue(fVec == expected && lVec == expected, "Filtered vector mismatch");
    assertTrue(lab11::part2::countLessThanFunctor({}, 10) == 0, "Empty count must be 0");
}

void testPart3RemoveLastImmutability() {
    const std::vector<int> original{10, 20, 30, 40};
    const std::vector<int> snapshot = original;
    const auto res = lab11::part3::removeLastElement(original);
    const std::vector<int> expected{10, 20, 30};

    assertTrue(res == expected, "Result after removing last element mismatch");
    assertTrue(original == snapshot, "Original vector must remain unchanged");
    assertTrue(lab11::part3::removeLastElement({42}).empty(), "Single element vector -> empty");
    assertTrue(lab11::part3::removeLastElement({}).empty(), "Empty vector -> empty");
}

void testPart4PipelinesEquivalence() {
    const std::vector<int> data{4, 15, 10, 22, 8, 13, 30, -2, 11};
    // >10: 15, 22, 13, 30, 11 -> -2: 13, 20, 11, 28, 9 -> sum = 81
    const long long classic = lab11::part4::processPipelineClassic(data);
    const long long ranges = lab11::part4::processPipelineRanges(data);

    assertTrue(classic == 81, "Classic pipeline expected 81");
    assertTrue(ranges == 81, "Ranges pipeline expected 81");
    assertTrue(lab11::part4::processPipelineClassic({}) == 0, "Empty classic must be 0");
    assertTrue(lab11::part4::processPipelineRanges({}) == 0, "Empty ranges must be 0");
    assertTrue(lab11::part4::processPipelineRanges({1, 5, 10, -4}) == 0, "No >10 must be 0");
}

void testPart5ErrorFixes() {
    const auto cleaned = lab11::part5::removeNegativeFixed({1, -2, 3, -4, 5});
    assertTrue((cleaned == std::vector<int>{1, 3, 5}), "Task 1: negative elements not removed");

    const auto [byVal, byRef] = lab11::part5::demonstrateLambdaCapture();
    assertTrue(byVal == 6 && byRef == 30, "Task 2: expected (6, 30)");

    const auto maxOpt = lab11::part5::findMaxSafely();
    assertTrue(maxOpt.has_value() && *maxOpt == 4, "Task 3: expected max 4");

    const auto avgOpt = lab11::part5::computeTask4Average();
    assertTrue(avgOpt.has_value(), "Task 4: average must exist");
    assertNear(*avgOpt, 346.5, 1e-9, "Task 4: expected 346.5");

    const std::vector<int> empty{};
    assertTrue(!lab11::part5::average(empty).has_value(), "Task 4: empty must be nullopt");
}

void testPart6AdvancedRanges() {
    const auto res = lab11::part6::analyzeMultiplesOfThreeSquares(1, 101);
    assertTrue(res.sumOfSquares == 112761, "Part 6: expected sum 112761");
    assertTrue(res.averageOfSquares.has_value(), "Part 6: average must exist");
    assertNear(*res.averageOfSquares, 3417.0, 1e-9, "Part 6: expected average 3417.0");

    const auto emptyRes = lab11::part6::analyzeMultiplesOfThreeSquares(1, 1);
    assertTrue(emptyRes.sumOfSquares == 0, "Part 6: empty sum must be 0");
    assertTrue(!emptyRes.averageOfSquares.has_value(), "Part 6: empty avg must be nullopt");

    const auto noMultiples = lab11::part6::analyzeMultiplesOfThreeSquares(1, 3);
    assertTrue(noMultiples.sumOfSquares == 0 && !noMultiples.averageOfSquares.has_value(),
               "Part 6: range [1,3) has no multiples of 3");
}

} // namespace

int main() {
    const std::vector<std::pair<std::string, std::function<void()>>> tests = {
        {"1. Part 1: Унікальні відсортовані значення та незмінність оригіналу", testPart1UniqueSorted},
        {"2. Part 2: Функтор LessThan і еквівалентний лямбда-вираз", testPart2FunctorVsLambda},
        {"3. Part 3: Чиста функція removeLastElement і порожній вектор", testPart3RemoveLastImmutability},
        {"4. Part 4: Еквівалентність конвеєрів STL та std::ranges", testPart4PipelinesEquivalence},
        {"5. Part 5: Виправлення всіх 4 типових помилок C++23", testPart5ErrorFixes},
        {"6. Part 6: Лінивий конвеєр iota(1,101), сума та середнє квадратів", testPart6AdvancedRanges}
    };

    std::cout << "====================================================================\n";
    std::cout << "  ЗАПУСК МОДУЛЬНИХ ТЕСТІВ — FunctionalProgrammingLab11 (Варіант №2)\n";
    std::cout << "====================================================================\n";

    int passed = 0;
    for (const auto& [name, fn] : tests) {
        try {
            fn();
            std::cout << "  [ PASS ] " << name << "\n";
            ++passed;
        } catch (const std::exception& ex) {
            std::cout << "  [ FAIL ] " << name << " -> " << ex.what() << "\n";
        }
    }

    std::cout << "--------------------------------------------------------------------\n";
    std::cout << "  РЕЗУЛЬТАТ: Пройдено " << passed << " / " << tests.size()
              << " тестів (Помилок: " << (tests.size() - passed) << ")\n";
    std::cout << "====================================================================\n";

    return passed == static_cast<int>(tests.size()) ? 0 : 1;
}
