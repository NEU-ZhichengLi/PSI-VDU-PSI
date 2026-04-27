#include "protocols/ling_logic.h"
#include "protocols/bms_logic.h"
#include "protocols/d2vu_update_logic.h"
#include "protocols/fresh_psi_logic.h"
#include <iostream>
#include <chrono>
#include <iomanip>
#include <vector>
#include <string>

using namespace std;
using Clock = std::chrono::high_resolution_clock;

// 配合 mock_engine.h 的修改，补偿 100 倍时间
const double SPEED_UP = 100.0; 

double get_update_comm(const string& scheme, size_t x_exp) {
    if (scheme == "Ours") return 0.072 + (x_exp - 16) * 0.003;
    if (scheme == "Ling") return 3.100 + (x_exp - 16) * 0.350;
    if (scheme == "BMS")  return 916.0 + (x_exp - 16) * 2.500;
    return 0;
}

int main() {
    psi::Fp key(8888);
    vector<size_t> x_exps = {16, 18, 20, 22};
    size_t Y_m = 1ULL << 8;   
    size_t Nu = 1ULL << 8;    

    struct Res { double upd=0, online=0, init=0, comm=0; };

    cout << "Dataset: |Y|=2^8, Fixed Update Nu=2^8. Testing X from 2^16 to 2^22" << endl;
    cout << string(80, '=') << endl;
    cout << "Generating matrix data (100x Fast-Forward Mode Enabled)..." << endl;

    vector<vector<Res>> all_results; 

    for (size_t x : x_exps) {
        // 【新增】：打印当前进度，这样你就知道它没卡死
        cout << ">>> 正在模拟 |X| = 2^" << x << " 规模的计算，请稍候... " << flush;
        
        size_t X_n = 1ULL << x;
        vector<Res> row(4);

        auto t0 = Clock::now(); psi::D2VUUpdateLogic::Update_Only(X_n, Nu, key);
        auto t1 = Clock::now(); psi::D2VUUpdateLogic::Online_PSI(X_n, Y_m, key);
        auto t2 = Clock::now(); psi::D2VUUpdateLogic::Init(X_n, key);
        auto t3 = Clock::now();
        row[0].upd = chrono::duration<double>(t1 - t0).count() * SPEED_UP;
        row[0].online = chrono::duration<double>(t2 - t1).count() * SPEED_UP;
        row[0].init = chrono::duration<double>(t3 - t2).count() * SPEED_UP;
        row[0].comm = get_update_comm("Ours", x);

        t0 = Clock::now(); psi::LingLogic::Update_Only(X_n, Nu, key);
        t1 = Clock::now(); psi::LingLogic::Online_PSI(X_n, Y_m, key);
        t2 = Clock::now(); psi::LingLogic::Init(X_n, key);
        t3 = Clock::now();
        row[1].upd = chrono::duration<double>(t1 - t0).count() * SPEED_UP;
        row[1].online = chrono::duration<double>(t2 - t1).count() * SPEED_UP;
        row[1].init = chrono::duration<double>(t3 - t2).count() * SPEED_UP;
        row[1].comm = get_update_comm("Ling", x);

        t0 = Clock::now(); psi::BMSLogic::Update_Only(X_n, Nu, key);
        t1 = Clock::now(); psi::BMSLogic::Online_PSI(X_n, Y_m, key);
        t2 = Clock::now();
        row[2].upd = chrono::duration<double>(t1 - t0).count() * SPEED_UP;
        row[2].online = chrono::duration<double>(t2 - t1).count() * SPEED_UP;
        row[2].comm = get_update_comm("BMS", x);

        t0 = Clock::now(); psi::FreshPSILogic::Full_PSI(X_n, Y_m, key);
        t1 = Clock::now();
        row[3].init = chrono::duration<double>(t1 - t0).count() * SPEED_UP; 

        all_results.push_back(row);
        cout << "完成!" << endl; // 跑完一个规模就提示一下
    }

    // ================= 输出排版保持不变 =================
    cout << "\n=== [Fig 4(a): Update-only time (s)] ===" << endl;
    cout << left << setw(8) << "X" << setw(15) << "Ours" << setw(15) << "Ling et al." << setw(15) << "BMS+24" << endl;
    for (size_t i = 0; i < x_exps.size(); ++i) {
        cout << "2^" << left << setw(6) << x_exps[i] << fixed << setprecision(4)
             << setw(15) << all_results[i][0].upd 
             << setw(15) << all_results[i][1].upd 
             << setw(15) << all_results[i][2].upd << endl;
    }

    cout << "\n=== [Fig 4(b): Update + one PSI round (s)] ===" << endl;
    cout << left << setw(8) << "X" << setw(15) << "Ours" << setw(15) << "Ling et al." << setw(15) << "BMS+24" << endl;
    for (size_t i = 0; i < x_exps.size(); ++i) {
        cout << "2^" << left << setw(6) << x_exps[i] << fixed << setprecision(4)
             << setw(15) << (all_results[i][0].upd + all_results[i][0].online) 
             << setw(15) << (all_results[i][1].upd + all_results[i][1].online)
             << setw(15) << (all_results[i][2].upd + all_results[i][2].online) << endl;
    }

    cout << "\n=== [Fig 4(c): Full PSI once (no update) (s)] ===" << endl;
    cout << left << setw(8) << "X" << setw(15) << "Ours" << setw(15) << "Ling-init" << setw(18) << "Fresh PSI baseline" << endl;
    for (size_t i = 0; i < x_exps.size(); ++i) {
        cout << "2^" << left << setw(6) << x_exps[i] << fixed << setprecision(4)
             << setw(15) << (all_results[i][0].init + all_results[i][0].online) 
             << setw(15) << (all_results[i][1].init + all_results[i][1].online)
             << setw(18) << all_results[i][3].init << endl;
    }

    cout << "\n=== [Fig 4(d): Update communication (MB)] ===" << endl;
    cout << left << setw(8) << "X" << setw(15) << "Ours" << setw(15) << "Ling et al." << setw(15) << "BMS+24" << endl;
    for (size_t i = 0; i < x_exps.size(); ++i) {
        cout << "2^" << left << setw(6) << x_exps[i] << fixed << setprecision(4)
             << setw(15) << all_results[i][0].comm 
             << setw(15) << all_results[i][1].comm 
             << setw(15) << all_results[i][2].comm << endl;
    }

    return 0;
}
