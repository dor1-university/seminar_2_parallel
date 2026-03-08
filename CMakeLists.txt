cmake_minimum_required(VERSION 3.16)
project(Parallel_s2)

set(CMAKE_CXX_STANDARD 20)

add_executable(Parallel_s2 main.cpp)

# Задачи 1–9: один файл — один исполняемый файл
add_executable(task1 task1.cpp)
add_executable(task2 task2.cpp)
add_executable(task3 task3.cpp)
add_executable(task4 task4.cpp)
add_executable(task5 task5.cpp)
add_executable(task6 task6.cpp)
add_executable(task7 task7.cpp)
add_executable(task8 task8.cpp)
add_executable(task9 task9.cpp)

# Задача 10: два .cpp
add_executable(task10 task10_main.cpp task10_Example.cpp)

# Задача 11: многомодульный проект
set(TASK11_SOURCES
    task11/main.cpp
    task11/Person.cpp
    task11/RecordBook.cpp
    task11/Student.cpp
    task11/Teacher.cpp
    task11/Group.cpp
    task11/FileManager.cpp
)
add_executable(task11 ${TASK11_SOURCES})
target_include_directories(task11 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/task11)
