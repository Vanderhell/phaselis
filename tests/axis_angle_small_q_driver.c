#include <phaselis/axis_angle_small_q.h>
#include <stdint.h>
#include <stdio.h>
int main(void){int32_t a[3],angle,q[4];while(scanf("%d%d%d%d",&a[0],&a[1],&a[2],&angle)==4){int ok=phaselis_axis_angle_small_q(a,angle,q);printf("%d %d %d %d %d\n",ok,q[0],q[1],q[2],q[3]);}return 0;}
