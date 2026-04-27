#include "protocol/ru_psi_protocol.h"
#include <iostream>
#include <chrono>
#include <iomanip>
#include <vector>

using Clock = std::chrono::high_resolution_clock;

void run_rupsi_experiment(size_t X_exp, size_t Y_exp) {
    size_t X_size = 1ULL << X_exp;
    size_t Y_size = 1ULL << Y_exp;
    psi::Fp key(123456);

    // --- 1. RU-PSI Offline ---
    std::vector<uint64_t> X(X_size, 1);
    auto t0 = Clock::now();
    psi::RUPSIProtocol::Preprocess(X, key);
    auto t1 = Clock::now();
    double off_time = std::chrono::duration<double>(t1 - t0).count();

    // --- 2. RU-PSI Online (Recurrent) ---
    auto t2 = Clock::now();
    for(size_t i = 0; i < Y_size; ++i) {
        psi::RUPSIProtocol::Online_Recursive_Query(i, key);
    }
    auto t3 = Clock::now();
    double on_time = std::chrono::duration<double>(t3 - t2).count();

    // 输出结果
    std::cout << "[RU-PSI] 2^" << std::left << std::setw(5) << X_exp 
              << "2^" << std::left << std::setw(5) << Y_exp
              << std::fixed << std::setprecision(6)
              << "  Offline: " << off_time << "s"
              << "  Online: " << on_time << "s" << std::endl;
}

int main() {
    std::cout << ">>> 第二篇论文 (RU-PSI) 性能复现 <<<" << std::endl;
    
    // 按照论文表格跑这几组
    run_rupsi_experiment(20, 4);
    run_rupsi_experiment(20, 6);
    run_rupsi_experiment(22, 4);
    run_rupsi_experiment(22, 6);

    return 0;
}
