/*
 * solver.c - Starter for Cache Lab Bonus.
 * solve() is called once per mystery cache. See solver.h and README.md.
 */
#include "solver.h"

void solve(void)
{
    int b = 0;
    int wa;
    int E = 0;
    int s = 0;
    int i, k, n, t, all_hit;
    int hit, hit_b, policy;
    uint32_t step;

    /* Load block 0. The first power-of-two offset that misses is its size. */
    cache_flush();
    cache_load(0);
    while (b < 31 && cache_load(1u << b))
        b++;

    /* TODO: Find s, E, policy and write_allocate, then report them here. */
    cache_flush();
    cache_store(0);
    wa = cache_load(0);

    for (n = 1; n <= 17; n++) {
        cache_flush();
        for (i = 0; i < n; i++)
            cache_load((uint32_t)i * (1u << (b + 9)));

        all_hit = 1;
        for (i = 0; i < n; i++)
            if (!cache_load((uint32_t)i * (1u << (b + 9))))
                all_hit = 0;

        if (!all_hit)
            break;
        E = n;
    }

    for (k = 0; k <= 9; k++) {
        step = 1u << (b + k);
        cache_flush();
        for (i = 0; i <= E; i++)
            cache_load((uint32_t)i * step);
        all_hit = 1;
        for (i = 0; i <= E; i++)
            if (!cache_load((uint32_t)i * step))
                all_hit = 0;
        if (!all_hit) {
            s = k;
            break;
        }
    }

    if (E == 1) {
        policy = POLICY_LRU;
    } else {
        step = 1u << (b + s);

        hit = 0;
        for (t = 0; t < 200; t++) {
            cache_flush();
            for (i = 0; i < E; i++)
                cache_load((uint32_t)i * step);
            cache_load(0);
            cache_load((uint32_t)E * step);
            if (cache_load(0))
                hit++;
        }

        if (hit > 0 && hit < 200) {
            policy = POLICY_RANDOM;
        } else if (hit == 0) {
            policy = POLICY_FIFO;
        } else {
            hit_b = 0;
            for (t = 0; t < 200; t++) {
                cache_flush();
                for (i = 0; i < E; i++)
                    cache_load((uint32_t)i * step);
                cache_load(step);
                cache_load((uint32_t)E * step);
                if (cache_load(0))
                    hit_b++;
            }
            policy = (hit_b > 0) ? POLICY_RANDOM : POLICY_LRU;
        }
    }

    report(b, s, E, policy, wa);
}
