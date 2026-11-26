#include <phaselis/bezier_tangent3_q.h>
#include <assert.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#ifdef PC_EMBEDDED_TEST
#define BEZIER_COORD_MIN (-2)
#define BEZIER_COORD_MAX 2
#define BEZIER_T_STEP 16384u
#define BEZIER_RANDOM_CASES 4096u
#else
#define BEZIER_COORD_MIN (-24)
#define BEZIER_COORD_MAX 24
#define BEZIER_T_STEP 1024u
#define BEZIER_RANDOM_CASES 300000u
#endif
static uint32_t s=875123;static uint32_t r(void){s^=s<<13;s^=s>>17;s^=s<<5;return s;}
static int64_t re(long double x){long double a=fabsl(x),q=floorl(a),z=a-q;int64_t v=(int64_t)q;if(z>0.5L||(z==0.5L&&(v&1)))v++;return x<0?-v:v;}
static void ck(int16_t a,int16_t b,int16_t c,int16_t d,uint32_t t){long double x=(long double)t/65536.0L,u=1-x;int64_t ref=re(3*(u*u*((int32_t)b-a)+2*u*x*((int32_t)c-b)+x*x*((int32_t)d-c)));int32_t out;assert(phaselis_bezier_tangent3_q(a,b,c,d,t,&out)&&out==ref&&out>=-196605&&out<=196605);}
int main(void){int32_t out=4;assert(!phaselis_bezier_tangent3_q(0,0,0,0,65537,&out)&&out==4);for(int a=BEZIER_COORD_MIN;a<=BEZIER_COORD_MAX;a++)for(int b=BEZIER_COORD_MIN;b<=BEZIER_COORD_MAX;b++)for(int c=BEZIER_COORD_MIN;c<=BEZIER_COORD_MAX;c++)for(int d=BEZIER_COORD_MIN;d<=BEZIER_COORD_MAX;d++)for(uint32_t t=0;t<=65536;t+=BEZIER_T_STEP)ck((int16_t)a,(int16_t)b,(int16_t)c,(int16_t)d,t);for(uint32_t i=0u;i<BEZIER_RANDOM_CASES;i++)ck((int16_t)r(),(int16_t)r(),(int16_t)r(),(int16_t)r(),r()%65537u);ck(INT16_MIN,INT16_MAX,INT16_MAX,INT16_MAX,0);ck(INT16_MAX,INT16_MIN,INT16_MIN,INT16_MIN,0);ck(INT16_MIN,INT16_MIN,INT16_MIN,INT16_MAX,65536);ck(INT16_MAX,INT16_MAX,INT16_MAX,INT16_MIN,65536);puts("PASS Bezier tangent3 independent differential");return 0;}
