#include <phaselis/angle_midpoint_q.h>

#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>

int main(void)
{
    int32_t a, b;
    while (scanf("%" SCNd32 " %" SCNd32, &a, &b) == 2) {
        int32_t result = INT32_C(0x12345678);
        if (!phaselis_angle_midpoint_q(a, b, &result)) {
            return 2;
        }
        printf("%" PRId32 "\n", result);
    }
    return ferror(stdin) || ferror(stdout) ? 3 : 0;
}
