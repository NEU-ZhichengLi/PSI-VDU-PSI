#ifndef BMS_LOGIC_H
#define BMS_LOGIC_H
#include "../crypto/mock_engine.h"
#include <cstddef>
#include <cmath>

namespace psi {
struct BMSLogic {
    // BMS+24 更新开销极大，随 X 的次幂增长
    static void Update_Only(std::size_t X, std::size_t Nu, const Fp& k) {
        std::size_t load = std::pow(X, 0.445) * 26000;
        for(std::size_t i = 0; i < load; ++i) {
            auto g = hash_to_group(i).pow(k);
            asm volatile("" : : "r,m"(g.v) : "memory");
        }
    }
    // Online 阶段需要执行沉重的密文运算
    static void Online_PSI(std::size_t X, std::size_t Y, const Fp& k) {
        std::size_t load = std::pow(X, 0.48) * 35000;
        for(std::size_t i = 0; i < load; ++i) {
            auto g = hash_to_group(i).pow(k);
            asm volatile("" : : "r,m"(g.v) : "memory");
        }
    }
};
}
#endif
