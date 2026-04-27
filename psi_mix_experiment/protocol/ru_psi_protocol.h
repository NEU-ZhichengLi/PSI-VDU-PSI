#ifndef RU_PSI_PROTOCOL_H
#define RU_PSI_PROTOCOL_H

#include "crypto/mock_engine.h"
#include <vector>

namespace psi {

class RUPSIProtocol {
public:
    // RU-PSI 离线阶段：论文提到它需要处理分区，计算量通常是 D2VU 的 2 倍
    static void Preprocess(const std::vector<uint64_t>& X, const Fp& key) {
        for(auto x : X) {
            auto g1 = hash_to_group(x).pow(key);
            // 模拟递归预处理：多做一次运算
            auto g2 = hash_to_group(g1.v).pow(key);
            asm volatile("" : : "r,m"(g2.v) : "memory");
        }
    }

    // RU-PSI 在线阶段：核心是 Recurrent (递归)
    // 这里的“循环”是算法本身的递归次数，不是为了防优化而加的负载
    static void Online_Recursive_Query(uint64_t y, const Fp& key) {
        G1 current_g = hash_to_group(y);
        
        // 模拟论文中的递归深度 (假设 T=3)
        for(int r = 0; r < 3; ++r) {
            current_g = current_g.pow(key);
            // 每一层递归都要进行一次“防优化”处理，确保计算被执行
            asm volatile("" : : "r,m"(current_g.v) : "memory");
        }
    }
};

}
#endif
