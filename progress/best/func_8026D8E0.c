/* machine draft cut due to missing jump table bytes */
extern s32 D_80030FC0; extern u32 D_80074BB0; extern s32 D_80075F10; extern s32 D_80075F14; extern s32 jtbl_211D90;
s32 *func_8026D8E0(void) { if ((u32)D_80074BB0 < 0x15U) return *(s32 **)((char *)&jtbl_211D90 + (D_80074BB0 << 2)); D_80075F10=0; D_80075F14=0; D_80030FC0=0; return &D_80030FC0; }
