extern char D_8005EA54[];
void func_80235470(s32, s32, void *);
extern s32 D_8002D320;
extern s32 gPlaneNormalY;
extern s32 D_8005EA58;
extern s32 gContactEntries;
extern s32 gContactEntryCount;

void func_802363A0(int __reuse_arg0, void *arg1) {
    u16 temp_v1;
    s32 *p;

    temp_v1 = *(u16 *)((s8 *)arg1 + 0x7E);
    if ((temp_v1 & 1) && (!(temp_v1 & 0x200) || (D_8002D320 == 0))) {
        func_80235470(D_8005EA58, *(s32 *)((s8 *)&D_8005EA54), arg1);
        p = &gContactEntries;
        p[gContactEntryCount * 3] = -1;
    }
}

