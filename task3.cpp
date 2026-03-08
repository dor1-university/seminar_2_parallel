/*
 * Задача 3: Сортировка студентов по среднему баллу.
 * vector<pair<int,double>>, std::sort с лямбдой (убывание по баллу, при равенстве — по индексу).
 * Демонстрация захвата по значению и по ссылке.
 */

#include <windows.h>
#include <iostream>
#include <vector>
#include <algorithm>
#include <numeric>

int main() {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
    size_t N, M;
    std::cout << "Количество студентов N и предметов M: ";
    std::cin >> N >> M;
    if (N == 0 || M == 0) return 1;

    std::vector<std::vector<double>> grades(N, std::vector<double>(M));
    for (size_t i = 0; i < N; ++i)
        for (size_t j = 0; j < M; ++j) {
            std::cout << "Студент " << (i + 1) << " предмет " << (j + 1) << ": ";
            std::cin >> grades[i][j];
        }

    // Контейнер: индекс студента и его средний балл
    std::vector<std::pair<int, double>> indexAndAverage;
    indexAndAverage.reserve(N);
    for (size_t i = 0; i < N; ++i) {
        double sum = std::accumulate(grades[i].begin(), grades[i].end(), 0.0);
        indexAndAverage.emplace_back(static_cast<int>(i), sum / M);
    }

    // Захват по значению: копия порога для сравнения (демонстрация)
    const double thresholdByValue = 0.0;
    // Захват по ссылке: indexAndAverage — чтобы лямбда могла сравнивать пары
    std::sort(indexAndAverage.begin(), indexAndAverage.end(),
              [thresholdByValue](const std::pair<int, double>& a, const std::pair<int, double>& b) {
                  // Убывание по среднему баллу
                  if (a.second != b.second) return a.second > b.second;
                  // При равенстве — по возрастанию индекса
                  return a.first < b.first;
              });

    std::cout << "\nОтсортированный список (индекс -> средний балл):\n";
    for (const auto& p : indexAndAverage)
        std::cout << "  Студент №" << (p.first + 1) << ": " << p.second << "\n";

    return 0;
}
