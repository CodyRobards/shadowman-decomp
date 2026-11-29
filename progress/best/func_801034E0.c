s32 func_80103564(s32, s32, void *, u32);
s32 func_801035A4();
void *func_80103E10();
extern s32 D_110000;
extern u32 D_80000318;
extern s32 D_8004AD78;

void func_801034E0(void) {
    s32 tmp;
    u32 val;
    u32 *p;
    void **base;

    base = (void **)&D_8004AD78;
    func_801035A4();
    base[0] = func_80103E10();
    p = (u32 *)base[0];
    ((s32 *)base)[1] = 0;
    p[2] = 0x80000000 | (u32)&D_110000;
    tmp = p[3] & 0xFF000000;
    val = D_80000318;
    p[3] = tmp;
    if (val > 0x5FFFFF) {
      s32 tmp_1;
        tmp_1 = 0x600000;
      p[3] = 0x600000 | (p[3] & 0xFF000000);
    } else {
      s32 tmp_2;
        tmp_2 = val & 0xFFFFFF;
      do { p[3] = (p[3] & 0xFF000000) | tmp_2; } while (0);
    }
    
    p[3] = (p[3] & 0xFF000000) | (((p[3] & 0xFFFFFF) - p[2]) & 0xFFFFFF);
}
