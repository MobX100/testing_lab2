#include <iostream>
#include <vector>
#include <complex>
#include <chrono>
#include "fft.h"
#include "convolution.h"

using namespace std;
using namespace chrono;

// Генерация тестового сигнала
vector<complex<double>> generateTestSignal(int N) {
    vector<complex<double>> signal(N);
    for (int i = 0; i < N; i++) {
        double t = double(i) / N;
        signal[i] = complex<double>(
            sin(2 * M_PI * 5 * t) + 0.5 * sin(2 * M_PI * 20 * t),  // real
            cos(2 * M_PI * 3 * t) + 0.3 * cos(2 * M_PI * 15 * t)   // imag
        );
    }
    return signal;
}

// Тестирование ДПФ/БПФ
void testFFT() {
    cout << "=== ТЕСТИРОВАНИЕ ДПФ/БПФ ===" << endl;

    int N = 1024;  // 2^10
    auto signal = generateTestSignal(N);

    // Тест ДПФ/ОДПФ
    auto start = high_resolution_clock::now();
    auto spectrum_dft = FFT::dft(signal);
    auto reconstructed_dft = FFT::idft(spectrum_dft);
    auto end = high_resolution_clock::now();
    auto time_dft = duration_cast<milliseconds>(end - start).count() / 1000.0;

    // Тест БПФ/ОБПФ
    start = high_resolution_clock::now();
    auto spectrum_fft = FFT::fft(signal);
    auto reconstructed_fft = FFT::ifft(spectrum_fft);
    end = high_resolution_clock::now();
    auto time_fft = duration_cast<milliseconds>(end - start).count() / 1000.0;

    // Проверка точности
    double error_dft = 0.0, error_fft = 0.0;
    for (int i = 0; i < N; i++) {
        error_dft += abs(signal[i] - reconstructed_dft[i]);
        error_fft += abs(signal[i] - reconstructed_fft[i]);
    }

    cout << "ДПФ/ОДПФ: время = " << time_dft << "с, ошибка = " << error_dft << endl;
    cout << "БПФ/ОБПФ: время = " << time_fft << "с, ошибка = " << error_fft << endl;
    cout << endl;
}

// Тестирование свертки
void testConvolution() {
    cout << "=== ТЕСТИРОВАНИЕ СВЕРТКИ ===" << endl;

    int M = 1024, L = 1024;
    auto x = generateTestSignal(M);
    auto y = generateTestSignal(L);

    // Прямая свертка
    auto start = high_resolution_clock::now();
    auto conv_direct = Convolution::directConvolution(x, y);
    auto end = high_resolution_clock::now();
    auto time_direct = duration_cast<milliseconds>(end - start).count() / 1000.0;

    // Свертка через БПФ
    start = high_resolution_clock::now();
    auto conv_fft = Convolution::fftConvolution(x, y);
    end = high_resolution_clock::now();
    auto time_fft = duration_cast<milliseconds>(end - start).count() / 1000.0;

    cout << "Прямая свертка: время = " << time_direct << "с" << endl;
    cout << "Свертка БПФ: время = " << time_fft << "с" << endl;
    cout << "Ускорение: " << time_direct / time_fft << "x" << endl;
    cout << endl;
}

// Сравнение производительности
void performanceComparison() {
    cout << "=== СРАВНЕНИЕ ПРОИЗВОДИТЕЛЬНОСТИ ===" << endl;
    cout << "N\tДПФ(с)\tБПФ(с)\tУскорение" << endl;

    vector<int> sizes = { 64, 128, 256, 512, 1024, 2048, 4096 };

    for (int N : sizes) {
        auto signal = generateTestSignal(N);

        auto start = high_resolution_clock::now();
        auto spectrum_dft = FFT::dft(signal);
        auto end = high_resolution_clock::now();
        auto time_dft = duration_cast<milliseconds>(end - start).count() / 1000.0;

        start = high_resolution_clock::now();
        auto spectrum_fft = FFT::fft(signal);
        end = high_resolution_clock::now();
        auto time_fft = duration_cast<milliseconds>(end - start).count() / 1000.0;

        cout << N << "\t" << time_dft << "\t" << time_fft
            << "\t" << time_dft / time_fft << "x" << endl;
    }
}

int main() {
    cout << "Лабораторная работа №2: Быстрое преобразование Фурье" << endl;
    cout << "Вариант 1: Прореживание по времени с двоично-инверсными перестановками" << endl;
    cout << "==============================================" << endl;

    testFFT();
    testConvolution();
    performanceComparison();

    return 0;
}