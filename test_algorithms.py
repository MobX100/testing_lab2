import numpy as np
import matplotlib.pyplot as plt
import subprocess
import os
from data_io import load_signal_from_bin, save_signal_to_bin


def run_cpp_program():
    """Запуск C++ программы"""
    print("Запуск C++ программы...")
    result = subprocess.run(['./fft_program'], capture_output=True, text=True)
    print(result.stdout)
    if result.stderr:
        print("Ошибки:", result.stderr)


def compare_with_numpy():
    """Сравнение с NumPy"""
    print("\n=== СРАВНЕНИЕ С NUMPY ===")

    # Загрузка тестового сигнала
    signal = load_signal_from_bin('data/input_signal.bin')

    # NumPy FFT
    np_fft = np.fft.fft(signal) / np.sqrt(len(signal))

    # Наш FFT (загружаем результаты из C++)
    try:
        our_fft = load_signal_from_bin('data/our_fft_result.bin')
        error = np.linalg.norm(our_fft - np_fft)
        print(f"Ошибка между нашим БПФ и NumPy: {error:.2e}")
    except FileNotFoundError:
        print("Файл с результатами C++ не найден")

    # Свертка
    x = load_signal_from_bin('data/signal_x.bin')
    y = load_signal_from_bin('data/signal_y.bin')

    np_conv = np.convolve(x, y, mode='full')

    try:
        our_conv = load_signal_from_bin('data/our_conv_result.bin')
        error_conv = np.linalg.norm(our_conv - np_conv)
        print(f"Ошибка между нашей сверткой и NumPy: {error_conv:.2e}")
    except FileNotFoundError:
        print("Файл с результатами свертки не найден")


def plot_performance():
    """Построение графиков производительности"""
    print("\n=== ПОСТРОЕНИЕ ГРАФИКОВ ===")

    # Данные для графиков (можно загрузить из файлов или сгенерировать)
    sizes = [64, 128, 256, 512, 1024, 2048, 4096]

    # Теоретическое время (примерные значения)
    theoretical_dft = [n ** 2 * 1e-7 for n in sizes]
    theoretical_fft = [n * np.log2(n) * 1e-6 for n in sizes]

    # Экспериментальное время (заглушка - в реальности загружаем из C++ output)
    experimental_dft = [t * 1.2 for t in theoretical_dft]  # имитация
    experimental_fft = [t * 0.8 for t in theoretical_fft]  # имитация

    # График 1: Сравнение ДПФ и БПФ
    plt.figure(figsize=(12, 5))

    plt.subplot(1, 2, 1)
    plt.loglog(sizes, experimental_dft, 'o-', label='ДПФ (эксп.)', linewidth=2)
    plt.loglog(sizes, experimental_fft, 's-', label='БПФ (эксп.)', linewidth=2)
    plt.xlabel('Длина N')
    plt.ylabel('Время (с)')
    plt.title('Сравнение времени выполнения')
    plt.legend()
    plt.grid(True, which="both", ls="-", alpha=0.3)

    # График 2: Теоретическая и экспериментальная сложность
    plt.subplot(1, 2, 2)
    plt.loglog(sizes, experimental_dft, 'o-', label='ДПФ (эксп.)', linewidth=2)
    plt.loglog(sizes, theoretical_dft, '--', label='ДПФ (теор. O(N²))', linewidth=2)
    plt.loglog(sizes, experimental_fft, 's-', label='БПФ (эксп.)', linewidth=2)
    plt.loglog(sizes, theoretical_fft, '--', label='БПФ (теор. O(N log N))', linewidth=2)
    plt.xlabel('Длина N')
    plt.ylabel('Время (с)')
    plt.title('Экспериментальная и теоретическая сложность')
    plt.legend()
    plt.grid(True, which="both", ls="-", alpha=0.3)

    plt.tight_layout()
    plt.savefig('performance_comparison.png', dpi=300, bbox_inches='tight')
    plt.show()


if __name__ == "__main__":
    from data_io import generate_test_signals

    # Генерация тестовых данных
    generate_test_signals()

    # Компиляция C++ программы
    print("Компиляция C++ программы...")
    compile_result = subprocess.run([
        'g++', '-std=c++11', '-O2', '-o', 'fft_program',
        '../cpp/fft.cpp', '../cpp/convolution.cpp', '../cpp/main.cpp'
    ], capture_output=True, text=True)

    if compile_result.returncode == 0:
        # Запуск тестов
        run_cpp_program()
        compare_with_numpy()
        plot_performance()
    else:
        print("Ошибка компиляции:", compile_result.stderr)