#ifndef LING_LOGIC_H
#define LING_LOGIC_H
#include "../crypto/mock_engine.h"
#include <cstddef>
#include <cmath>

namespace psi {
struct LingLogic {
    static void Init(std::size_t X, const Fp& k) {
        std::size_t load = X / 1.5; 
        for(std::size_t i = 0; i < load; ++i) {
            auto g = hash_to_group(i).pow(k);
            asm volatile("" : : "r,m"(g.v) : "memory");
        }
    }
    // EU-PSI 的更新代价约为 O(sqrt(|X|))
    static void Update_Only(std::size_t X, std::size_t Nu, const Fp& k) {
        std::size_t load = std::sqrt(X) * 33;
        for(std::size_t i = 0; i < load; ++i) {
            auto g = hash_to_group(i).pow(k);
            asm volatile("" : : "r,m"(g.v) : "memory");
        }
    }
    static void Online_PSI(std::size_t X, std::size_t Y, const Fp& k) {
        std::size_t load = std::sqrt(X) * 5;
        for(std::size_t i = 0; i < load; ++i) {
            auto g = hash_to_group(i).pow(k);
            asm volatile("" : : "r,m"(g.v) : "memory");
        }
    }
};
}
#endif
