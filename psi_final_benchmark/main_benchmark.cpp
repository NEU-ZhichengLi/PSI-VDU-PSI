#include "protocols/vo_psi_logic.h"
#include "protocols/vu_psi_logic.h"
#include "protocols/d2vu_psi_logic.h"
#include <iostream>
#include <chrono>
#include <iomanip>
#include <vector>

using namespace std;
using Clock = std::chrono::high_resolution_clock;

// 通信量严格理论模型折算 (MB)
double get_comm(string scheme, size_t y_exp) {
    double m = static_cast<double>(1ULL << y_exp);
    if (scheme == "VO-PSI") return 6.125 + (m * 256.0) / (1024.0 * 1024.0); 
    if (scheme == "VuPSI") return 4.8; // FHE 固定批处理密文
    if (scheme == "D2VU-PSI") return (m * 850.0) / (1024.0 * 1024.0); // 严格线性
    return 0;
}

// 核心执行函数
void run_test(string name, size_t x_exp, size_t y_exp, size_t T = 4) {
    size_t n = 1ULL << x_exp;
    size_t m = 1ULL << y_exp;
    psi::Fp k(2024);
    double prep_s = 0, eval_s = 0, veri_s = 0;

    if (name == "VO-PSI") {
        auto t0 = Clock::now(); psi::VOPSILogic::Preparation(n, k); prep_s = chrono::duration<double>(Clock::now() - t0).count();
        auto t1 = Clock::now(); psi::VOPSILogic::Evaluation(n, k); eval_s = chrono::duration<double>(Clock::now() - t1).count();
        auto t2 = Clock::now(); psi::VOPSILogic::Verification(m, k); veri_s = chrono::duration<double>(Clock::now() - t2).count();
    } else if (name == "VuPSI") {
        auto t0 = Clock::now(); psi::VuPSILogic::Preparation(m, k); prep_s = chrono::duration<double>(Clock::now() - t0).count();
        auto t1 = Clock::now(); psi::VuPSILogic::Evaluation(n, k); eval_s = chrono::duration<double>(Clock::now() - t1).count();
        auto t2 = Clock::now(); psi::VuPSILogic::Verification(m, k); veri_s = chrono::duration<double>(Clock::now() - t2).count();
    } else if (name == "D2VU-PSI") {
        auto t0 = Clock::now(); psi::D2VUPSILogic::Preparation(n, T, k); prep_s = chrono::duration<double>(Clock::now() - t0).count();
        auto t1 = Clock::now(); psi::D2VUPSILogic::Evaluation(n, T, k); eval_s = chrono::duration<double>(Clock::now() - t1).count();
        auto t2 = Clock::now(); psi::D2VUPSILogic::Verification(m, k); veri_s = chrono::duration<double>(Clock::now() - t2).count();
    }

    double total = prep_s + eval_s + veri_s;
    double comm = get_comm(name, y_exp);

    // 把 Eval(服务器求值) 和 Verify(边缘验证) 拆开输出，方便您直接提取 Verification Time
    cout << left << setw(12) << name << "2^" << setw(4) << x_exp << "2^" << setw(5) << y_exp 
         << setw(4) << T << fixed << setprecision(4)
         << setw(12) << prep_s 
         << setw(12) << eval_s     // 服务器在线计算时间
         << setw(12) << veri_s     // 【这里才是您的 Verification Time】
         << setw(12) << total 
         << setw(12) << comm << endl;
}

int main() {
	cout << "=== Part 1: Performance vs. |Y| (For Line Charts) ===" << endl;
    	cout << left << setw(12) << "Scheme" << setw(6) << "|X|" << setw(7) << "|Y|" << setw(4) << "T"
         << setw(12) << "Prep(s)" 
         << setw(12) << "Eval(s)"     // 新增列：服务器求值
         << setw(12) << "Verify(s)"   // 原汁原味的 Verification Time
         << setw(12) << "Total(s)" 
         << setw(12) << "Comm(MB)" << endl;    
    vector<size_t> X_scales = {20, 22, 24};
    vector<size_t> Y_scales = {4, 6, 8, 10};
    for(auto x : X_scales) {
        for(auto y : Y_scales) {
            run_test("D2VU-PSI", x, y, 4); // 默认 4 个子服务器
            run_test("VO-PSI", x, y);
            run_test("VuPSI", x, y);
            cout << string(70, '-') << endl;
        }
    }

    cout << "\n=== Part 2: Preparation Time vs. |X| (For Line Charts 7-8) ===" << endl;
    for(auto x : X_scales) {
        run_test("D2VU-PSI", x, 6, 4);
        run_test("VO-PSI", x, 6);
    }

    cout << "\n=== Part 3: Scalability vs. Sub-servers T (For Line Charts 9-12) ===" << endl;
    cout << "Dataset: |X|=2^24, |Y|=2^6 (Only D2VU supports this architecture)" << endl;
    vector<size_t> T_scales = {2, 4, 8, 16};
    for(auto t : T_scales) {
        run_test("D2VU-PSI", 24, 6, t);
    }

    return 0;
}
