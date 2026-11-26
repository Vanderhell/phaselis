#include <phaselis/bezier_tangent2_q.h>
#include <stddef.h>
static int64_t de(int64_t n,int64_t d){int64_t q=n/d,r=n%d;uint64_t a=(uint64_t)(r<0?-r:r),b=(uint64_t)d;if(a>b-a||(a==b-a&&(q&1)))q+=n<0?-1:1;return q;}
bool phaselis_bezier_tangent2_q(int16_t p0,int16_t p1,int16_t p2,uint32_t t,int32_t*out){int64_t x=t,n;if(!out||t>65536u)return false;n=2*((65536-x)*((int64_t)p1-p0)+x*((int64_t)p2-p1));*out=(int32_t)de(n,65536);return true;}
