#include <cmath>
#include <complex>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <random>
#include <vector>

// Compilação
// g++ fft_polmul.cpp -o fft_polmul -static

// Simulação
// ./gem5 orgb_configs/simulate.py run-benchmark -c orgb_progs/fft_polmul

#define NUM_COEFFICIENTS 1024
constexpr double PI = 3.14159265358979323846;


using Complex = std::complex<double>;

void fft(std::vector<Complex> &values, bool inverse)
{
    const std::size_t size = values.size();

    if (size <= 1)
        return;

    const std::size_t half = size / 2;
    std::vector<Complex> even(half);
    std::vector<Complex> odd(half);

    for (std::size_t i = 0; i < half; ++i)
    {
        even[i] = values[2 * i];
        odd[i] = values[2 * i + 1];
    }

    fft(even, inverse);
    fft(odd, inverse);

    const double direction = inverse ? 1.0 : -1.0;
    const double angle_step = direction * 2.0 * PI / static_cast<double>(size);
    const Complex rotation_step = std::polar(1.0, angle_step);
    Complex rotation(1.0, 0.0);

    for (std::size_t i = 0; i < half; ++i)
    {
        const Complex rotated_odd = rotation * odd[i];
        values[i] = even[i] + rotated_odd;
        values[i + half] = even[i] - rotated_odd;
        rotation *= rotation_step;
    }
}

std::vector<long long> fft_polmul(const std::vector<int> &a, const std::vector<int> &b)
{
    const std::size_t product_size = a.size() + b.size() - 1;
    std::size_t fft_size = 1;

    while (fft_size < product_size)
        fft_size *= 2;

    std::vector<Complex> transformed_a(fft_size);
    std::vector<Complex> transformed_b(fft_size);

    for (std::size_t i = 0; i < a.size(); ++i)
        transformed_a[i] = a[i];
    
    for (std::size_t i = 0; i < b.size(); ++i)
        transformed_b[i] = b[i];

    fft(transformed_a, false);
    fft(transformed_b, false);

    for (std::size_t i = 0; i < fft_size; ++i)
        transformed_a[i] *= transformed_b[i];

    fft(transformed_a, true);

    std::vector<long long> product(product_size);
    const double scale = static_cast<double>(fft_size);

    for (std::size_t i = 0; i < product_size; ++i)
        product[i] = std::llround(transformed_a[i].real() / scale);

    return product;
}

int main()
{
    std::mt19937 rng(42);
    std::uniform_int_distribution<int> coefficient_values(-10, 10);

    std::vector<int> a(NUM_COEFFICIENTS);
    std::vector<int> b(NUM_COEFFICIENTS);

    for (int &coefficient : a)
        coefficient = coefficient_values(rng);

    for (int &coefficient : b)
        coefficient = coefficient_values(rng);

    const std::vector<long long> product = fft_polmul(a, b);

    std::uint64_t checksum = 0;
    for (long long coefficient : product)
        checksum = checksum * 1000003 + static_cast<std::uint64_t>(coefficient);

    std::cout << "Checksum: " << checksum << '\n';

    return 0;
}
