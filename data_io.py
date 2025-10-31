import numpy as np
import struct
import os


def save_signal_to_bin(signal, filename):
    """Сохранение комплексного сигнала в бинарный файл"""
    with open(filename, 'wb') as f:
        # Записываем длину сигнала
        f.write(struct.pack('i', len(signal)))
        # Записываем данные (чередование real, imag)
        for value in signal:
            f.write(struct.pack('dd', value.real, value.imag))


def load_signal_from_bin(filename):
    """Загрузка комплексного сигнала из бинарного файла"""
    with open(filename, 'rb') as f:
        # Читаем длину
        length = struct.unpack('i', f.read(4))[0]
        signal = np.zeros(length, dtype=complex)
        # Читаем данные
        for i in range(length):
            real, imag = struct.unpack('dd', f.read(16))
            signal[i] = real + 1j * imag
    return signal


def generate_test_signals():
    """Генерация тестовых сигналов"""
    if not os.path.exists('data'):
        os.makedirs('data')

    # Сигнал для ДПФ/БПФ
    N = 1024
    t = np.linspace(0, 1, N, endpoint=False)
    signal = (np.sin(2 * np.pi * 5 * t) + 0.5 * np.sin(2 * np.pi * 20 * t) +
              1j * (np.cos(2 * np.pi * 3 * t) + 0.3 * np.cos(2 * np.pi * 15 * t)))

    save_signal_to_bin(signal, 'data/input_signal.bin')

    # Сигналы для свертки
    M, L = 1024, 1024
    x = np.random.randn(M) + 1j * np.random.randn(M)
    y = np.random.randn(L) + 1j * np.random.randn(L)

    save_signal_to_bin(x, 'data/signal_x.bin')
    save_signal_to_bin(y, 'data/signal_y.bin')

    print("Тестовые сигналы сгенерированы в папке data/")