typedef s32 M2C_UNK;
typedef struct { s32 a,b; M2C_UNK *c; s32 d; } Tmp;
M2C_UNK func_80116D80(M2C_UNK*,M2C_UNK,M2C_UNK);
M2C_UNK func_80117110(Tmp*,s32,s32,M2C_UNK,M2C_UNK,M2C_UNK*,s32,s32);
M2C_UNK func_8011E150(f32);
extern M2C_UNK D_80059100;
void func_802227F0(f32 arg0) {
    M2C_UNK sp20[8];
    M2C_UNK v;
    v = func_8011E150(arg0 * *(f32 *)0x20017C);
    func_80117110((Tmp *)sp20, 0, 0, v, 0, &D_80059100, 0, 0);
    func_80116D80(&D_80059100, 0, 1);
}
