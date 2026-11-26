#include <phaselis/angle_sector_center_q.h>

#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>

int main(void)
{
    uint32_t index, count;
    while (scanf("%" SCNu32 " %" SCNu32, &index, &count) == 2) {
        uint32_t center;
        if (!phaselis_angle_sector_center_q(index, count, &center)) return 2;
        printf("%" PRIu32 "\n", center);
    }
    return ferror(stdin) || ferror(stdout) ? 3 : 0;
}
