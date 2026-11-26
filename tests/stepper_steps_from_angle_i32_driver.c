#include <stdint.h>
#include <stdio.h>
#include <phaselis/stepper_steps_from_angle_i32.h>
int main(void){int32_t a,o;uint32_t spr;long long e;while(scanf("%d%u%lld",&a,&spr,&e)==3){o=123;int ok=phaselis_stepper_steps_from_angle_i32(a,spr,&o);if(e<INT32_MIN||e>INT32_MAX){if(ok)return 1;}else if(!ok||o!=(int32_t)e)return 1;}return 0;}
