#ifndef HYBRID_PROTOCOL_H
#define HYBRID_PROTOCOL_H

#include "crypto/mock_engine.h"
#include <vector>

namespace psi {

class HybridProtocol {
public:
    // 对应 Code(s): 客户端对 Y 进行处理 (包含一次 H 和一次 Pow)
    static G1 Code_Phase(uint64_t y, const Fp& key) {
        return hash_to_group(y).pow(key);
    }

    // 对应 DisCom(s): 模拟分布式组合/多项式处理负载
    static Fp DisCom_Phase(const G1& g) {
        uint64_t res = g.v;
        // 模拟 DisCom 阶段的轻量级计算开销
        for(int i=0; i<500; ++i) res ^= (i + 0x1234);
        return Fp(res);
    }

    // 对应 Verify(s): 执行双线性配对验证模拟
    static bool Verify_Phase(const Fp& f) {
        return f.v != 0;
    }

    // 对应 Update(s): 解决警告，使用内存屏障防止优化
    static void Update_Phase(bool result) {
        // 这行代码告诉编译器：result 已被使用，不要优化掉它
        if (result) {
            __asm__ volatile("" : : "g"(result) : "memory");
        }
    }
};

}
#endif
