extern void *alLink(void *, void *);
extern void alUnlink(void *);
extern s32 func_80106240(void *, s32, s32, s32, u32, s32, void *);
extern s32 func_801176C0(u32);
extern s32 D_8001FE00;
extern s32 D_8001FE08;
extern s32 D_8004AEA8;
extern u8 D_8004E120[];
extern void *D_8004E124;
extern u8 D_8004E630[];
extern u8 D_8004E648[];

typedef struct { void *m0; char pad4[0x4]; u32 m8; s32 mC; s32 m10; } Rec_var_s1;
typedef struct { void *m0; s32 m4; s32 m8; s32 mC; u32 m10; } Rec_temp_s1;

s32 func_8010B17C(s32 arg0, s32 arg1) {
    u8 *__base_D_8004E120;
    void *var_s0_2;
    void *var_s1;
    
    
    u32 temp_s3;
    u32 temp_s2;
    u32 temp_v0;
    u32 temp_v1;
    s32 temp;
    s32 upd1;

    temp = arg0 + D_8004AEA8;
    var_s0_2 = NULL;
    var_s1 = D_8004E124;
    temp_s3 = temp;
    if ((temp_s3 & 0xF0000000) == 0x80000000) {
        return func_801176C0(temp_s3);
    }
    while (var_s1 != NULL) {
        temp_v0 = ((Rec_var_s1 *)var_s1)->m8;
        temp_v1 = temp_v0 + 0x300;
        if (temp_s3 >= temp_v0) {
            var_s0_2 = var_s1;
            if ((s32)temp_v1 < (s32)(temp_s3 + arg1)) {
                var_s1 = ((Rec_var_s1 *)var_s1)->m0;
                continue;
            }
            ((Rec_var_s1 *)var_s1)->mC = D_8001FE00;
            return func_801176C0(((Rec_var_s1 *)var_s1)->m10 + temp_s3 - ((Rec_var_s1 *)var_s1)->m8);
        }
        break;
    }
    __base_D_8004E120 = D_8004E120;
    var_s1 = *(void **)(__base_D_8004E120 + 8);
    *(void **)(__base_D_8004E120 + 8) = ((Rec_temp_s1 *)var_s1)->m0;
    alUnlink(var_s1);
    if (var_s0_2 != NULL) {
        alLink(var_s1, var_s0_2);
        temp = temp_s3 & 1;
    } else {
        var_s0_2 = *(void **)(__base_D_8004E120 + 4);
        if (var_s0_2 != NULL) {
            *(void **)(__base_D_8004E120 + 4) = var_s1;
            ((Rec_temp_s1 *)var_s1)->m0 = var_s0_2;
            ((Rec_temp_s1 *)var_s1)->m4 = 0;
            ((Rec_temp_s1 *)var_s0_2)->m4 = (s32)var_s1;
        } else {
            *(void **)(__base_D_8004E120 + 4) = var_s1;
            ((Rec_temp_s1 *)var_s1)->m4 = 0;
            ((Rec_temp_s1 *)var_s1)->m0 = NULL;
        }
        temp = temp_s3 & 1;
    }
    temp_s3 = temp_s3 - temp;
    temp_s2 = ((Rec_temp_s1 *)var_s1)->m10;
    ((Rec_temp_s1 *)var_s1)->m8 = temp_s3;
    ((Rec_temp_s1 *)var_s1)->mC = D_8001FE00;
    upd1 = D_8001FE08;
    upd1 += 1;
    D_8001FE08 = upd1;
    func_80106240(D_8004E648 + D_8001FE08 * 0x14, 1, 0, temp_s3, temp_s2, 0x300, D_8004E630);
    return func_801176C0(temp_s2) + temp;
}
