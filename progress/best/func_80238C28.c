/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_BITS_F32(expr) (m2c_bits = (u32)(expr), *(f32 *)&m2c_bits)
extern u32 m2c_bits;
#define M2C_PTR_FROM_F32(type, expr) ((type)(m2c_fbits = (expr), *(u32 *)&m2c_fbits))
extern f32 m2c_fbits;
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

void *func_8021E320(s32);                       /* extern */
typedef struct { u8 r, g, b; } Rgb;
extern f32 D_8002D2C8;
extern f32 D_8002D2CC;
extern f32 D_8002D2D0;
extern Rgb D_8005E9E4;
extern Rgb D_80069730;
extern u32 D_8006973C;
extern void *D_80069750;
extern s32 D_80069838;
extern s16 *D_800698A0;

void func_80238C28(void *arg0) {
    __typeof__(D_8006973C) mode;
    f32 sp10[3];
    f32 sp20[3];
    f32 k80;
    f32 k84;
    f32 k88;
    f32 temp_ft0;
    f32 temp_ft0f;
    f32 temp_ft1;
    f32 temp_fv0;
    f32 temp_fv0_2;
    f32 temp_fv0_3;
    f32 temp_fv0_4;
    f32 temp_fv0_5;
    f32 temp_fv0_6;
    f32 temp_fv0f;
    f32 temp_fv0f_2;
    f32 temp_fv1;
    f32 temp_fv1f;
    f32 var_fv1;
    s16 *var_a0;
    s16 *var_a3;
    s32 temp_v0_4;
    s32 var_v0_3;
    s8 *var_a2;
    s8 var_v0;
    u8 byte0;
  u8 byte0_web;
    u8 byte1;
  u8 byte1_web;
    u8 byte2;
  u8 byte2_web;
    void **p9750;
    u32 var_a1;
    void *temp_a0;
    void *temp_v0;
    void *temp_v0_2;
    void *temp_v0_3;

    p9750 = &D_80069750;
    D_80069838 = 0;
    temp_v0 = func_8021E320(0x68);
    *p9750 = temp_v0;
    if (temp_v0 != NULL) {
        u8 *colors;
        byte0 = D_80069730.r;
        (*(u8 *)((s8 *)temp_v0 + 4)) = byte0;
        (*(u8 *)((s8 *)temp_v0 + 0)) = byte0;
        colors = D_80069750;
        byte1 = D_80069730.g;
        colors[5] = byte1;
        colors[1] = byte1;
        colors = D_80069750;
        byte2 = D_80069730.b;
        colors[6] = byte2;
        colors[2] = byte2;
        var_a2 = temp_v0 + 8;
        if ((*(u16 *)((s8 *)arg0 + 0x7E)) & 8) {
            byte0_web = D_8005E9E4.r;
            (*(u8 *)((s8 *)var_a2 + 4)) = byte0_web;
            (*(u8 *)((s8 *)temp_v0 + 8)) = byte0_web;
            byte1_web = D_8005E9E4.g;
            (*(u8 *)((s8 *)var_a2 + 5)) = byte1_web;
            (*(u8 *)((s8 *)var_a2 + 1)) = byte1_web;
            byte2_web = D_8005E9E4.b;
            (*(u8 *)((s8 *)var_a2 + 6)) = byte2_web;
            (*(u8 *)((s8 *)var_a2 + 2)) = byte2_web;
            temp_fv0f = *(f32 *)0x20247C;
            (*(s8 *)((s8 *)var_a2 + 8)) = (s8) (s32) (-D_8002D2C8 * temp_fv0f);
            (*(s8 *)((s8 *)var_a2 + 9)) = (s8) (s32) (-D_8002D2CC * temp_fv0f);
            (*(s8 *)((s8 *)var_a2 + 0xA)) = (s8) (s32) (-D_8002D2D0 * temp_fv0f);
            var_a2 = temp_v0 + 0x18;
            D_80069838 += 1;
        }
        if ((*(u16 *)((s8 *)arg0 + 0x7E)) & 4) {
            f32 *matrix = (f32 *)((u8 *)arg0 + 0x34);
            s16 *position = (s16 *)(*(u8 **)((u8 *)arg0 + 0x64) + 0xC);
            f32 x, y, z, xx, yx, zx, xy, yy, zy, xz, yz, zz, tx;

            x = (f32)position[0];
            xx = x * matrix[0];
            y = (f32)position[1];
            yx = y * matrix[1];
            yy = y * matrix[4];
            xy = x * matrix[3];
            z = (f32)position[2];
            zy = z * matrix[5];
            sp20[1] = (xy + yy + zy) + matrix[10];
            zx = z * matrix[2];
            tx = matrix[9];
            yz = y * matrix[7];
            zz = z * matrix[8];
            xz = x * matrix[6];
            xx = (xx + yx + zx) + tx;
            var_a3 = D_800698A0;
            var_a1 = 0;
            sp20[0] = xx;
            sp20[2] = (xz + yz + zz) + matrix[11];
            do { do { mode = D_8006973C; } while (0); } while (0);
            if (mode != 0) {
                void *temp_v0_2_a1;
                u32 topBit = 0x80000000;
                f32 zero = 0.0f;
                s32 *lightCount = &D_80069838;
                temp_v0_2_a1 = var_a2 + 0xA;
                var_a0 = (s8 *) var_a3 + 0x1E;
                k80 = *(f32 *)0x202480;
                k84 = *(f32 *)0x202484;
                temp_ft0 = k84;
                k88 = *(f32 *)0x202488;
loop_6:
                if ((*var_a3 != (-1)) && (temp_fv0 = sp20[0] - (*(f32 *)((s8 *)var_a0 + (-0x1A))), sp10[0] = temp_fv0, temp_fv0_2 = sp20[1] - (*(f32 *)((s8 *)var_a0 + (-0x16))), sp10[1] = temp_fv0_2, temp_fv0f_2 = sp20[2] - (*(f32 *)((s8 *)var_a0 + (-0x12))), sp10[2] = temp_fv0f_2, temp_fv1 = (temp_fv0 * temp_fv0) + (temp_fv0_2 * temp_fv0_2) + (temp_fv0f_2 * temp_fv0f_2), temp_fv0_3 = (*(f32 *)((s8 *)var_a0 + (-0xA))), (temp_fv1 < temp_fv0_3))) {
                    u32 component;
                    temp_fv0f_2 = k80 - temp_fv1 / temp_fv0_3;
                    temp_fv0_4 = (f32)*((u8 *)var_a0 + (-2)) * temp_fv0f_2;
                    if (!(temp_ft0 <= temp_fv0_4)) {
                        component = (s32)temp_fv0_4;
                        *((u8 *)temp_v0_2_a1 - 6) = component;
                    } else {
                        component = (s32)(temp_fv0_4 - temp_ft0) | topBit;
                        *((u8 *)temp_v0_2_a1 - 6) = component;
                    }
                    *var_a2 = component;
                    temp_fv0_4 = (f32)*((u8 *)var_a0 + (-1)) * temp_fv0f_2;
                    if (!(temp_ft0 <= temp_fv0_4)) {
                        component = (s32)temp_fv0_4;
                        *((u8 *)temp_v0_2_a1 - 5) = component;
                    } else {
                        component = (s32)(temp_fv0_4 - temp_ft0) | topBit;
                        *((u8 *)temp_v0_2_a1 - 5) = component;
                    }
                    *((u8 *)temp_v0_2_a1 - 9) = component;
                    temp_fv0_6 = (f32)*((u8 *)var_a0 + (0)) * temp_fv0f_2;
                    if (!(temp_ft0 <= temp_fv0_6)) {
                        component = (s32)temp_fv0_6;
                    } else {
                        component = (s32)(temp_fv0_6 - temp_ft0) | topBit;
                    }
                    *((u8 *)temp_v0_2_a1 - 4) = component;
                    *((u8 *)temp_v0_2_a1 - 8) = component;
                    if (temp_fv1 != zero) {
                        var_fv1 = k88 / temp_fv1;
                    } else {
                        var_fv1 = *(f32 *)0x20248C;
                    }
                    (*(s8 *)((s8 *)temp_v0_2_a1 + (-2))) = (s8) (s32) (sp10[0] * var_fv1);
                    (*(s8 *)((s8 *)temp_v0_2_a1 + (-1))) = (s8) (s32) (sp10[1] * var_fv1);
                    var_a2 += 0x10;
                    (*(s8 *)((s8 *)temp_v0_2_a1 + 0)) = (s8) (s32) (sp10[2] * var_fv1);
                    temp_v0_4 = *lightCount + 1;
                    *lightCount = temp_v0_4;
                    temp_v0_2_a1 += 0x10;
                    if (temp_v0_4 < 6) {
                        goto block_27;
                    }
                } else {
block_27:
                    var_a1 += 1;
                    var_a0 += 46;
                    var_a3 += 46;
                    if (var_a1 < (u32) D_8006973C) {
                        goto loop_6;
                    }
                }
            }
        }
    }
}
