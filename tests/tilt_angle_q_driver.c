#include <phaselis/tilt_angle_q.h>
#include <stdint.h>
#include <stdio.h>
int main(void){int32_t v[3];while(scanf("%d%d%d",&v[0],&v[1],&v[2])==3){uint32_t t=91;int ok=phaselis_tilt_angle_q(v,&t);printf("%d %u\n",ok,t);}return 0;}
