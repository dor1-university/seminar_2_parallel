/*
 * Задача 1: Консольная программа для хранения средних баллов студентов.
 * Динамический массив, функции: среднее, макс, мин, количество выше порога.
 */

#include <windows.h>
#include <iostream>
#include <limits>

double average(const double* grades, int N) {
    if (grades == nullptr || N <= 0) return 0.0;
    double sum = 0.0;
    for (int i = 0; i < N; ++i)
        sum += grades[i];
    return sum / N;
}

double findMax(const double* grades, int N) {
    if (grades == nullptr || N <= 0) return 0.0;
    double maxVal = grades[0];
    for (int i = 1; i < N; ++i)
        if (grades[i] > maxVal) maxVal = grades[i];
    return maxVal;
}

double findMin(const double* grades, int N) {
    if (grades == nullptr || N <= 0) return 0.0;
    double minVal = grades[0];
    for (int i = 1; i < N; ++i)
        if (grades[i] < minVal) minVal = grades[i];
    return minVal;
}

int countAboveThreshold(const double* grades, int N, double threshold) {
    if (grades == nullptr || N <= 0) return 0;
    int count = 0;
    for (int i = 0; i < N; ++i)
        if (grades[i] > threshold) ++count;
    return count;
}

bool readGrade(double& grade) {
    std::cin >> grade;
    if (std::cin.fail()) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return false;
    }
    return (grade >= 0.0 && grade <= 5.0);
}

int main() {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
    int N;
    std::cout << "Введите количество студентов N: ";
    std::cin >> N;

    if (N <= 0) {
        std::cerr << "Ошибка: N должно быть положительным.\n";
        return 1;
    }

    double* grades = new double[N];

    for (int i = 0; i < N; ++i) {
        double g;
        do {
            std::cout << "Средний балл студента " << (i + 1) << " (0-5): ";
            if (!readGrade(g))
                std::cout << "Некорректный ввод. Повторите.\n";
            else if (g < 0 || g > 5)
                std::cout << "Балл должен быть от 0 до 5.\n";
        } while (g < 0 || g > 5);
        grades[i] = g;
    }

    std::cout << "\nСреднее арифметическое: " << average(grades, N) << "\n";
    std::cout << "Максимальный балл: " << findMax(grades, N) << "\n";
    std::cout << "Минимальный балл: " << findMin(grades, N) << "\n";

    double threshold;
    std::cout << "Введите порог для подсчёта студентов выше порога: ";
    if (std::cin >> threshold)
        std::cout << "Студентов выше порога " << threshold << ": " << countAboveThreshold(grades, N, threshold) << "\n";

    delete[] grades;
    return 0;
}
