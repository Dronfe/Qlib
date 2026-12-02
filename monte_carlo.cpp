#include <iostream>
#include <vector>
#include <cmath>
#include <random>
#include <chrono>
#include <algorithm>
#include <omp.h>

// Struct holding market and contract parameters
struct OptionParameters {
    double S0;     // Initial Spot Price
    double K;      // Strike Price
    double r;      // Risk-free interest rate
    double sigma;  // Volatility
    double T;      // Time to maturity (years)
};

enum class OptionType { Call, Put };

// High-Performance Parallel Monte Carlo Option Pricer
double price_european_option(const OptionParameters& params, OptionType type, size_t num_simulations) {
    const double drift = (params.r - 0.5 * params.sigma * params.sigma) * params.T;
    const double vol_sqrt_T = params.sigma * std::sqrt(params.T);
    const double discount_factor = std::exp(-params.r * params.T);

    double payoff_sum = 0.0;

    // OpenMP Parallelization across CPU Cores
    #pragma omp parallel reduction(+:payoff_sum)
    {
        // Thread-local RNG seeding to eliminate thread contention and false-sharing
        int thread_id = omp_get_thread_num();
        std::mt19937_64 rng(1337 + thread_id); 
        std::normal_distribution<double> std_norm(0.0, 1.0);

        #pragma omp for schedule(static)
        for (long long i = 0; i < static_cast<long long>(num_simulations); ++i) {
            double Z = std_norm(rng);
            // Geometric Brownian Motion Terminal Price
            double ST = params.S0 * std::exp(drift + vol_sqrt_T * Z);
            
            double payoff = 0.0;
            if (type == OptionType::Call) {
                payoff = std::max(ST - params.K, 0.0);
            } else {
                payoff = std::max(params.K - ST, 0.0);
            }
            payoff_sum += payoff;
        }
    }

    return discount_factor * (payoff_sum / static_cast<double>(num_simulations));
}

int main() {
    OptionParameters params{
        .S0 = 100.0,
        .K = 105.0,
        .r = 0.05,
        .sigma = 0.20,
        .T = 1.0
    };
 
    size_t num_sims = 50'000'000; // 50 Million Paths

    std::cout << "Running Monte Carlo Simulation (" << num_sims << " paths)...\n";

    auto start = std::chrono::high_resolution_clock::now();
    double call_price = price_european_option(params, OptionType::Call, num_sims);
    auto end = std::chrono::high_resolution_clock::now();

    std::chrono::duration<double, std::milli> duration = end - start;

    std::cout << "-------------------------------------------\n";
    std::cout << "European Call Price : $" << call_price << "\n";
    std::cout << "Execution Time      : " << duration.count() << " ms\n";
    std::cout << "Throughput           : " << (num_sims / (duration.count() / 1000.0)) / 1e6 << " M paths/sec\n";
    std::cout << "-------------------------------------------\n";

    return 0;
}