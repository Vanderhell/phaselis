#include <phaselis/bearing2_q.h>
#include <phaselis/cosine_similarity3_q15_experiment.h>
#include <phaselis/cpx_q.h>
#include <phaselis/cpx_rotate_q.h>
#include <phaselis/dds_index_to_phase_u32.h>
#include <phaselis/mod_phase_unwrap_i32.h>
#include <phaselis/phase3_unbalance_q_experiment.h>
#include <phaselis/q_div_round_even.h>
#include <phaselis/q_hypot3.h>
#include <phaselis/q_normalize_vector3_experiment.h>
#include <phaselis/quat_normalize_q.h>
#include <phaselis/sector_angle_center_q.h>
#include <phaselis/sector_quantize_q.h>
#include <phaselis/sine_lut_interp_q.h>

#include <limits.h>
#include <stdint.h>
#include <stdio.h>

static unsigned failures;
#define CHECK(expression) do { \
    if (!(expression)) { \
        (void)fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #expression); \
        ++failures; \
    } \
} while (0)

int main(void)
{
    uint32_t u32 = UINT32_C(0xdeadbeef);
    int32_t i32 = INT32_C(1234567);
    int32_t x, y, z;
    int32_t q[4];
    phaselis_cpx_q input = { 1000, 0 }, output = { -1, -1 };
    const int32_t sine[4] = { 0, 100, 0, -100 };

    CHECK(phaselis_bearing2_q(0, 0, 10, 0, &u32));
    CHECK(u32 <= UINT32_C(4));
    CHECK(!phaselis_bearing2_q(0, 0, 1, 1, NULL));

    i32 = -1;
    CHECK(phaselis_cosine_similarity3_q15_experiment(1, 0, 0, 2, 0, 0, &i32));
    CHECK(i32 == 32768);
    CHECK(!phaselis_cosine_similarity3_q15_experiment(0, 0, 0, 1, 0, 0, &i32));

    CHECK(phaselis_cpx_rotate_q(&input, 0, &output));
    CHECK(output.real >= 999 && output.real <= 1001);
    CHECK(output.imag >= -1 && output.imag <= 1);
    CHECK(!phaselis_cpx_rotate_q(&input, 0, NULL));

    u32 = 0;
    CHECK(phaselis_dds_index_to_phase_u32(1, 4, &u32));
    CHECK(u32 == UINT32_C(0x40000000));
    u32 = UINT32_C(0xdeadbeef);
    CHECK(!phaselis_dds_index_to_phase_u32(4, 4, &u32));
    CHECK(u32 == UINT32_C(0xdeadbeef));

    i32 = 0;
    CHECK(phaselis_mod_phase_unwrap_i32(UINT32_C(0xfffffff0), UINT32_C(0x10), &i32));
    CHECK(i32 == 32);
    CHECK(!phaselis_mod_phase_unwrap_i32(0, UINT32_C(0x80000000), &i32));
    CHECK(i32 == 32);

    u32 = UINT32_MAX;
    CHECK(phaselis_phase3_unbalance_q_experiment(100, 100, 100, &u32));
    CHECK(u32 == 0);

    i32 = 0;
    CHECK(phaselis_q_div_round_even(1, 2, 1, &i32));
    CHECK(i32 == 1);
    i32 = 71;
    CHECK(!phaselis_q_div_round_even(1, 0, 1, &i32));
    CHECK(i32 == 71);

    i32 = 0;
    CHECK(phaselis_q_hypot3(3, 4, 0, &i32));
    CHECK(i32 == 5);
    i32 = 71;
    CHECK(!phaselis_q_hypot3(INT32_MIN, INT32_MIN, INT32_MIN, &i32));
    CHECK(i32 == 71);

    x = y = z = 0;
    CHECK(phaselis_q_normalize_vector3_experiment(3, 4, 0, &x, &y, &z));
    CHECK(x >= 19660 && x <= 19661);
    CHECK(y >= 26213 && y <= 26215);
    CHECK(z == 0);

    q[0] = INT32_C(1073741824); q[1] = q[2] = q[3] = 0;
    CHECK(phaselis_quat_normalize_q(q, q));
    CHECK(q[0] == INT32_C(1073741824) && q[1] == 0 && q[2] == 0 && q[3] == 0);

    u32 = UINT32_MAX;
    CHECK(phaselis_sector_angle_center_q(UINT32_C(0xf0000000), UINT32_C(0x10000000), &u32));
    CHECK(u32 == 0);

    u32 = UINT32_MAX;
    CHECK(phaselis_sector_quantize_q(UINT32_C(0x40000000), 4, &u32));
    CHECK(u32 == 1);

    i32 = -1;
    CHECK(phaselis_sine_lut_interp_q(sine, 4, 0, &i32));
    CHECK(i32 == 0);
    CHECK(!phaselis_sine_lut_interp_q(NULL, 4, 0, &i32));

    if (failures != 0u) {
        (void)fprintf(stderr, "%u direct API edge checks failed\n", failures);
        return 1;
    }
    return 0;
}
