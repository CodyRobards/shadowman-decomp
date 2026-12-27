extern void __osDisableInt(void);
extern void osViBlack(s32);
extern s32 D_80300000;

void func_80106A90(void) {
    s32 *var_a1;
    s32 *var_v1;
    s32 temp_v0;
    s32 var_s0;
    s32 var_s0_2;
    volatile s32 *poll;
    

    var_s0 = 0;
    do {
        osViBlack(1);
        var_s0 += 1;
    } while (var_s0 < 0xF4240);
    var_s0_2 = 0;
    __osDisableInt();
    var_a1 = (s32 *)0xB0001000;
    var_v1 = (s32 *)0x80300000;
    poll = (volatile s32 *)0xA4600010;
    do {
        while (*poll & 3) {}
        temp_v0 = *var_a1;
        var_a1 += 1;
        var_s0_2 += 1;
        *var_v1 = temp_v0;
        var_v1 += 1;
    } while (var_s0_2 < 0x4000);
    poll = (volatile s32 *)0x80300000U; var_v1 = (s32 *)((u32)var_v1 & (u32)poll); ((void (*)(void))var_v1)();
}
