/* PC port of in-build asm function func_802CC388 (periodic ambient spawn/update). */
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

extern u32 func_80113AD0(void);
extern void func_8023E724(void *arg0, s32 arg1, void *arg2, void *arg3);
extern void *func_802978E4(s32 arg0, s32 arg1, f32 arg2);

void func_802CC388(s32 arg0) {
    u32 v;
    float vec[3];
    float constv[3];
    f32 dy;
    f32 threshold;

    if (arg0 == 0) {
        return;
    }
    v = func_80113AD0();
    if ((v % (u32)arg0) != 0) {
        return;
    }
    vec[0] = 0.0f;
    vec[1] = 0.0f;
    vec[2] = 0.0f;
    constv[0] = *(volatile f32 *)(unsigned long)0x2186F8UL;
    constv[1] = *(volatile f32 *)(unsigned long)0x2186FCUL;
    constv[2] = *(volatile f32 *)(unsigned long)0x218700UL;
    func_8023E724((void *)(unsigned long)0x80075518UL, *(volatile s32 *)(unsigned long)0x80072C18UL, vec, vec);
    dy = *(volatile f32 *)(unsigned long)0x80075590UL - vec[1];
    threshold = *(volatile f32 *)(unsigned long)0x800754F0UL + dy - *(volatile f32 *)(unsigned long)0x218704UL;
    if (threshold > 0.0f) {
        func_802978E4((s32)(unsigned long)vec, (s32)(unsigned long)constv,
                      *(volatile f32 *)(unsigned long)0x8006E6E8UL);
    }
}
