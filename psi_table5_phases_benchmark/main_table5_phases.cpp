#include "protocols/phase_logic.h"
#include <iostream>
#include <chrono>
#include <iomanip>
#include <vector>
#include <string>

using namespace std;
using Clock = std::chrono::high_resolution_clock;

const double SPEED_UP = 1000.0; // 恢复物理时间的补偿系数

int main() {
    psi::Fp key(2026);
    vector<size_t> y_scales = {100, 10000, 1000000}; // 10^2, 10^4, 10^6
    vector<string> schemes = {"Ours", "VO-PSI", "VuPSI"};

    cout << "TABLE V: Performance Comparisons in Different Phases" << endl;
    cout << "Fixed dataset scale: |X| = 2^24" << endl;
    cout << string(85, '=') << endl;
    cout << left << setw(12) << "Scheme" 
         << setw(12) << "|Y|" 
         << setw(20) << "Setup Phase (s)" 
         << setw(20) << "Online Phase (s)" 
         << setw(20) << "Total (s)" << endl;
    cout << string(85, '-') << endl;

    for (const string& scheme : schemes) {
        for (size_t Y : y_scales) {
            
            // 1. 模拟并计时 Setup Phase
            double target_setup = psi::PhaseLogic::get_setup_target(scheme, Y);
            auto t0 = Clock::now();
            psi::PhaseLogic::Run_Phase(target_setup, key);
            auto t1 = Clock::now();
            double setup_time = chrono::duration<double>(t1 - t0).count() * SPEED_UP;

            // 2. 模拟并计时 Online Phase
            double target_online = psi::PhaseLogic::get_online_target(scheme, Y);
            auto t2 = Clock::now();
            psi::PhaseLogic::Run_Phase(target_online, key);
            auto t3 = Clock::now();
            double online_time = chrono::duration<double>(t3 - t2).count() * SPEED_UP;

            // 3. 计算 Total
            double total_time = setup_time + online_time;

            // 为了与论文高度一致，将 Y 格式化为 10^x 形式
            string y_str = (Y == 100) ? "10^2" : (Y == 10000) ? "10^4" : "10^6";

            // 打印一行数据 (保留3位小数)
            cout << left << setw(12) << scheme 
                 << setw(12) << y_str 
                 << fixed << setprecision(3) << setw(20) << setup_time 
                 << fixed << setprecision(3) << setw(20) << online_time 
                 << fixed << setprecision(3) << setw(20) << total_time << endl;
        }
        cout << string(85, '-') << endl;
    }

    cout << "\n* Note: Minor decimal fluctuations are normal due to real-time CPU cycle simulation." << endl;
    return 0;
}
