#include "fft.h"
#include <cmath>
#include <algorithm>

using namespace std;

// ДПФ - прямое вычисление
vector<complex<double>> FFT::dft(const vector<complex<double>>& x) {
    int N = x.size();
    vector<complex<double>> y(N);

    for (int k = 0; k < N; k++) {
        y[k] = 0.0;
        for (int j = 0; j < N; j++) {
            double angle = -2.0 * M_PI * k * j / N;
            y[k] += x[j] * complex<double>(cos(angle), sin(angle));
        }
        y[k] /= sqrt(N);
    }
    return y;
}

// ОДПФ - прямое вычисление
vector<complex<double>> FFT::idft(const vector<complex<double>>& y) {
    int N = y.size();
    vector<complex<double>> x(N);

    for (int j = 0; j < N; j++) {
        x[j] = 0.0;
        for (int k = 0; k < N; k++) {
            double angle = 2.0 * M_PI * k * j / N;
            x[j] += y[k] * complex<double>(cos(angle), sin(angle));
        }
        x[j] /= sqrt(N);
    }
    return x;
}

// Вспомогательные функции
bool FFT::isPowerOfTwo(int n) {
    return (n & (n - 1)) == 0;
}

int FFT::nextPowerOfTwo(int n) {
    int power = 1;
    while (power < n) {
        power <<= 1;
    }
    return power;
}

int FFT::bitReverse(int n, int bits) {
    int rev = 0;
    for (int i = 0; i < bits; i++) {
        rev = (rev << 1) | (n & 1);
        n >>= 1;
    }
    return rev;
}

// БПФ с прореживанием по времени
vector<complex<double>> FFT::fft(const vector<complex<double>>& x) {
    int N = x.size();
    if (!isPowerOfTwo(N)) {
        throw invalid_argument("Длина должна быть степенью двойки");
    }

    vector<complex<double>> result = x;
    int bits = log2(N);

    // Двоично-инверсная перестановка
    for (int i = 0; i < N; i++) {
        int j = bitReverse(i, bits);
        if (i < j) {
            swap(result[i], result[j]);
        }
    }

    // Основной алгоритм БПФ
    for (int s = 1; s <= bits; s++) {
        int m = 1 << s;  // 2^s
        complex<double> w_m = polar(1.0, -2.0 * M_PI / m);

        for (int k = 0; k < N; k += m) {
            complex<double> w = 1.0;
            for (int j = 0; j < m / 2; j++) {
                complex<double> t = w * result[k + j + m / 2];
                complex<double> u = result[k + j];
                result[k + j] = u + t;
                result[k + j + m / 2] = u - t;
                w *= w_m;
            }
        }
    }

    // Нормировка
    for (int i = 0; i < N; i++) {
        result[i] /= sqrt(N);
    }

    return result;
}

// Обратное БПФ
vector<complex<double>> FFT::ifft(const vector<complex<double>>& y) {
    int N = y.size();
    vector<complex<double>> conjY(N);

    // Комплексное сопряжение
    for (int i = 0; i < N; i++) {
        conjY[i] = conj(y[i]);
    }

    // Прямое БПФ
    vector<complex<double>> result = fft(conjY);

    // Обратное комплексное сопряжение
    for (int i = 0; i < N; i++) {
        result[i] = conj(result[i]);
    }

    return result;
}