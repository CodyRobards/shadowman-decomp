s32 func_80103480();
extern s32 D_80059794;

void func_8022C1CC(void *arg0, s32 arg1) {
    s32 idx;
    s32 var_s0;
    s32 var_s2;
    u32 half;
    s32 off;

    half = (u8) *((u8 *)arg0 + 4) >> 1;
    var_s0 = 0;
    if (*((u8 *)arg0 + 5) != 0) {
        var_s2 = 0;
        do {
            do { idx = var_s0 + (arg1 & 0xFF); } while (0);
            if (idx >= *((u8 *)arg0 + 5)) {
                idx -= *((u8 *)arg0 + 5);
            }
            func_80103480(D_80059794 + idx * half, *(s32 *)((u8 *)arg0 + 0xC) + var_s2, half);
            var_s0 += 1;
            var_s2 += half;
        } while (var_s0 < *((u8 *)arg0 + 5));
    }
    func_80103480(*(s32 *)((u8 *)arg0 + 0xC), D_80059794, half * *((u8 *)arg0 + 5));
}
