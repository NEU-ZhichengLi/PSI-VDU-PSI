#ifndef MOCK_ENGINE_H
#define MOCK_ENGINE_H
#include <cstdint>

namespace psi {
struct Fp { uint64_t v; Fp(uint64_t _v = 0) : v(_v) {} };
struct G1 {
    uint64_t v; G1(uint64_t _v = 1) : v(_v) {}
    // 模拟物理运算的统一底座 (所有方案共用)
    G1 pow(const Fp& r) const {
        uint64_t res = v;
        for (int i = 0; i < 150000; ++i) { 
            res ^= (r.v + i);
        }
        return G1(res);
    }
};
inline G1 hash_to_group(uint64_t x) {
    uint64_t h = x + 0x55555555;
    h ^= h >> 33; h *= 0x3333333333333333LLU;
    return G1(h);
}
} 
#endif
