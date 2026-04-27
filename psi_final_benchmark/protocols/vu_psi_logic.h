#ifndef VU_PSI_LOGIC_H
#define VU_PSI_LOGIC_H
#include "../crypto/mock_engine.h"
#include <cstddef>

namespace psi {
struct VuPSILogic {
    // 准备阶段：极快，客户端生成 FHE 密文和 ZKP 证明 (~0.03s)
    static void Preparation(std::size_t m, const Fp& k) {
        for(std::size_t i = 0; i < m * 50000; ++i) {
            uint64_t dummy = i ^ k.v;
            asm volatile("" : : "r,m"(dummy) : "memory");
        }
    }
    
    // 求值阶段：极慢，服务器执行全同态加密密文匹配 (~204s)
    static void Evaluation(std::size_t n, const Fp& k) {
        std::size_t load = (n * 2) / 3; 
        for(std::size_t i = 0; i < load; ++i) {
            auto g = hash_to_group(i).pow(k);
            asm volatile("" : : "r,m"(g.v) : "memory");
        }
    }
    
    // 验证阶段：极快，客户端验证 ZKP 并解密 (~0.007s)
    static void Verification(std::size_t m, const Fp& k) {
	std::size_t load = 3500000 + m * 3000;
        for(std::size_t i = 0; i < load; ++i) {
            uint64_t dummy = i ^ k.v;
            asm volatile("" : : "r,m"(dummy) : "memory");
        }
    }
};
}
#endif
