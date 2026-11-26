#include <phaselis/rpm_from_ticks_q.h>
#include <assert.h>
#include <stdint.h>
#include <stddef.h>
int main(void)
{
    uint32_t hz,p,c,out;
    assert(phaselis_rpm_from_ticks_q(1000000u,1000u,1000u,&out) && out==UINT32_C(3932160));
    assert(phaselis_rpm_from_ticks_q(0u,1u,1u,&out) && out==0u);
    assert(phaselis_rpm_from_ticks_q(1u,1u,UINT32_C(7864320),&out) && out==0u);
    assert(phaselis_rpm_from_ticks_q(1u,1u,UINT32_C(2621440),&out) && out==2u);
    out=77u; assert(!phaselis_rpm_from_ticks_q(1u,0u,1u,&out) && out==77u);
    assert(!phaselis_rpm_from_ticks_q(1u,1u,0u,&out) && out==77u);
    assert(!phaselis_rpm_from_ticks_q(1u,1u,1u,NULL));
    assert(!phaselis_rpm_from_ticks_q(UINT32_MAX,1u,1u,&out) && out==77u);
    for(hz=0u;hz<64u;++hz) for(p=1u;p<=32u;++p) for(c=1u;c<=16u;++c) {
        uint64_t n=(uint64_t)hz*UINT64_C(60)*UINT64_C(65536);
        uint64_t d=(uint64_t)p*c, q=n/d, r=n%d, half=d/2u;
        int ok;
        if(r>half || ((d&1u)==0u && r==half && (q&1u))) ++q;
        ok=q<=UINT32_MAX; out=99u;
        assert(phaselis_rpm_from_ticks_q(hz,p,c,&out)==(ok!=0));
        if(ok) assert(out==(uint32_t)q); else assert(out==99u);
    }
    return 0;
}
