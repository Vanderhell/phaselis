#include <phaselis/axis_angle_small_q.h>
#include <phaselis/q_hypot3.h>
#include <phaselis/quat_normalize_q.h>
#include <stddef.h>

#define ONE INT32_C(1073741824)
#define MAX_ANGLE INT32_C(655)

static uint64_t div_even_u64(uint64_t n,uint64_t d)
{
    uint64_t q=n/d,r=n%d;
    if(r>d-r||(r==d-r&&(q&1u)))++q;
    return q;
}

static int64_t div_even_i64(int64_t n,uint64_t d)
{
    uint64_t m=n<0?(uint64_t)(-n):(uint64_t)n;
    int64_t q=(int64_t)div_even_u64(m,d);
    return n<0?-q:q;
}

bool phaselis_axis_angle_small_q(const int32_t axis[3],int32_t angle,int32_t output[4])
{
    int32_t axis_norm,raw[4],result[4];
    if(axis==NULL||output==NULL||angle < -MAX_ANGLE||angle > MAX_ANGLE)return false;
    for(unsigned i=0u;i<3u;++i)if(axis[i]<-ONE||axis[i]>ONE)return false;
    if(!phaselis_q_hypot3(axis[0],axis[1],axis[2],&axis_norm)||
       axis_norm<ONE-2||axis_norm>ONE+2)return false;
    raw[0]=ONE;
    for(unsigned i=0u;i<3u;++i)
        raw[i+1u]=(int32_t)div_even_i64((int64_t)axis[i]*angle,UINT64_C(131072));
    if(!phaselis_quat_normalize_q(raw,result))return false;
    for(unsigned i=0u;i<4u;++i)output[i]=result[i];
    return true;
}
