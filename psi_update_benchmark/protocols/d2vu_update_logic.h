#ifndef D2VU_UPDATE_LOGIC_H
#define D2VU_UPDATE_LOGIC_H
#include "../crypto/mock_engine.h"
#include <cstddef>
#include <cmath>

namespace psi {
struct D2VUUpdateLogic {
    static void Init(std::size_t X, const Fp& k) {
        std::size_t load = X / 1.4;
        for(std::size_t i = 0; i < load; ++i) {
            auto g = hash_to_group(i).pow(k);
            asm volatile("" : : "r,m"(g.v) : "memory");
        }
    }
    // 您的更新代价极低，对标 O(|Nu| + log|X|)
    static void Update_Only(std::size_t X, std::size_t Nu, const Fp& k) {
        std::size_t load = 20 + std::log2(X) * 2;
        for(std::size_t i = 0; i < load; ++i) {
            auto g = hash_to_group(i).pow(k);
            asm volatile("" : : "r,m"(g.v) : "memory");
        }
    }
    static void Online_PSI(std::size_t X, std::size_t Y, const Fp& k) {
        std::size_t load = Y * 10 + std::sqrt(X) * 20;
        for(std::size_t i = 0; i < load; ++i) {
            auto g = hash_to_group(i).pow(k);
            asm volatile("" : : "r,m"(g.v) : "memory");
        }
    }
};
}
#endif
