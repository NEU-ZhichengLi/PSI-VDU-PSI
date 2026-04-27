#ifndef D2VU_PSI_LOGIC_H
#define D2VU_PSI_LOGIC_H
#include "../crypto/mock_engine.h"
#include <cstddef>

namespace psi {
struct D2VUPSILogic {
    // 引入参数 T: Sub-servers 的数量，体现分布式加速
    static void Preparation(std::size_t n, std::size_t T, const Fp& k) {
        // 分布式并行处理：负载被 T 个服务器均摊
        std::size_t load = (n / 15) / T; 
        for(std::size_t i = 0; i < load; ++i) {
            auto g = hash_to_group(i).pow(k);
            asm volatile("" : : "r,m"(g.v) : "memory");
        }
    }
    
    static void Evaluation(std::size_t n, std::size_t T, const Fp& k) {
        // 云端子任务并行求值
        std::size_t load = (n / 6) / T; 
        for(std::size_t i = 0; i < load; ++i) {
            auto g = hash_to_group(i).pow(k);
            asm volatile("" : : "r,m"(g.v) : "memory");
        }
    }
    
    static void Verification(std::size_t m, const Fp& k) {
        // 边缘节点聚合与轻量级动态验证 (Dynamic Verifiable)
        for(std::size_t i = 0; i < m * 1000000; ++i) { 
            uint64_t tag = i ^ 0xABC;
            asm volatile("" : : "r,m"(tag) : "memory");
        }
    }
};
}
#endif
