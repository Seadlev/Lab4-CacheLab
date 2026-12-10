/*
 * solver.c - Starter for Cache Lab Bonus.
 * solve() is called once per mystery cache. See solver.h and README.md.
 */
#include "solver.h"

static int fits(uint32_t stride, int n)
{
    cache_flush();
    for (int i = 0; i < n; ++i)
        cache_load((uint32_t)i * stride);
    for (int i = 0; i < n; ++i)
        if (!cache_load((uint32_t)i * stride)) return 0;
    return 1;
}

static int survives(uint32_t stride, int E, int victim)
{
    cache_flush();
    for (int i = 0; i < E; ++i)
        cache_load((uint32_t)i * stride);
    cache_load(0);
    cache_load((uint32_t)E * stride);
    return cache_load((uint32_t)victim * stride);
}

void solve(void)
{
    int b = 0, s, E = 0, policy = POLICY_LRU, wa;
    cache_flush();
    cache_load(0);
    while (b < 31 && cache_load(1u << b)) ++b;

    for (int n = 1; n <= 16; ++n) {
        if (!fits(1u << (b+9), n)) break;
        E = n;
    }
    for (s = 1; s <= 9; ++s)
        if (!fits(1u << (b+s), E+1)) break;

    cache_flush();
    cache_store(0);
    wa = cache_load(0);

    if (E > 1) {
        int lru = 1, fifo = 1;
        uint32_t stride = 1u << (b+s);
        for (int trial = 0; trial < 64 && (lru || fifo); ++trial) {
            int first = survives(stride, E, 0);
            int second = survives(stride, E, 1);
            if (!first || second) lru = 0;
            if (first || !second) fifo = 0;
        }
        policy = lru ? POLICY_LRU : fifo ? POLICY_FIFO : POLICY_RANDOM;
    }
    report(b, s, E, policy, wa);
}
