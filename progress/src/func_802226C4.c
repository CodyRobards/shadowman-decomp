extern u64 osGetTime(void);
extern void func_802227F0(f32);
extern u8 D_8002C270;
extern u64 D_800590D0;

void func_802226C4(u8 arg0) {
    u64 t;

    switch (arg0) {
    case 1:
        D_800590D0 = osGetTime();
        break;
    case 2:
        t = osGetTime() - D_800590D0;
        if ((f32) t * *(f32 *) 0x200170 < *(f32 *) 0x200174 && D_8002C270 != 0) {
            func_802227F0(*(f32 *) 0x200178);
        }
        break;
    }
}

