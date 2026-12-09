#ifdef HW_PROFILE_MODE
void hw_trace_dump(void);
#endif
#include <stdio.h>
#include <stddef.h>
#include "phaselis/cpx_from_polar_q.h"
#ifdef HW_PROFILE_MODE
#include "phaselis/angle_add_wrap_q.h"
#include "phaselis/angle_midpoint_q.h"
#include "phaselis/angle_sub_wrap_q.h"
#include "phaselis/angle_wrap_unsigned_q.h"
#include "phaselis/axis_angle_small_q.h"
#include "phaselis/stepper_steps_from_angle_i32.h"
#endif
typedef int (*hw_test_fn)(void);
typedef struct { const char *name; hw_test_fn run; } hw_test_case;
int hw_test_0(void);
static int invoke_0(void) { return hw_test_0(); }
int hw_test_1(void);
static int invoke_1(void) { return hw_test_1(); }
int hw_test_2(void);
static int invoke_2(void) { return hw_test_2(); }
int hw_test_3(void);
static int invoke_3(void) { return hw_test_3(); }
int hw_test_4(void);
static int invoke_4(void) { return hw_test_4(); }
int hw_test_5(void);
static int invoke_5(void) { return hw_test_5(); }
int hw_test_6(void);
static int invoke_6(void) { return hw_test_6(); }
int hw_test_7(void);
static int invoke_7(void) { return hw_test_7(); }
int hw_test_8(void);
static int invoke_8(void) { return hw_test_8(); }
int hw_test_9(void);
static int invoke_9(void) { return hw_test_9(); }
int hw_test_10(void);
static int invoke_10(void) { return hw_test_10(); }
int hw_test_11(void);
static int invoke_11(void) { return hw_test_11(); }
int hw_test_12(void);
static int invoke_12(void) { return hw_test_12(); }
int hw_test_13(void);
static int invoke_13(void) { return hw_test_13(); }
int hw_test_14(void);
static int invoke_14(void) { return hw_test_14(); }
int hw_test_15(void);
static int invoke_15(void) { return hw_test_15(); }
int hw_test_16(void);
static int invoke_16(void) { return hw_test_16(); }
static const hw_test_case tests[] = {
  { "angle_sector_center_q_test_properties", invoke_0 },
  { "angle_wrap_signed_q_test_properties", invoke_1 },
  { "bezier_tangent2_q_test", invoke_2 },
  { "bezier_tangent3_q_test", invoke_3 },
  { "circular_span_min_q_test_properties", invoke_4 },
  { "cpx_from_polar_q_from_polar", invoke_5 },
  { "cpx_phase_unwrap_q_differential", invoke_6 },
  { "cpx_phase_unwrap_q_test_phase_unwrap", invoke_7 },
  { "cpx_rotate_q_differential", invoke_8 },
  { "direct_api_edges", invoke_9 },
  { "phaselis_sine_lut_interp_q_differential", invoke_10 },
  { "q_hypot3_differential", invoke_11 },
  { "rpm_from_ticks_q_test", invoke_12 },
  { "stepper_stop_distance_steps_u32_compare_composition", invoke_13 },
  { "tick_to_phase_q_test_exhaustive", invoke_14 },
  { "tilt_angle_q_test", invoke_15 },
  { "time_since_timestamp_u64_test_basic", invoke_16 },
};
void app_main(void) {
  unsigned passed=0u;
  unsigned skipped=0u;
  const unsigned total=(unsigned)(sizeof(tests)/sizeof(tests[0]));
  printf("HW_RUNNING|total=%u\n",total);
  for(unsigned i=0u;i<total;++i){
#ifdef HW_PROFILE_MODE
    ++skipped;
    continue;
#endif
    const int rc=tests[i].run();
    if(rc==0){++passed;printf("HW_TEST_PASS|index=%u|test=%s\n",i+1u,tests[i].name);}
    else printf("HW_FAIL|index=%u|test=%s|rc=%d\n",i+1u,tests[i].name,rc);
  }
  {
    phaselis_cpx_q result={0,0};
    volatile int32_t sink=0;
    for(unsigned i=0u;i<64u;++i)
      (void)phaselis_cpx_from_polar_q(INT32_C(12000),i*UINT32_C(0x01000000),&result);
    sink=result.real;
    (void)sink;
  }
#ifdef HW_PROFILE_MODE
  {
    const int32_t axis[3]={INT32_C(1073741824),0,0};
    int32_t quaternion[4]={0,0,0,0},sum=0,difference=0,wrapped=0,midpoint=0,steps=0;
    volatile uint32_t sink=0u;
    for(unsigned i=0u;i<64u;++i){
      (void)phaselis_angle_add_wrap_q((int32_t)i*1000,INT32_C(20000),&sum);
      (void)phaselis_angle_sub_wrap_q((int32_t)i*1000,INT32_C(20000),&difference);
      (void)phaselis_angle_wrap_unsigned_q((int32_t)i*1000,&wrapped);
      (void)phaselis_angle_midpoint_q((int32_t)i*1000,INT32_C(20000),&midpoint);
      (void)phaselis_axis_angle_small_q(axis,INT32_C(300),quaternion);
      (void)phaselis_stepper_steps_from_angle_i32(INT32_C(5898240),UINT32_C(200),&steps);
      sink^=(uint32_t)sum^(uint32_t)difference^(uint32_t)wrapped^(uint32_t)midpoint^(uint32_t)steps^(uint32_t)quaternion[0];
    }
    (void)sink;
  }
#endif
#ifdef HW_PROFILE_MODE
  printf("PHASELIS_PROFILE_CALLS_DONE|skipped_correctness=%u/%u\n",skipped,total);
#else
  if(passed==total) printf("PHASELIS_HW_ALL_PASS|passed=%u/%u|first_failed=0\n",passed,total);
  else printf("PHASELIS_HW_FAIL|passed=%u/%u\n",passed,total);
#endif
#ifdef HW_PROFILE_MODE
  hw_trace_dump();
#endif
}
