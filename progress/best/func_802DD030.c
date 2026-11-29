s32 func_80114D60(s32, s32, s32, void *);
s32 func_80115764(void);
s32 func_801157D0(void);
s32 func_802DCE50(s32, s32);
s32 func_802DD200(void *);
s32 func_802DE330(void *, void *, void *);
s32 func_802DE618(void *, void *);
s32 func_802DEC84(void *, u16 *, u16 *);
s32 func_802DED94(void *);

s32 func_802DD030(s32 arg0, void *arg1, s32 arg2) {
    union {
        unsigned char bytes[68];
        struct { s32 value; } view_sp10;
        struct { unsigned char pad[28]; u16 value; } view_sp2C;
        struct { unsigned char pad[30]; u16 value; } view_sp2E;
        struct { unsigned char pad[32]; s32 value; } view_sp30;
        struct { unsigned char pad[56]; u16 value; } view_sp48;
        struct { unsigned char pad[64]; u16 value; } view_sp50;
        struct { unsigned char pad[66]; u16 value; } view_sp52;
    } m2c_initial_frame;
    void *temp_a1;
    void *var_s1;
    s32 temp_s0;
    s32 temp_v0_2;
    
    s32 var_a0;
    s32 var_v0;
s32 __repair_phase_var_v0;
    u8 temp_v0;
    u8 temp_v1;
    void *var_v1;

    func_80115764();
    temp_s0 = func_802DCE50(arg0, arg2);
    var_v0 = temp_s0;
    func_801157D0();
    if (temp_s0 == 0) {
        *(s32 *)((s8 *)arg1 + 4) = arg0;
        *(s32 *)((s8 *)arg1 + 8) = arg2;
        *(s32 *)((s8 *)arg1 + 0) = 0;
        *(s8 *)((s8 *)arg1 + 0x65) = 0;
        var_v0 = func_802DED94(arg1);
        if (var_v0 == 0) {
            var_v0 = func_80114D60(*(s32 *)((s8 *)arg1 + 4), *(s32 *)((s8 *)arg1 + 8), 1, &m2c_initial_frame.view_sp10.value);
            if ((var_v0 == 0) && (((func_802DEC84(&m2c_initial_frame.view_sp10.value, &m2c_initial_frame.view_sp50.value, &m2c_initial_frame.view_sp52.value), var_s1 = &m2c_initial_frame.view_sp10.value, (m2c_initial_frame.view_sp2C.value == m2c_initial_frame.view_sp50.value)) && (m2c_initial_frame.view_sp2E.value == m2c_initial_frame.view_sp52.value)) || (var_v0 = func_802DE618(arg1, var_s1), (var_v0 == 0)))) {
                s32 var_v0_a1;
                var_a0 = 0;
                if (!(*(u16 *)((s8 *)var_s1 + 0x18) & 1)) {
                    temp_a1 = var_s1;
                    var_s1 = &m2c_initial_frame.view_sp30.value;
                    __repair_phase_var_v0 = func_802DE330(arg1, temp_a1, var_s1);
                    if (__repair_phase_var_v0 == 0) {
                        var_a0 = 0;
                        if (!(m2c_initial_frame.view_sp48.value & 1)) {
                            return 0xB;
                        }
                        goto block_10;
                    }
                    return __repair_phase_var_v0;
                }
block_10:
                var_v1 = arg1;
                do {
                    temp_v0 = *((u8 *)var_s1 + var_a0);
                    var_a0 += 1;
                    *(u8 *)((s8 *)var_v1 + 0xC) = temp_v0;
                    var_v1 = (s8 *)arg1 + var_a0;
                } while (var_a0 < 0x20);
                *(s32 *)((s8 *)arg1 + 0x4C) = (s32)*((u8 *)var_s1 + 0x1B);
                temp_v1 = *((u8 *)var_s1 + 0x1A);
                *(s32 *)((s8 *)arg1 + 0x50) = 0x10;
                *(s32 *)((s8 *)arg1 + 0x54) = 8;
                *(u8 *)((s8 *)arg1 + 0x64) = temp_v1;
                *(s32 *)((s8 *)arg1 + 0x60) = (s32)(((temp_v1 & 0xFF) * 2) + 3);
                temp_v0_2 = (*(u8 *)((s8 *)arg1 + 0x64) + 1) * 8;
                *(s32 *)((s8 *)arg1 + 0x58) = temp_v0_2;
                *(s32 *)((s8 *)arg1 + 0x5C) = (s32)(temp_v0_2 + (*(u8 *)((s8 *)arg1 + 0x64) * 8));
                temp_v0_2 = func_80114D60(*(s32 *)((s8 *)arg1 + 4), *(s32 *)((s8 *)arg1 + 8), 7, (s8 *)arg1 + 0x2C);
                var_v0_a1 = temp_v0_2;
                if (temp_v0_2 == 0) {
                    var_v0_a1 = func_802DD200(arg1);
                    *(s32 *)((s8 *)arg1 + 0) = (s32)(*(s32 *)((s8 *)arg1 + 0) | 1);
                }
                return var_v0_a1;
            }
        }
    }
    return var_v0;
}
