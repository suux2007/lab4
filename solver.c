/*
 * solver.c - Starter for Cache Lab Bonus.
 * solve() is called once per mystery cache. See solver.h and README.md.
 */
#include "solver.h"

static int fits(int n, uint32_t stride)
{
    cache_flush();

    // 装入 n 个块
    for (int i = 0; i < n; i++)
        cache_load(i * stride);

    // 检查是否全部命中
    for (int i = 0; i < n; i++) {
        if (!cache_load(i * stride))
            return 0;
    }

    return 1;
}
void solve(void)
{
    int b = 0;

    /* Load block 0. The first power-of-two offset that misses is its size. */
    cache_flush();
    cache_load(0);
    while (b < 31 && cache_load(1u << b))
        b++;

    /* TODO: Find s, E, policy and write_allocate, then report them here. */
    int E = 0;
uint32_t stride = 1u << (b + 9);

for (int n = 1; n <= 17; n++) {
    if (!fits(n, stride)) {
        E = n - 1;
        break;
    }
}
int s;

for (s = 1; s < 9; s++) {
    if (!fits(E + 1, 1u << (b + s)))
        break;
}
cache_flush();
cache_store(0);
int write_allocate = cache_load(0);

int policy = POLICY_LRU;

stride = 1u << (b + s);

if (E > 1) {
    int seen_hit = 0;
    int seen_miss = 0;

    for (int trial = 0; trial < 512; trial++) {
        cache_flush();

        // 填满一组
        for (int i = 0; i < E; i++)
            cache_load(i * stride);

        // 再次访问第一个块
        cache_load(0);

        // 装入新块，触发替换
        cache_load(E * stride);

        // 检查第一个块是否还在
        if (cache_load(0))
            seen_hit = 1;
        else
            seen_miss = 1;

        if (seen_hit && seen_miss)
            break;
    }

    if (seen_hit && seen_miss)
        policy = POLICY_RANDOM;
    else if (seen_miss)
        policy = POLICY_FIFO;
    else
        policy = POLICY_LRU;
}

    report(b, s, E, policy, write_allocate);
}
