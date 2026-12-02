extern void func_80246F50(s32, s32);
extern u8 D_80030630[];
extern u8 D_80074C48[];

s32 func_802601F4(s32 arg0) {
int __repair_constant = 8;

    u8 *__base_D_80030630;
    u8 *var_s0;
    u8 *counts;
    u8 temp_v1;
    u8 t;

    __base_D_80030630 = D_80030630;
    counts = D_80074C48;
    var_s0 = __base_D_80030630;
loop_1:
    if (*(s16 *)var_s0 == arg0 && (temp_v1 = var_s0[3], (temp_v1 & 0x38) != 0)) {
        if (temp_v1 & 0x10) {
            var_s0[3] = temp_v1 & 0xEF;
            func_80246F50(-1, 0);
        }
        if (var_s0[3] & 0x20) {
            var_s0[3] &= 0xDF;
            func_80246F50(-1, 1);
        }
        switch (arg0) {
        case 23:
            t = --counts[1];
            if ((s8) t > 0) var_s0[3] |= 8;
            break;
        case 20:
            t = --counts[0];
            do { do { if ((s8) t > 0) var_s0[3] |= __repair_constant; } while (0); } while (0);
            break;
        case 1:
            t = --counts[2];
            if ((s8) t > 0) var_s0[3] |= 8;
            break;
        default:
            var_s0[3] &= 0xF7;
            goto block_19;
        }
    } else {
block_19:
        var_s0 += 0x20;
        if (var_s0 < __base_D_80030630 + 0x3C0) goto loop_1;
    }
    return 0;
}
