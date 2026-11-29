s32 func_801046A0();
s32 func_801048A4();
u32 func_80104A14(s32);
void func_8010526C(s32,s32,s32);
u8 func_80104F44(void *arg0) {
    s32 temp_s1;
    s32 temp_v1_2;
    u32 temp_a3;
    u32 temp_v0_2;
    u32 temp_v1;
    temp_v1 = *(u32 *)((s8 *)arg0 + 4);
    temp_a3 = temp_v1 >> 14;
    if (temp_v1 >= *(u32 *)((s8 *)arg0 + 8)) return 0xFF;
    if (*(u32 *)((s8 *)arg0 + 0x24) != temp_a3) {
        temp_v1_2 = *(s32 *)((s8 *)arg0 + 0x18);
        *(u32 *)((s8 *)arg0 + 0x24) = temp_a3;
        if (temp_v1_2 == 1) {
            func_8010526C(*(s32 *)((*(s32 **)((s8 *)arg0 + 0x14))) + (temp_a3 << 14) + 8,
                          *(s32 *)((s8 *)arg0 + 0x20), 0x4000);
        } else if (temp_v1_2 == 0) {
            temp_s1 = *(s32 *)(*(s32 **)((s8 *)arg0 + 0x14) + temp_a3);
            temp_v0_2 = func_80104A14(temp_s1);
            if (temp_v0_2 != 0x524E4302) {
                switch (temp_v0_2) {
                case 0x524E5801:
                case 0x524E4301:
                    func_801046A0(temp_s1, *(s32 *)((s8 *)arg0 + 0x1C),
                        *(s32 *)((s8 *)arg0 + 0x20), *(s32 *)((s8 *)arg0 + 0x28));
                    break;
                case 0x46494C4C:
                    func_801048A4(temp_s1, *(s32 *)((s8 *)arg0 + 0x20));
                    break;
                }
            }
        }
    }
    temp_v1 = *(u32 *)((s8 *)arg0 + 4);
    *(u32 *)((s8 *)arg0 + 4) = temp_v1 + 1;
    temp_v1 &= 0x3FFF;
    return *(u8 *)(*(s32 *)((s8 *)arg0 + 0x20) + (temp_v1));
}
