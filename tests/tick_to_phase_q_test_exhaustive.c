#include <phaselis/tick_to_phase_q.h>
#include <stdint.h>
#include <stddef.h>
#define CHECK(c) do { if (!(c)) return __LINE__; } while (0)
int main(void)
{
    uint32_t q = UINT32_C(77);
    uint32_t n, x;
    CHECK(phaselis_tick_to_phase_q(0u, 1u, &q) && q == 0u);
    CHECK(phaselis_tick_to_phase_q(7u, 8u, &q) && q == UINT32_C(0xe0000000));
    for (n = 1u; n < 2048u; ++n) {
        for (x = 0u; x < n; ++x) {
            const uint64_t scaled = (uint64_t)x << 32;
            const uint32_t expected = (uint32_t)(scaled / n + (scaled % n != 0u));
            CHECK(phaselis_tick_to_phase_q(x, n, &q) && q == expected);
        }
    }
    q = 77u;
    CHECK(!phaselis_tick_to_phase_q(8u, 8u, &q) && q == 77u);
    CHECK(!phaselis_tick_to_phase_q(0u, 0u, &q) && q == 77u);
    CHECK(!phaselis_tick_to_phase_q(0u, 1u, NULL));
    return 0;
}
