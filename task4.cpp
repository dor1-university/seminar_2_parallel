/*
 * Задача 4: Фильтрация студентов.
 * Удаление с средним ниже порога (remove_if + erase-remove).
 * Подсчёт отличников (>= 4.5) и близких к отчислению (< 3.0).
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

    double threshold;
    std::cout << "Порог среднего балла (удалить ниже): ";
    std::cin >> threshold;

    // Средние баллы студентов
    std::vector<double> averages(N);
    for (size_t i = 0; i < N; ++i) {
        double sum = std::accumulate(grades[i].begin(), grades[i].end(), 0.0);
        averages[i] = grades[i].empty() ? 0.0 : (sum / grades[i].size());
    }

    // Подсчёт до фильтрации
    int excellent = 0, atRisk = 0;
    for (double a : averages) {
        if (a >= 4.5) ++excellent;
        if (a < 3.0) ++atRisk;
    }
    std::cout << "Отличников (>= 4.5): " << excellent << "\n";
    std::cout << "Близких к отчислению (< 3.0): " << atRisk << "\n";

    // erase-remove: удалить студентов с средним ниже порога (лямбда считает среднее по строке)
    auto it = std::remove_if(grades.begin(), grades.end(),
        [threshold](const std::vector<double>& row) {
            if (row.empty()) return true;
            double sum = std::accumulate(row.begin(), row.end(), 0.0);
            return (sum / row.size()) < threshold;
        });
    grades.erase(it, grades.end());

    std::cout << "После фильтрации осталось студентов: " << grades.size() << "\n";
    excellent = 0; atRisk = 0;
    for (const auto& row : grades) {
        if (row.empty()) continue;
        double a = std::accumulate(row.begin(), row.end(), 0.0) / row.size();
        if (a >= 4.5) ++excellent;
        if (a < 3.0) ++atRisk;
    }
    std::cout << "Отличников: " << excellent << ", с риском отчисления: " << atRisk << "\n";

    return 0;
}
