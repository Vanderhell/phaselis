#include <phaselis/tilt_angle_q.h>
#include <stddef.h>
#include <stdint.h>
#define ONE INT32_C(1073741824)
#define CHECK(c) do { if (!(c)) return __LINE__; } while (0)
int main(void)
{
    int32_t v[3] = { 0, 0, ONE };
    uint32_t tilt = 91u, seed = 1386u;
    CHECK(!phaselis_tilt_angle_q(NULL, &tilt));
    CHECK(!phaselis_tilt_angle_q(v, NULL));
    CHECK(phaselis_tilt_angle_q(v, &tilt) && tilt == 0u);
    v[2] = -ONE;
    CHECK(phaselis_tilt_angle_q(v, &tilt) && tilt == UINT32_C(0x80000000));
    v[0] = ONE; v[2] = 0;
    CHECK(phaselis_tilt_angle_q(v, &tilt));
    CHECK(tilt >= UINT32_C(0x40000000)-4u && tilt <= UINT32_C(0x40000000)+4u);
    v[0] = 0; v[1] = ONE;
    CHECK(phaselis_tilt_angle_q(v, &tilt));
    CHECK(tilt >= UINT32_C(0x40000000)-4u && tilt <= UINT32_C(0x40000000)+4u);
    v[0] = v[1] = v[2] = 0; tilt = 91u;
    CHECK(!phaselis_tilt_angle_q(v, &tilt) && tilt == 91u);
    v[0] = ONE+1;
    CHECK(!phaselis_tilt_angle_q(v, &tilt) && tilt == 91u);
    for (unsigned i=0u; i<10000u; ++i) {
        for (unsigned j=0u;j<3u;++j) {
            seed=seed*UINT32_C(1664525)+UINT32_C(1013904223);
            v[j]=(int32_t)((int64_t)(seed%UINT32_C(2147483649))-ONE);
        }
        if (!(v[0]|v[1]|v[2])) v[2]=1;
        CHECK(phaselis_tilt_angle_q(v,&tilt));
        CHECK(tilt<=UINT32_C(0x80000000));
    }
    return 0;
}
