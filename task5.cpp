/*
 * Задача 5: Сохранение/загрузка в бинарный файл.
 * Заголовок: сигнатура, версия, количество студентов. #pragma pack(1).
 * Запись: заголовок, M, все оценки. Чтение с проверкой сигнатуры.
 */

#include <windows.h>
#include <iostream>
#include <fstream>
#include <vector>
#include <cstring>
#include <cstdint>

#pragma pack(push, 1)
struct FileHeader {
    char signature[8];
    std::uint32_t file_version;
    std::uint32_t num_students;
};
#pragma pack(pop)

const char SIGNATURE[] = "GRADES\x00\x00";
const std::uint32_t FILE_VER = 1;

int main() {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
    std::cout << "Размер структуры FileHeader: " << sizeof(FileHeader) << " байт\n";

    const size_t N = 2, M = 3;
    std::vector<std::vector<double>> grades = {
        {4.5, 5.0, 4.0},
        {3.0, 3.5, 4.0}
    };

    {
        std::ofstream out("grades.bin", std::ios::binary);
        if (!out) {
            std::cerr << "Ошибка открытия файла для записи.\n";
            return 1;
        }

        FileHeader hdr{};
        std::memcpy(hdr.signature, SIGNATURE, 8);
        hdr.file_version = FILE_VER;
        hdr.num_students = static_cast<std::uint32_t>(N);

        out.write(reinterpret_cast<const char*>(&hdr), sizeof(hdr));

        std::uint32_t numSubjects = static_cast<std::uint32_t>(M);
        out.write(reinterpret_cast<const char*>(&numSubjects), sizeof(numSubjects));

        for (const auto& row : grades)
            out.write(reinterpret_cast<const char*>(row.data()), row.size() * sizeof(double));

        out.close();
        std::cout << "Данные записаны в grades.bin\n";
    }

    {
        std::ifstream in("grades.bin", std::ios::binary);
        if (!in) {
            std::cerr << "Ошибка открытия файла для чтения.\n";
            return 1;
        }

        FileHeader hdr;
        in.read(reinterpret_cast<char*>(&hdr), sizeof(hdr));
        if (!in || std::memcmp(hdr.signature, SIGNATURE, 8) != 0) {
            std::cerr << "Неверная сигнатура файла.\n";
            return 1;
        }
        std::cout << "Сигнатура корректна. Версия: " << hdr.file_version
                  << ", студентов: " << hdr.num_students << "\n";

        std::uint32_t numSubjects;
        in.read(reinterpret_cast<char*>(&numSubjects), sizeof(numSubjects));

        std::vector<std::vector<double>> loaded(hdr.num_students, std::vector<double>(numSubjects));
        for (auto& row : loaded)
            in.read(reinterpret_cast<char*>(row.data()), row.size() * sizeof(double));

        in.close();

        std::cout << "Загруженные оценки:\n";
        for (size_t i = 0; i < loaded.size(); ++i) {
            std::cout << "  Студент " << (i + 1) << ": ";
            for (double g : loaded[i]) std::cout << g << " ";
            std::cout << "\n";
        }
    }

    return 0;
}
