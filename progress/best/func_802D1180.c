extern u32 D_800458E0;
extern s32 D_8005E9FC;
s32 func_802364D0(s32);
s16 func_8023648C(s32);
s32 func_8023646C(s32);
f32 func_80236544(s32);
s32 func_80233D40(s32);
typedef struct { f32 f; s32 p; } VE;
typedef struct E {
    s16 type; s16 cnt; f32 a, b, c; f32 d, e, f; s32 g; f32 h, i, j;
    f32 pad2C, pad30; VE *vp; f32 k, l; s16 m, n; u8 *str; f32 o, p;
    s16 q, r, s; s16 pad56[3];
} E;

void func_802D1180(E *arg0, s32 arg1, volatile s32 arg2, volatile s32 arg3) {
    u32 i, k;
    u16 off;
    s32 n;
    s32 cnt;
    s32 cnt_b1;
    u16 c;
    f32 half;
    n = func_8023648C(D_8005E9FC);
    func_8023648C(D_8005E9FC);
    func_802364D0(D_8005E9FC);
    off = 0;
    for (i = 0; i < D_800458E0; i++) arg0[i].type = -1;
    i = 0;
    do {
if (i < (u32)n) {
        half = *(const f32 *)0x218898;
        do {
        (&arg0[i])->type = func_8023646C(D_8005E9FC) & 0xFF;
        (&arg0[i])->s = func_8023646C(D_8005E9FC) & 0xFF;
        (&arg0[i])->m = func_8023648C(D_8005E9FC);
        (&arg0[i])->n = func_8023648C(D_8005E9FC);
        (&arg0[i])->a = func_80236544(D_8005E9FC);
        (&arg0[i])->b = func_80236544(D_8005E9FC);
        (&arg0[i])->c = func_80236544(D_8005E9FC);
        (&arg0[i])->h = (&arg0[i])->a; (&arg0[i])->i = (&arg0[i])->b; (&arg0[i])->j = (&arg0[i])->c;
        (&arg0[i])->d = func_8023648C(D_8005E9FC);
        (&arg0[i])->e = func_80236544(D_8005E9FC);
        (&arg0[i])->f = func_8023648C(D_8005E9FC) * half;
        (&arg0[i])->o = func_8023648C(D_8005E9FC) * half;
        (&arg0[i])->p = func_8023648C(D_8005E9FC) * half;
        (&arg0[i])->q = func_8023648C(D_8005E9FC);
        (&arg0[i])->r = func_8023648C(D_8005E9FC);
        (&arg0[i])->k = func_8023648C(D_8005E9FC) * half;
        (&arg0[i])->l = func_8023648C(D_8005E9FC) * half;
        (&arg0[i])->g = func_80233D40(D_8005E9FC);
        cnt = (&arg0[i])->type;
        if ((int)cnt < 6) {
            if ((int)cnt >= 2) {
                cnt_b1 = func_8023648C(D_8005E9FC);
                (&arg0[i])->vp = (VE *)(*(&arg2) + off);
                off += cnt_b1 * 8;
                (&arg0[i])->cnt = cnt_b1;
                while (off & 3) off++;
                for (k = 0; k < (u32)cnt_b1; k++) {
                    arg0[i].vp[k].p = *(&arg3) + (func_8023648C(D_8005E9FC) << 3);
                    (&arg0[i])->vp[k].f = func_8023648C(D_8005E9FC) * half;
                }
            }
        }
        if ((&arg0[i])->type == 5) {
            c = func_8023646C(D_8005E9FC) & 0xFF;
            (&arg0[i])->str = (u8 *)(*(&arg2) + off);
            off += c + 1;
            while (off & 3) off++;
            for (k = 0; k < (u32)c; k++) arg0[i].str[k] = func_8023646C(D_8005E9FC);
            (&arg0[i])->str[c] = 0;
        }
            i++;
        } while (i < (u32)n);
    }
    } while (0);
}
