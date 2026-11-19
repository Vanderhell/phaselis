#include "../include/pc_bezier_tangent2_q.h"
#include <assert.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
static uint32_t s=874123;static uint32_t r(void){s^=s<<13;s^=s>>17;s^=s<<5;return s;}
static int64_t re(long double x){long double a=fabsl(x),q=floorl(a),z=a-q;int64_t v=(int64_t)q;if(z>0.5L||(z==0.5L&&(v&1)))v++;return x<0?-v:v;}
static void ck(int16_t a,int16_t b,int16_t c,uint32_t t){int32_t o;long double x=(long double)t/65536.0L;assert(pc_bezier_tangent2_q(a,b,c,t,&o));assert(o==re(2*((1-x)*((int32_t)b-a)+x*((int32_t)c-b))));assert(o>=-131070&&o<=131070);}
int main(void){int32_t o=9;assert(!pc_bezier_tangent2_q(0,0,0,65537,&o)&&o==9);for(int a=-32;a<=32;a++)for(int b=-32;b<=32;b++)for(int c=-32;c<=32;c++)for(uint32_t t=0;t<=65536;t+=256)ck((int16_t)a,(int16_t)b,(int16_t)c,t);for(int i=0;i<300000;i++)ck((int16_t)r(),(int16_t)r(),(int16_t)r(),r()%65537u);ck(INT16_MIN,INT16_MAX,INT16_MIN,32768);assert(pc_bezier_tangent2_q(INT16_MIN,INT16_MAX,INT16_MAX,0,&o)&&o==131070);assert(pc_bezier_tangent2_q(INT16_MAX,INT16_MIN,INT16_MIN,0,&o)&&o==-131070);puts("PASS reduced exhaustive +300000 seeded");return 0;}
