typedef struct { u8 pad[0x36]; u16 flags; s16 v38; } S;
typedef struct { u8 pad[0xC]; u16 timer; u8 pad2[1]; u8 b; } T;
typedef struct { u8 pad[2]; u8 b2; u8 pad2[7]; u8 bA; u8 pad3[0x81]; u8 b8C; u8 pad4[3]; s32 w90; } U;
extern s32 gPadButtons;
extern u16 D_8007DB74;
extern T D_8007DB68;
extern U gEffectState;
extern void mark_object_finished(void);
extern f32 get_menu_alpha(S *, s32);
void func_802DAA8C(S *a) {
    f32 f;
    if (!(a->flags & 0x100) && gPadButtons == 0) {
        if ((s16)--D_8007DB68.timer <= 0) {
            mark_object_finished();
            gEffectState.w90 = 1;
            gEffectState.b8C = 5;
            gEffectState.b2 = 1;
            gEffectState.bA = 1;
        }
    } else {
        D_8007DB74 = 0x708;
    }
    f = get_menu_alpha(a, a->v38) * *(f32 *)0x2D70D8;
    {
        T *p = &D_8007DB68;
        f32 limit = *(f32 *)0x2D70DC;
        u32 v;
        if (!(limit <= f)) {
            v = (s32)f;
        } else {
            v = (s32)(f - limit) | 0x80000000;
        }
        p->b = v;
    }
}

