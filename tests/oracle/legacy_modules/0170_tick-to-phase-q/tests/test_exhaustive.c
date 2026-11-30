#include "pc_tick_to_phase_q.h"
#include <assert.h>
#include <stdint.h>
int main(void){uint32_t q;assert(pc_tick_to_phase_q(0,1,&q)&&q==0);assert(pc_tick_to_phase_q(7,8,&q)&&q==0xe0000000u);for(uint32_t n=1;n<2048;n++)for(uint32_t x=0;x<n;x++){assert(pc_tick_to_phase_q(x,n,&q));assert(((uint64_t)q*n>>32u)==x);}q=77;assert(!pc_tick_to_phase_q(8,8,&q)&&q==77);assert(!pc_tick_to_phase_q(0,0,&q)&&q==77);assert(!pc_tick_to_phase_q(0,1,0));return 0;}

