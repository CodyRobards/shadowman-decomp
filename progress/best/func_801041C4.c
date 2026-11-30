typedef struct {
    u16 cnt0;
    u16 cnt1;
    u16 cnt2;
    u16 pad;
    s32 *list0[16];
    s32 *list1[16];
    void *buf;
} Tbl;
extern Tbl D_8004A510;
extern s32 *D_8004AD78[];
extern s32 *D_8004AD7C;
extern s32 D_100540;
extern s32 D_8004A5A0;
s32 func_80103878(s32, s32, s32 *);
u16 func_80104114(s32 *);
void *memcpy(void *, const void *, u32);

void func_801041C4(void) {
    s32 *p_1;
    s32 *p_2;
    s32 i;
    D_8004A510.cnt2 = 0x64;
    D_8004A510.buf = (void *)func_80103878(0x7D0, 3, &D_100540);
    D_8004A510.cnt0 = func_80104114(D_8004AD78[0]);
    do { p_1 = D_8004AD78[0];
    D_8004A510.cnt1 = func_80104114(D_8004AD78[1]);
    for (i = 0; i < D_8004A510.cnt0; i++) {
        D_8004A510.list0[i] = p_1;
        p_1 = (s32 *)*p_1;
    }
    p_2 = D_8004AD7C;
    for (i = 0; i < D_8004A510.cnt1; i++) {
        D_8004A510.list1[i] = p_2;
        p_2 = (s32 *)*p_2;
    } } while (0);
    memcpy(D_8004A510.buf, &D_8004A5A0, D_8004A510.cnt2 * 0x14);
}
