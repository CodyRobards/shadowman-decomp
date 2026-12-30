s32 sweep_test_bounds(void *);
u16 sweep_test_tris(u16, u16);
extern void *gCurrentLevel;
extern void *gActiveModel;
extern u8 gSweepState;
void sweep_level_bsp(s32 arg0) {
    u8 *temp_s0;
    u8 *temp_s0_2;
    u8 *temp_v1;
    u8 *s1;
    f32 dot;
/* Inferred frame reservation; original purpose unknown. */
char __repair_stack_padding[8];
    s1 = &gSweepState;
    if (*(s32 *)(s1 + 0x78) == 0) {
        if (arg0 < 0) {
            temp_s0 = *(u8 **)((u8 *)gCurrentLevel + 8) + (~arg0 * 0x28);
            if (sweep_test_bounds(temp_s0 + 0xC) != 0) {
                sweep_test_tris(*(s16 *)temp_s0, *(s16 *)(temp_s0 + 2));
            }
        } else {
            temp_s0_2 = *(u8 **)((u8 *)gCurrentLevel + 4) + (arg0 * 0x22);
            if (sweep_test_bounds(temp_s0_2 + 0xE) != 0) {
                temp_v1 = *(u8 **)((u8 *)gActiveModel + 0x1C) + (*(s16 *)temp_s0_2 * 0x10);
                dot = (*(f32 *)(s1 + 0) * *(f32 *)temp_v1) + (*(f32 *)(s1 + 4) * *(f32 *)(temp_v1 + 4)) + (*(f32 *)(s1 + 8) * *(f32 *)(temp_v1 + 8)) + *(f32 *)(temp_v1 + 0xC);
                *(f32 *)((u8 *)__builtin_frame_address(0) + 0x10) = dot;
                if (dot < 0.0f) {
                    sweep_level_bsp(*(s16 *)(temp_s0_2 + 4));
                    sweep_level_bsp(*(s16 *)(temp_s0_2 + 2));
                } else {
                    sweep_level_bsp(*(s16 *)(temp_s0_2 + 2));
                    sweep_level_bsp(*(s16 *)(temp_s0_2 + 4));
                }
            }
        }
    }
}
