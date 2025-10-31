import numpy as np
import matplotlib.pyplot as plt
import time


def analyze_convolution_performance():
    """Анализ производительности свертки"""
    print("\n=== АНАЛИЗ ПРОИЗВОДИТЕЛЬНОСТИ СВЕРТКИ ===")

    sizes = [2 ** n for n in range(6, 13)]
    fixed_size = 512

    # Случай 1: Одна последовательность фиксирована
    print("Случай 1: Одна последовательность фиксирована (длина = 512)")
    times_direct_fixed = []
    times_fft_fixed = []

    for N in sizes:
        # Имитация времени выполнения (в реальности - из C++)
        time_direct = (fixed_size * N) * 1e-7
        time_fft = ((fixed_size + N) * np.log2(fixed_size + N)) * 1e-6

        times_direct_fixed.append(time_direct)
        times_fft_fixed.append(time_fft)

        print(f"N={N}: Прямая={time_direct:.4f}с, БПФ={time_fft:.4f}с")

    # Случай 2: Обе последовательности одинаковой длины
    print("\nСлучай 2: Последовательности равной длины")
    times_direct_equal = []
    times_fft_equal = []

    for N in sizes:
        time_direct = (N * N) * 1e-7
        time_fft = ((2 * N) * np.log2(2 * N)) * 1e-6

        times_direct_equal.append(time_direct)
        times_fft_equal.append(time_fft)

        print(f"N={N}: Прямая={time_direct:.4f}с, БПФ={time_fft:.4f}с")

    # Построение графиков
    plt.figure(figsize=(12, 5))

    plt.subplot(1, 2, 1)
    plt.loglog(sizes, times_direct_fixed, 'o-', label='Прямая (фикс.)', linewidth=2)
    plt.loglog(sizes, times_fft_fixed, 's-', label='БПФ (фикс.)', linewidth=2)
    plt.xlabel('Длина второй последовательности')
    plt.ylabel('Время (с)')
    plt.title('Свертка: одна последовательность фиксирована')
    plt.legend()
    plt.grid(True, which="both", ls="-", alpha=0.3)

    plt.subplot(1, 2, 2)
    plt.loglog(sizes, times_direct_equal, 'o-', label='Прямая (равные)', linewidth=2)
    plt.loglog(sizes, times_fft_equal, 's-', label='БПФ (равные)', linewidth=2)
    plt.xlabel('Длина последовательностей')
    plt.ylabel('Время (с)')
    plt.title('Свертка: последовательности равной длины')
    plt.legend()
    plt.grid(True, which="both", ls="-", alpha=0.3)

    plt.tight_layout()
    plt.savefig('convolution_performance.png', dpi=300, bbox_inches='tight')
    plt.show()


def main_analysis():
    """Основной анализ"""
    analyze_convolution_performance()


if __name__ == "__main__":
    main_analysis()