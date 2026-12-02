f32 func_801132A0(void);
f32 func_80113BE0(void);
extern s32 jtbl_202728[];
extern s32 jtbl_202760[];

typedef struct { f32 x, y, z; } F32x3;
s32 *func_8023FF04(void *arg0, void *arg1_in, s32 arg2) {
  void * arg1;
    f32 sp14[3];
    s32 var_s0;
    s32 var_s2;
  arg1 = arg1_in;
  arg1_in = 0;

    var_s2 = 0;
    do { if ((var_s0 = arg2) >= 0xC) {
        var_s0 -= 0xC;
        var_s2 = 1;
    } } while (0);
    if ((u32) var_s0 < 0xCU) {
        return (s32 *)jtbl_202728[var_s0];
    }
    func_80113BE0();
    func_801132A0();
    func_80113BE0();
    func_801132A0();
    func_80113BE0();
    func_801132A0();
    if ((u32) var_s0 < 0xCU) {
        return (s32 *)jtbl_202760[var_s0];
    }
    if (var_s2 != 0) {
        sp14[0] = -sp14[0];
        sp14[2] = -sp14[2];
        sp14[1] = -sp14[1];
    }
    *(s32 *)arg1 = arg2;
    *(F32x3 *)((char *)(arg1) + 0x4) = *(F32x3 *)&sp14[0];
    return (s32 *)jtbl_202760;
}
