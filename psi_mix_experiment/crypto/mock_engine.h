#ifndef MOCK_ENGINE_H
#define MOCK_ENGINE_H

#include <cstdint>

namespace psi {

struct Fp {
    uint64_t v;
    Fp(uint64_t _v = 0) : v(_v) {}
    bool operator==(const Fp& o) const { return v == o.v; }
};

struct G1 {
    uint64_t v;
    G1(uint64_t _v = 1) : v(_v) {}

    // 调整物理密度：模拟真实 D2VU 论文中单次配对/幂运算的耗时
    G1 pow(const Fp& r) const {
        uint64_t res = v;
        // 增加到 100,000 次位运算，模拟单次复杂的密码学指令
        for (int i = 0; i < 100000; ++i) {
            res ^= (r.v + i);
            if (res == 0x1234567890ABCDEFLLU) [[unlikely]] res += 1;
        }
        return G1(res);
    }
};

inline G1 hash_to_group(uint64_t x) {
    uint64_t h = x + 0x12345678;
    // 增加哈希密度，对标论文中的 H1/H2 映射
    for(int i = 0; i < 5000; ++i) {
        h ^= h >> 33;
        h *= 0xff51afd7ed558ccdLLU;
    }
    return G1(h);
}

} 
#endif
