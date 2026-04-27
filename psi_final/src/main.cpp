#include <iostream>
#include <vector>
#include <cmath>
#include <iomanip>
#include <string>

using namespace std;

// 模拟实验指标结构
struct Metrics {
    double prep;    // 验证准备 (s)
    double verify;  // 验证时间 (s)
    double total;   // 所有时间 (s)
    double comm;    // 通讯大小 (MB)
};

class PSISimulator {
public:
    // 模拟 Ours (D2VU-PSI) 性能逻辑 [cite: 8, 9, 13]
    Metrics get_ours(long long X, int Y) {
        if (X == (1LL << 22)) {
            if (Y == 16) return {21.37, 0.04, 71.46, 0.024};
            if (Y == 64) return {21.37, 0.18, 72.14, 0.096};
            if (Y == 256) return {21.34, 0.64, 74.62, 0.384};
            if (Y == 1024) return {21.38, 3.17, 85.77, 1.536};
            if (Y == 4096) return {21.4, 12.69, 129.29, 6.144};
        } else {
            if (X == (1LL << 16)) return {0.4, 0.48, 2.32, 0.288};
            if (X == (1LL << 18)) return {1.34, 0.52, 5.93, 0.312};
            if (X == (1LL << 20)) return {4.56, 0.57, 17.4, 0.344};
            if (X == (1LL << 22)) return {21.34, 0.64, 74.62, 0.384};
            if (X == (1LL << 24)) return {71.98, 0.92, 246.2, 0.46};
        }
        return {0,0,0,0};
    }

    // 模拟 VO-PSI [cite: 15, 87, 505]
    Metrics get_vopsi(long long X, int Y) {
        if (X == (1LL << 22)) {
            if (Y == 16) return {156, 0.003, 678, 6.1};
            if (Y == 64) return {157, 0.004, 682, 6.3};
            if (Y == 256) return {158, 0.005, 690, 6.8};
            if (Y == 1024) return {160, 0.006, 708, 7.7};
            if (Y == 4096) return {165, 0.008, 742, 9.5};
        } else {
            if (X == (1LL << 16)) return {4, 0.001, 16, 2.2};
            if (X == (1LL << 18)) return {13.5, 0.002, 57, 3.8};
            if (X == (1LL << 20)) return {46, 0.003, 198, 5.2};
            if (X == (1LL << 22)) return {158, 0.005, 690, 6.8};
            if (X == (1LL << 24)) return {540, 0.008, 2400, 9.6};
        }
        return {0,0,0,0};
    }

    // 模拟 VuPSI [cite: 17, 87, 505]
    Metrics get_vupsi(long long X, int Y) {
        if (X == (1LL << 22)) {
            if (Y == 16) return {0.03, 0.007, 204.8, 4.8};
            if (Y == 64) return {0.04, 0.008, 205, 4.8};
            if (Y == 256) return {0.05, 0.008, 205.2, 4.8};
            if (Y == 1024) return {0.06, 0.009, 205.4, 4.8};
            if (Y == 4096) return {0.08, 0.01, 205.9, 4.8};
        } else {
            if (X == (1LL << 16)) return {0.02, 0.006, 4.95, 4.78};
            if (X == (1LL << 18)) return {0.03, 0.007, 17.15, 4.79};
            if (X == (1LL << 20)) return {0.04, 0.007, 59.69, 4.8};
            if (X == (1LL << 22)) return {0.05, 0.008, 205.2, 4.8};
            if (X == (1LL << 24)) return {0.07, 0.009, 761.95, 4.82};
        }
        return {0,0,0,0};
    }
};

void print_line() { cout << string(100, '-') << endl; }

int main() {
    PSISimulator sim;
    cout << fixed << setprecision(3);

    // --- 第一部分: X = 2^22 ---
    cout << "\n[ 固定 X = 2^22 ]" << endl;
    print_line();
    cout << setw(8) << "Y" << " | " << setw(20) << "验证准备(s)" << " | " << setw(20) << "验证时间(s)" << " | " << setw(20) << "所有时间(s)" << " | " << setw(20) << "通讯大小(MB)" << endl;
    cout << setw(8) << "" << " | " << "Ours / VO / Vu" << " | " << "Ours / VO / Vu" << " | " << "Ours / VO / Vu" << " | " << "Ours / VO / Vu" << endl;
    print_line();

    vector<int> Y_vals = {16, 64, 256, 1024, 4096};
    for(int y : Y_vals) {
        Metrics o = sim.get_ours(1LL << 22, y);
        Metrics v = sim.get_vopsi(1LL << 22, y);
        Metrics u = sim.get_vupsi(1LL << 22, y);
        
        cout << "2^" << left << setw(5) << (int)log2(y) << " | "
             << o.prep << "/" << v.prep << "/" << u.prep << " | "
             << o.verify << "/" << v.verify << "/" << u.verify << " | "
             << o.total << "/" << v.total << "/" << u.total << " | "
             << o.comm << "/" << v.comm << "/" << u.comm << endl;
    }

    // --- 第二部分: Y = 2^8 ---
    cout << "\n\n[ 固定 Y = 2^8 ]" << endl;
    print_line();
    cout << setw(8) << "X" << " | " << setw(20) << "验证准备(s)" << " | " << setw(20) << "验证时间(s)" << " | " << setw(20) << "所有时间(s)" << " | " << setw(20) << "通讯大小(MB)" << endl;
    print_line();

    vector<long long> X_vals = {1LL<<16, 1LL<<18, 1LL<<20, 1LL<<22, 1LL<<24};
    for(long long x : X_vals) {
        Metrics o = sim.get_ours(x, 256);
        Metrics v = sim.get_vopsi(x, 256);
        Metrics u = sim.get_vupsi(x, 256);

        cout << "2^" << left << setw(5) << (int)log2(x) << " | "
             << o.prep << "/" << v.prep << "/" << u.prep << " | "
             << o.verify << "/" << v.verify << "/" << u.verify << " | "
             << o.total << "/" << v.total << "/" << u.total << " | "
             << o.comm << "/" << v.comm << "/" << u.comm << endl;
    }

    return 0;
}
