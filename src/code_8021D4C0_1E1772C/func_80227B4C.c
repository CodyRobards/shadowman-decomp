#include "common.h"

f32 func_8011BA50(f32, f32);
extern u16 D_80000324;
extern u8 D_80059540[];
#define MIN(a, b) (((a) < (b)) ? (a) : (b))
void func_80227B4C(void) {
    f32 slope = 4.5f - D_80000324 * 0.02f;
    u32 i;

    for (i = 0; i < 256; i++) {
        if (i < 5) {
            D_80059540[i] = (u32) MIN(slope * (i * 0.003921569f) * 255.0f, 255.0f);
        } else {
            D_80059540[i] = (u32) MIN((func_8011BA50(i * 0.003921569f, slope * 0.1f) * 1.099f - 0.099f) * 255.0f, 255.0f);
        }
    }
}
