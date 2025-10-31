#include "convolution.h"
#include "fft.h"
#include <algorithm>

using namespace std;

// Прямое вычисление свертки
vector<complex<double>> Convolution::directConvolution(
    const vector<complex<double>>& x,
    const vector<complex<double>>& y) {

    int M = x.size();
    int L = y.size();
    int resultLength = M + L - 1;
    vector<complex<double>> u(resultLength, 0.0);

    for (int n = 0; n < resultLength; n++) {
        for (int k = max(0, n - L + 1); k < min(n + 1, M); k++) {
            u[n] += x[k] * y[n - k];
        }
    }

    return u;
}

// Свертка через БПФ
vector<complex<double>> Convolution::fftConvolution(
    const vector<complex<double>>& x,
    const vector<complex<double>>& y) {

    int M = x.size();
    int L = y.size();
    int N_conv = M + L - 1;
    int N = FFT::nextPowerOfTwo(N_conv);

    // Дополнение нулями
    vector<complex<double>> x_padded(N, 0.0);
    vector<complex<double>> y_padded(N, 0.0);

    copy(x.begin(), x.end(), x_padded.begin());
    copy(y.begin(), y.end(), y_padded.begin());

    // Вычисление БПФ (без нормировки)
    vector<complex<double>> X_fft = FFT::fft(x_padded);
    vector<complex<double>> Y_fft = FFT::fft(y_padded);

    // Убираем нормировку для свертки
    for (int i = 0; i < N; i++) {
        X_fft[i] *= sqrt(N);
        Y_fft[i] *= sqrt(N);
    }

    // Покомпонентное умножение
    vector<complex<double>> U_fft(N);
    for (int i = 0; i < N; i++) {
        U_fft[i] = X_fft[i] * Y_fft[i];
    }

    // Обратное БПФ
    vector<complex<double>> u_padded = FFT::ifft(U_fft);

    // Возвращаем значимую часть
    return vector<complex<double>>(u_padded.begin(), u_padded.begin() + N_conv);
}