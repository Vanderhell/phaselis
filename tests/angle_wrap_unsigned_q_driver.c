#include <phaselis/angle_wrap_unsigned_q.h>

#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>

int main(void)
{
    int32_t value;
    while (scanf("%" SCNd32, &value) == 1) {
        int32_t result = INT32_C(0x12345678);
        if (!phaselis_angle_wrap_unsigned_q(value, &result)) {
            return 2;
        }
        printf("%" PRId32 "\n", result);
    }
    return ferror(stdin) || ferror(stdout) ? 3 : 0;
}
