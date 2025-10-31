#ifndef CONVOLUTION_H
#define CONVOLUTION_H

#include <vector>
#include <complex>

class Convolution {
public:
    // Прямое вычисление свертки
    static std::vector<std::complex<double>> directConvolution(
        const std::vector<std::complex<double>>& x,
        const std::vector<std::complex<double>>& y);

    // Свертка через БПФ
    static std::vector<std::complex<double>> fftConvolution(
        const std::vector<std::complex<double>>& x,
        const std::vector<std::complex<double>>& y);
};

#endif