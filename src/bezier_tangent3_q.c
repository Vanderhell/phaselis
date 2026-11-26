#include <phaselis/bezier_tangent3_q.h>
#include <stddef.h>
static int64_t de(int64_t n,int64_t d){int64_t q=n/d,r=n%d;uint64_t a=(uint64_t)(r<0?-r:r),b=(uint64_t)d;if(a>b-a||(a==b-a&&(q&1)))q+=n<0?-1:1;return q;}
bool phaselis_bezier_tangent3_q(int16_t p0,int16_t p1,int16_t p2,int16_t p3,uint32_t t,int32_t*out){int64_t x=t,u=65536LL-x,n;if(!out||t>65536u)return false;n=3*((int64_t)(p1-p0)*u*u+2*(int64_t)(p2-p1)*u*x+(int64_t)(p3-p2)*x*x);*out=(int32_t)de(n,4294967296LL);return true;}
