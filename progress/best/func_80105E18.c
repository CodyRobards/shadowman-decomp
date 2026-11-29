s32 func_80105D98(s32);
s32 func_80115C90(s32);
extern s32 D_8004AEB8;
extern s32 D_8004AEC4;

void func_80105E18(void) {
    s32 *s0;
    s32 *s1;

    s0 = (s32 *)D_8004AEB8;
    s1 = (s32 *)&D_8004AEB8;
    if (s0[4] & 4)
    {
      D_8004AEB8 = 0;
      if (func_80115C90(s0[0]) != 0)
      {
        s0[4] = (s0[4] & ~4) | 8;
        if (s1[3] != 0) {
            s0[3] = s1[3];
        } else {
            s0[3] = 0;
        }
        D_8004AEC4 = (s32)s0;
        return;
    }
    }
    s0[4] = s0[4] & ~1;
    func_80105D98((s32)s0);
}
