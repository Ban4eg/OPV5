#include <omp.h>
#include <iostream>
#include <vector>
#include <chrono>
#include <iomanip>
#include <cmath>

int main() {
    setlocale(LC_ALL, "rus");
    const long long SIZE = 10'000'000;
    const int THREADS_COUNT = 6; 

    std::vector<double> arr(SIZE);
    std::cout << "Размер массива: " << SIZE << std::endl;
    std::cout << "Используется потоков: " << THREADS_COUNT << std::endl;
    for (long long idx = 0; idx < SIZE; ++idx) {
        arr[idx] = idx * 0.123;
    }
    double sum_seq = 0.0;
    double sum_par = 0.0;

    std::cout << "\nОднопоточный расчёт" << std::endl;
    auto start_seq = std::chrono::high_resolution_clock::now();
    for (long long idx = 0; idx < SIZE; ++idx) {
        sum_seq += arr[idx];
    }
    auto end_seq = std::chrono::high_resolution_clock::now();
    auto time_seq = std::chrono::duration_cast<std::chrono::milliseconds>(end_seq - start_seq);
    std::cout << "Сумма элементов: " << std::fixed << std::setprecision(2) << sum_seq << std::endl;
    std::cout << "Время выполнения: " << time_seq.count() << " мс" << std::endl;
    std::cout << "\nМногопоточный расчёт (OpenMP)" << std::endl;
    omp_set_num_threads(THREADS_COUNT);
    omp_set_dynamic(0);
    auto start_par = std::chrono::high_resolution_clock::now();

#pragma omp parallel for reduction(+:sum_par) schedule(static)
    for (long long idx = 0; idx < SIZE; ++idx) {
        sum_par += arr[idx];
    }
    auto end_par = std::chrono::high_resolution_clock::now();
    auto time_par = std::chrono::duration_cast<std::chrono::milliseconds>(end_par - start_par);
    std::cout << "Сумма элементов: " << std::fixed << std::setprecision(2) << sum_par << std::endl;
    std::cout << "Время выполнения: " << time_par.count() << " мс" << std::endl;

    std::cout << "Однопоточный вариант: " << time_seq.count() << " мс" << std::endl;
    std::cout << "Многопоточный вариант: " << time_par.count() << " мс" << std::endl;
    if (time_par.count() > 0) {
        double speedup = static_cast<double>(time_seq.count()) / time_par.count();
        std::cout << "Ускорение: " << std::fixed << std::setprecision(2) << speedup << "x" << std::endl;
    }

    std::cout << "\nСверка результатов" << std::endl;
    const double EPS = 1e-9;
    if (std::abs(sum_seq - sum_par) < EPS) {
        std::cout << "Результаты идентичны" << std::endl;
        std::cout << "  Сумма (однопоточно): " << std::fixed << std::setprecision(2) << sum_seq << std::endl;
        std::cout << "  Сумма (многопоточно): " << std::fixed << std::setprecision(2) << sum_par << std::endl;
    }
    else {
        std::cout << "Внимание: результаты различаются!" << std::endl;
        std::cout << "  Разница: " << (sum_seq - sum_par) << std::endl;
    }

    return 0;
}