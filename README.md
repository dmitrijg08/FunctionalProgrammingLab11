# Лабораторна робота №11 — Основи функціонального програмування в C++23

**Виконав:** Гусак Дмитро Олегович  
**Варіант:** №2  
**Стандарт:** C++23  

## Опис проєкту

Проєкт містить повну модульну реалізацію завдань лабораторної роботи №11 (варіант №2) із дотриманням принципів функціонального програмування в C++23: чистих функцій, незмінності вхідних даних, відокремлення обчислень від введення-виведення, використання `std::optional`, лямбда-виразів, функторів, алгоритмів STL та лінивих конвеєрів `std::ranges` / `std::views`.

## Структура проєкту

```text
FunctionalProgrammingLab11/
├── CMakeLists.txt
├── README.md
├── .gitignore
├── include/
│   ├── part1_lambdas_stl.hpp       # Частина 1 (Варіант 2): унікальні відсортовані значення
│   ├── part2_functors.hpp          # Частина 2 (Варіант 2): функтор LessThan та лямбда-аналог
│   ├── part3_pure_immutability.hpp # Частина 3 (Варіант 2): видалення останнього елемента без зміни оригіналу
│   ├── part4_pipelines.hpp         # Частина 4 (Варіант 2): конвеєри STL vs std::ranges
│   ├── part5_error_analysis.hpp    # Частина 5: виправлені реалізації всіх 4 завдань
│   └── part6_advanced_ranges.hpp   # Частина 6 (Варіант 2): std::views::iota, фільтрація, сума та середнє
├── src/
│   ├── part1_lambdas_stl.cpp
│   ├── part2_functors.cpp
│   ├── part3_pure_immutability.cpp
│   ├── part4_pipelines.cpp
│   ├── part5_error_analysis.cpp
│   ├── part6_advanced_ranges.cpp
│   └── main.cpp
├── broken_samples/                 # Початкові фрагменти з Частини 5 для відтворення помилок
│   ├── task1_remove_if_bug.cpp
│   ├── task2_lambda_capture.cpp
│   ├── task3_dangling_bug.cpp
│   └── task4_const_range_bug.cpp
└── tests/
    └── test_main.cpp               # Модульні тести (CTest)
```

## Збирання та запуск

### Через CMake
```bash
cmake -S . -B build
cmake --build build
./build/fp_lab11_app
ctest --test-dir build --output-on-failure
```

### Через g++ (Linux / MSYS2)
```bash
g++ -std=c++23 -Wall -Wextra -Wpedantic -Iinclude src/*.cpp -o fp_lab11_app
./fp_lab11_app

g++ -std=c++23 -Wall -Wextra -Wpedantic -Iinclude src/part*.cpp tests/test_main.cpp -o fp_lab11_tests
./fp_lab11_tests
```
