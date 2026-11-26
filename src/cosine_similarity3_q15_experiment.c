#include <phaselis/cosine_similarity3_q15_experiment.h>
#include <phaselis/q_normalize_vector3_experiment.h>
#include <stddef.h>

static int32_t divide_q15_round_even(int64_t numerator)
{
    const bool negative = numerator < 0;
    const uint64_t magnitude = negative ? (uint64_t)(-numerator) : (uint64_t)numerator;
    uint64_t quotient = magnitude / UINT64_C(32768);
    const uint64_t remainder = magnitude % UINT64_C(32768);
    if (remainder > UINT64_C(16384) ||
        (remainder == UINT64_C(16384) && (quotient & UINT64_C(1)) != 0u)) {
        ++quotient;
    }
    return negative ? -(int32_t)quotient : (int32_t)quotient;
}

bool phaselis_cosine_similarity3_q15_experiment(int32_t ax,int32_t ay,int32_t az,
                                          int32_t bx,int32_t by,int32_t bz,
                                          int32_t *cosine_q15)
{
    int32_t aqx,aqy,aqz,bqx,bqy,bqz;
    int64_t dot;
    if (cosine_q15 == NULL || (ax==0 && ay==0 && az==0) ||
        (bx==0 && by==0 && bz==0)) return false;
    if (!phaselis_q_normalize_vector3_experiment(ax,ay,az,&aqx,&aqy,&aqz) ||
        !phaselis_q_normalize_vector3_experiment(bx,by,bz,&bqx,&bqy,&bqz)) return false;
    dot=(int64_t)aqx*bqx+(int64_t)aqy*bqy+(int64_t)aqz*bqz;
    {
        int32_t result=divide_q15_round_even(dot);
        if(result>32768)result=32768;
        if(result< -32768)result= -32768;
        *cosine_q15=result;
    }
    return true;
}
