#ifndef FFT_H
#define FFT_H

#include <vector>
#include <complex>

class FFT {
public:
    // ДПФ и ОДПФ
    static std::vector<std::complex<double>> dft(const std::vector<std::complex<double>>& x);
    static std::vector<std::complex<double>> idft(const std::vector<std::complex<double>>& y);

    // БПФ и ОБПФ (прореживание по времени с двоично-инверсными перестановками)
    static std::vector<std::complex<double>> fft(const std::vector<std::complex<double>>& x);
    static std::vector<std::complex<double>> ifft(const std::vector<std::complex<double>>& y);

    // Вспомогательные функции
    static bool isPowerOfTwo(int n);
    static int nextPowerOfTwo(int n);

private:
    static int bitReverse(int n, int bits);
    static void fftRecursive(std::vector<std::complex<double>>& x, bool inverse);
};

#endif