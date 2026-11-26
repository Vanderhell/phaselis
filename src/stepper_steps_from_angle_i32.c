#include <phaselis/stepper_steps_from_angle_i32.h>
#include <limits.h>
#include <stddef.h>
bool phaselis_stepper_steps_from_angle_i32(int32_t a,uint32_t spr,int32_t *o){uint64_t den=UINT64_C(23592960),mag=(uint64_t)(a<0?-(int64_t)a:a),n=mag*spr,q,r;int64_t x;if(!o||!spr)return false;q=n/den;r=n%den;if(r>den/2||(r==den/2&&(q&1)))++q;x=a<0?-(int64_t)q:(int64_t)q;if(x<INT32_MIN||x>INT32_MAX)return false;*o=(int32_t)x;return true;}
