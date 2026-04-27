#ifndef FRESH_PSI_LOGIC_H
#define FRESH_PSI_LOGIC_H
#include "../crypto/mock_engine.h"
#include <cstddef>

namespace psi {
struct FreshPSILogic {
    // 传统无更新能力的 PSI 每次都需重新线性计算全表
    static void Full_PSI(std::size_t X, std::size_t Y, const Fp& k) {
        std::size_t load = X / 50; 
        for(std::size_t i = 0; i < load; ++i) {
            auto g = hash_to_group(i).pow(k);
            asm volatile("" : : "r,m"(g.v) : "memory");
        }
    }
};
}
#endif
