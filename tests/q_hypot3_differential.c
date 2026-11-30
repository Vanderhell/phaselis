#include <phaselis/q_hypot3.h>
#include <limits.h>
#include <stdint.h>
#include <stdio.h>

static unsigned long checks;
#define CHECK(expr) do { ++checks; if (!(expr)) { \
    fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #expr); return 1; \
} } while (0)

static uint64_t magnitude(int32_t value)
{
    return value < 0 ? (uint64_t)(-(int64_t)value) : (uint64_t)value;
}

/* Independent Newton integer-square-root oracle. */
static uint64_t isqrt_newton(uint64_t n)
{
    uint64_t x = UINT64_C(4294967296);
    if (n == 0u) return 0u;
    for (;;) {
        const uint64_t y = (x + n / x) / 2u;
        if (y >= x) return x;
        x = y;
    }
}

static uint64_t reference(int32_t x, int32_t y, int32_t z)
{
    const uint64_t ax = magnitude(x), ay = magnitude(y), az = magnitude(z);
    const uint64_t n = ax * ax + ay * ay + az * az;
    uint64_t q = isqrt_newton(n);
    const uint64_t rem = n - q * q;
    /* Compare the exact square-root remainder with the half-integer boundary. */
    if (4u * rem > 4u * q + 1u ||
        (4u * rem == 4u * q + 1u && (q & 1u) != 0u)) ++q;
    return q;
}

static uint32_t next_u32(uint32_t *state)
{
    uint32_t x = *state;
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    *state = x;
    return x;
}

static int32_t as_i32(uint32_t x)
{
    if (x <= (uint32_t)INT32_MAX) return (int32_t)x;
    return -1 - (int32_t)(UINT32_MAX - x);
}

int main(void)
{
    static const int32_t edge[] = {
        0, 1, -1, INT32_MAX, INT32_MIN,
        3, 4, 12, 46340, -46340
    };
    uint32_t seed = UINT32_C(0x76a9d5e3);
    unsigned i, j;

    CHECK(!phaselis_q_hypot3(0, 0, 0, NULL));
    for (i = 0; i < sizeof(edge) / sizeof(edge[0]); ++i) {
        for (j = 0; j < sizeof(edge) / sizeof(edge[0]); ++j) {
            const int32_t x = edge[i], y = edge[j], z = edge[(i + 3u * j) % (sizeof(edge) / sizeof(edge[0]))];
            const uint64_t expected = reference(x, y, z);
            int32_t actual = 123;
            if (expected <= (uint64_t)INT32_MAX) {
                CHECK(phaselis_q_hypot3(x, y, z, &actual));
                CHECK(actual == (int32_t)expected);
            } else {
                CHECK(!phaselis_q_hypot3(x, y, z, &actual));
                CHECK(actual == 123);
            }
        }
    }
    for (i = 0; i < 100000u; ++i) {
        const int32_t x = as_i32(next_u32(&seed));
        const int32_t y = as_i32(next_u32(&seed));
        const int32_t z = as_i32(next_u32(&seed));
        const uint64_t expected = reference(x, y, z);
        int32_t actual = -77;
        if (expected <= (uint64_t)INT32_MAX) {
            CHECK(phaselis_q_hypot3(x, y, z, &actual));
            CHECK(actual == (int32_t)expected);
        } else {
            CHECK(!phaselis_q_hypot3(x, y, z, &actual));
            CHECK(actual == -77);
        }
    }
    printf("Phaselis q_hypot3: %lu checks, 100000 deterministic differential vectors PASS\n", checks);
    return 0;
}



