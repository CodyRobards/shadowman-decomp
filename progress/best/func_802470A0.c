typedef struct { void *obj; s32 id; } Rec;

s32 func_802393D4();
void *func_8026A828();
void func_8026B618();
void func_8026B718();
extern u8 D_203A10[];
extern u8 D_2473F0[];
extern u8 D_8002DBD0[];
extern s32 D_80075510;
extern u8 D_8007558C[];
extern u8 D_8007DB78[];

void func_802470A0(s32 arg0, s32 arg1) {
    Rec *rec;
    void *ent;
    
    f32 c;
    f32 d;
    f32 e;
    void *temp;

    (rec = (Rec *)(D_8002DBD0 + arg1 * 0x10))->obj = func_8026A828(D_8007558C, D_8007558C - 0xC, arg0, 0, arg1);
    func_802393D4(rec->obj, D_80075510);
    *(void **)((u8 *)rec->obj + 0x10) = D_2473F0;
    *(s16 *)((u8 *)rec->obj + 0x14) = arg1;
    rec->id = arg0;
    ent = *(void **)((u8 *)rec->obj + 8);
    *(u16 *)((u8 *)*(void **)((u8 *)ent + 0x64) + 0x3C) &= 0xFFFB;

    if (arg1 == 1) {
u8 *p;

        temp = (void *)(D_203A10);
        p = temp; p = (void *)((char *)p + (s32)(arg0 * 0x2C));
        do { c = *(f32 *)0x202C50;
        *(f32 *)((u8 *)ent + 0x18) = c;
        *(f32 *)((u8 *)ent + 0x24) = *(f32 *)(p + 0xC);
        *(s32 *)((u8 *)ent + 0x1C) = 0;
        *(s32 *)((u8 *)ent + 0x20) = 0;
        *(f32 *)((u8 *)ent + 0x28) = -*(f32 *)(p + 0x10);
        *(f32 *)((u8 *)ent + 0x2C) = -*(f32 *)(p + 0x14);
        do { if (arg0 == 6) {
            *(f32 *)((u8 *)ent + 0x28) = *(f32 *)0x202C54;
        } } while (0);
        if (arg0 == 0x14) {
            *(f32 *)((u8 *)ent + 0x28) = *(f32 *)0x202C58;
        }
        if (arg0 == 0x1D) {
            *(f32 *)((u8 *)ent + 0x28) = *(f32 *)0x202C5C;
        } } while (0);
    } else {
u8 *p;

        p = (void *)(D_203A10); do { p = (void *)((char *)p + (s32)(arg0 * 0x2C)); } while (0);
        d = *(f32 *)0x202C60;
        *(s32 *)((u8 *)ent + 0x18) = 0;
        *(s32 *)((u8 *)ent + 0x20) = 0;
        *(f32 *)((u8 *)ent + 0x1C) = d;
        *(f32 *)((u8 *)ent + 0x24) = -*(f32 *)(p + 0xC);
        *(f32 *)((u8 *)ent + 0x28) = *(f32 *)(p + 0x10);
        *(f32 *)((u8 *)ent + 0x2C) = -*(f32 *)(p + 0x14);
        if (arg0 == 8) {
            e = *(f32 *)0x202C64;
            *(f32 *)((u8 *)ent + 0x18) = e;
        }
    }
    if (D_8007DB78[arg1 + 0x2C] & 1) {
        func_8026B618(arg1, 0);
        func_8026B718(arg1, -1);
    }
}
