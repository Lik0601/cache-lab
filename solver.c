/*
 * solver.c - Starter for Cache Lab Bonus.
 * solve() is called once per mystery cache. See solver.h and README.md.
 */
#include "solver.h"

static int all_blocks_fit(uint32_t stride, int count)
{
    cache_flush();

    for (int i = 0; i < count; ++i)
        cache_load((uint32_t)i * stride);

    for (int i = 0; i < count; ++i) {
        if (!cache_load((uint32_t)i * stride))
            return 0;
    }

    return 1;
}

void solve(void)
{
    int b = 0;

    /* 第一次 miss 的偏移就是块大小。 */
    cache_flush();
    cache_load(0);
    while (b < 31 && cache_load(1u << b))
        ++b;

    /* s 最大为 9，因此这些地址对于所有合法缓存都落在同一组。 */
    uint32_t same_set_stride = 1u << (b + 9);
    int E = 1;
    while (E < 16 && all_blocks_fit(same_set_stride, E + 1))
        ++E;

    /* 第一次使 E+1 个块无法共存的间隔是 2^(b+s)。 */
    int s = 1;
    while (s < 9 && all_blocks_fit(1u << (b + s), E + 1))
        ++s;

    /* 对空缓存执行写入，再看紧接着的读是否命中。 */
    cache_flush();
    cache_store(0);
    int write_allocate = cache_load(0);

    int policy = POLICY_LRU;
    if (E > 1) {
        uint32_t stride = 1u << (b + s);
        int saw_hit = 0;
        int saw_miss = 0;

        for (int trial = 0; trial < 256 && !(saw_hit && saw_miss); ++trial) {
            cache_flush();
            for (int i = 0; i < E; ++i)
                cache_load((uint32_t)i * stride);

            cache_load(0);                     /* 把块 0 刷新为最近访问 */
            cache_load((uint32_t)E * stride);  /* 加入新块，触发替换 */

            if (cache_load(0))
                saw_hit = 1;
            else
                saw_miss = 1;
        }

        if (saw_hit && saw_miss)
            policy = POLICY_RANDOM;
        else if (saw_miss)
            policy = POLICY_FIFO;
    }

    report(b, s, E, policy, write_allocate);
}
