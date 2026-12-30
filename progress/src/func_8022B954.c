s32 copy_memory_bytes();
extern s32 gTextureRollScratch;
void func_8022B954(void *arg0) {
    u32 temp_lo;
    u32 temp_s0;
    u32 var_a1;
    u32 var_a2;
    u32 var_a3;
    u32 tmp;
    u8 temp_v1;
    temp_s0 = *(u8 *)((s8 *)arg0 + 4) >> 1;
    temp_lo = temp_s0 * *(u8 *)((s8 *)arg0 + 5);
    copy_memory_bytes(gTextureRollScratch, *(s32 **)((s8 *)arg0 + 0xC), temp_lo);
    var_a3 = 0;
    if (temp_lo != 0) {
        do {
            var_a2 = 0;
            if (temp_s0 != 0) {
                do {
                    u8 *temp;
                    var_a1 = var_a3 + var_a2;
                    temp = *(u8 **)((s8 *)arg0 + 0xC) + var_a1;
                    tmp = var_a2 + 1;
                    temp_v1 = *(u8 *)((gTextureRollScratch + var_a3 + temp_s0) - tmp);
                    var_a2 = tmp;
                    *temp = (temp_v1 >> 4) + (temp_v1 << 4);
                } while (var_a2 < temp_s0);
            }
            var_a3 += temp_s0;
        } while (var_a3 < temp_lo);
    }
}
