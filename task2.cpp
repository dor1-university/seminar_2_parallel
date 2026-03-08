/*
 * Задача 2: Студенты с оценками по нескольким предметам.
 * vector<vector<double>>, среднее по студенту/предмету, макс средний, проверка ввода.
 */

#include <windows.h>
#include <iostream>
#include <vector>
#include <limits>

bool readGrade(double& grade) {
    std::cin >> grade;
    if (std::cin.fail()) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return false;
    }
    return (grade >= 0.0 && grade <= 5.0);
}

double studentAverage(const std::vector<std::vector<double>>& data, size_t studentIdx) {
    if (studentIdx >= data.size() || data[studentIdx].empty()) return 0.0;
    double sum = 0.0;
    for (double g : data[studentIdx]) sum += g;
    return sum / data[studentIdx].size();
}

double subjectAverage(const std::vector<std::vector<double>>& data, size_t subjectIdx) {
    if (data.empty() || subjectIdx >= data[0].size()) return 0.0;
    double sum = 0.0;
    for (size_t i = 0; i < data.size(); ++i)
        if (subjectIdx < data[i].size()) sum += data[i][subjectIdx];
    return sum / data.size();
}

size_t studentWithMaxAverage(const std::vector<std::vector<double>>& data) {
    if (data.empty()) return 0;
    size_t best = 0;
    double bestAvg = studentAverage(data, 0);
    for (size_t i = 1; i < data.size(); ++i) {
        double a = studentAverage(data, i);
        if (a > bestAvg) { bestAvg = a; best = i; }
    }
    return best;
}

int main() {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
    size_t N, M;
    std::cout << "Количество студентов N: ";
    std::cin >> N;
    std::cout << "Количество предметов M: ";
    std::cin >> M;

    if (N == 0 || M == 0) {
        std::cerr << "N и M должны быть положительными.\n";
        return 1;
    }

    std::vector<std::vector<double>> grades(N, std::vector<double>(M));

    for (size_t i = 0; i < N; ++i) {
        for (size_t j = 0; j < M; ++j) {
            double g;
            do {
                std::cout << "Студент " << (i + 1) << ", предмет " << (j + 1) << " (0-5): ";
                if (!readGrade(g)) std::cout << "Некорректный ввод.\n";
                else if (g < 0 || g > 5) std::cout << "Балл от 0 до 5.\n";
            } while (g < 0 || g > 5);
            grades[i][j] = g;
        }
    }

    std::cout << "\nСредний балл по каждому студенту:\n";
    for (size_t i = 0; i < N; ++i)
        std::cout << "  Студент " << (i + 1) << ": " << studentAverage(grades, i) << "\n";

    std::cout << "Средний по каждому предмету:\n";
    for (size_t j = 0; j < M; ++j)
        std::cout << "  Предмет " << (j + 1) << ": " << subjectAverage(grades, j) << "\n";

    size_t best = studentWithMaxAverage(grades);
    std::cout << "Студент с максимальным средним: №" << (best + 1)
              << ", среднее = " << studentAverage(grades, best) << "\n";

    return 0;
}
