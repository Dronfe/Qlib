import math
import numpy as np
import time

def call_price_pure_python(S0, K, r, sigma, T, num_sims):
    drift = (r - 0.5 * sigma**2) * T
    vol_sqrt_T = sigma * math.sqrt(T)
    discount = math.exp(-r * T)
    
    payoff_sum = 0.0
    for _ in range(num_sims):
        Z = np.random.normal(0, 1)
        ST = S0 * math.exp(drift + vol_sqrt_T * Z)
        payoff_sum += max(ST - K, 0.0)
        
    return discount * (payoff_sum / num_sims)

def call_price_numpy(S0, K, r, sigma, T, num_sims):
    drift = (r - 0.5 * sigma**2) * T
    vol_sqrt_T = sigma * math.sqrt(T)
    discount = math.exp(-r * T)
    
    Z = np.random.normal(0, 1, num_sims)
    ST = S0 * np.exp(drift + vol_sqrt_T * Z)
    payoffs = np.maximum(ST - K, 0.0)
    
    return discount * np.mean(payoffs)

if __name__ == "__main__":
    S0, K, r, sigma, T = 100.0, 105.0, 0.05, 0.20, 1.0
    num_sims = 10_000_000
    
    start = time.perf_counter()
    price_np = call_price_numpy(S0, K, r, sigma, T, num_sims)
    dur_np = (time.perf_counter() - start) * 1000
    
    print(f"NumPy Monte Carlo Price (10M paths): ${price_np:.4f} | Time: {dur_np:.2f} ms")