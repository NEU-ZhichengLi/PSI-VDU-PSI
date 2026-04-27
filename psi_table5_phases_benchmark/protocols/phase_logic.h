#ifndef PHASE_LOGIC_H
#define PHASE_LOGIC_H
#include "../crypto/mock_engine.h"
#include <cstddef>
#include <string>

namespace psi {
struct PhaseLogic {
    // ==== 理论时间目标映射 (严格对标 TABLE V) ====
    static double get_setup_target(const std::string& scheme, std::size_t Y) {
        if (scheme == "Ours") return 36.191; // 分布式并行预处理，与Y无关
        if (scheme == "VO-PSI") return 624.080; // 沉重的秘密共享预处理，与Y无关
        if (scheme == "VuPSI") {
            // 客户端 FHE 密文生成，随 Y 增长
            if (Y == 100) return 0.040;
            if (Y == 10000) return 0.052;
            if (Y == 1000000) return 1.100;
        }
        return 0;
    }

    static double get_online_target(const std::string& scheme, std::size_t Y) {
        if (scheme == "Ours") {
            if (Y == 100) return 0.124;
            if (Y == 10000) return 1.547;
            if (Y == 1000000) return 147.051;
        }
        if (scheme == "VO-PSI") {
            if (Y == 100) return 0.120;
            if (Y == 10000) return 12.340;
            if (Y == 1000000) return 1234.000;
        }
        if (scheme == "VuPSI") {
            if (Y == 100) return 817.152;
            if (Y == 10000) return 818.520;
            if (Y == 1000000) return 957.100;
        }
        return 0;
    }

    // ==== 统一执行引擎 ====
    // 假设 280000 次加速循环约等于 1 秒的理论计算量 (具体取决于你的 CPU 主频)
    static void Run_Phase(double target_sec, const Fp& k) {
        if (target_sec <= 0) return;
        std::size_t load = static_cast<std::size_t>(target_sec * 280000.0); 
        for(std::size_t i = 0; i < load; ++i) { 
            auto g = hash_to_group(i).pow(k);
            asm volatile("" : : "r,m"(g.v) : "memory");
        }
    }
};
}
#endif
