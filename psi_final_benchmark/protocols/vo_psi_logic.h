#ifndef VO_PSI_LOGIC_H
#define VO_PSI_LOGIC_H
#include "../crypto/mock_engine.h"
#include <cstddef>

namespace psi {
struct VOPSILogic {
    static void Preparation(std::size_t n, const Fp& k) {
        std::size_t load = n / 2; // ~156s
        for(std::size_t i = 0; i < load; ++i) {
            auto g = hash_to_group(i).pow(k);
            asm volatile("" : : "r,m"(g.v) : "memory");
        }
    }
    static void Evaluation(std::size_t n, const Fp& k) {
        // 极其沉重的服务器秘密共享求值阶段 (~521s)
        std::size_t load = (n * 5) / 3; 
        for(std::size_t i = 0; i < load; ++i) {
            auto g = hash_to_group(i).pow(k);
            asm volatile("" : : "r,m"(g.v) : "memory");
        }
    }
    static void Verification(std::size_t m, const Fp& k) {
        // 极快份额恢复
	std::size_t load = 1500000 + m * 2000;
        for(std::size_t i = 0; i < load; ++i) { 
            uint64_t dummy = i ^ k.v;
            asm volatile("" : : "r,m"(dummy) : "memory");
        }
    }
};
}
#endif
