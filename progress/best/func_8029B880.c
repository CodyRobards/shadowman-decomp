extern s32 D_8002C1B0;
extern u8 D_800619F0[];
extern u8 D_8007DB78[];
s32 func_80296698();
s32 func_80296738();
void func_80297174();
s32 func_8021E990(f32, f32, u8, u8, f32, f32, f32, f32, s32, s32, s32, s32, s32);
typedef struct Rec_func_8029B880_p { u8 pad0[0x14]; f32 m14; } Rec_func_8029B880_p;
inline static f32 inline_fn(void *arg0, int arg1) { return *((f32 *)(((u8 *)arg0) + arg1)); }

void func_8029B880(void *arg0)
{
    u8 *D_800619F0_base;
    f32 temp_f0;
    s32 temp_s0;
    s32 temp_v0;
    Rec_func_8029B880_p *p;
    p = (Rec_func_8029B880_p *) D_8007DB78;

    *((f32 *)(((u8 *)arg0) + 0)) = inline_fn(arg0, 0) + ((*((f32 *)(((u8 *)arg0) + 0x18))) * p->m14);
    *((f32 *)(((u8 *)arg0) + 4)) = inline_fn(arg0, 4) + ((*((f32 *)(((u8 *)arg0) + 0x1C))) * p->m14);
    *((f32 *)(((u8 *)arg0) + 8)) = inline_fn(arg0, 8) + (inline_fn(arg0, 0x20) * p->m14);
    func_80297174(arg0, *((s32 *)(((u8 *)arg0) + 0x5C)));
    *((f32 *)(((u8 *)arg0) + 0x4C)) = (inline_fn(arg0, 0x54) / inline_fn(arg0, 0x50)) * (*((f32 *)(((u8 *)arg0) + 0xC)));
    temp_f0 = inline_fn(arg0, 0x54) - p->m14;
    *((f32 *)(((u8 *)arg0) + 0x54)) = temp_f0;
    if (temp_f0 <= 0.0f)
    {
        *((f32 *)(((u8 *)arg0) + 0x54)) = 0.0f;
    }
    temp_v0 = func_80296738(*((s32 *)(((u8 *)arg0) + 0x6C)));
    D_8002C1B0 = temp_v0;
    if (temp_v0 != 0)
    {
        (void) (&temp_s0);
        temp_s0 = (s32) (*((f32 *)(((u8 *)arg0) + 0x58)));
        if (temp_s0 >= func_80296698(*((s32 *)(((u8 *)arg0) + 0x6C))))
        {
            *((f32 *)(((u8 *)arg0) + 0x54)) = 0.0f;
            return;
        }
        if (D_8002C1B0 != 0)
        {
            do
            {
                D_800619F0_base = D_800619F0;
                do { do { func_8021E990(*((f32 *)(((u8 *)arg0) + 0)), inline_fn(arg0, 4), D_800619F0_base[0], D_800619F0_base[1], inline_fn(arg0, 8), inline_fn(arg0, 0x4C), inline_fn(arg0, 0x4C), *((f32 *) 0x215BAC), D_800619F0_base[0], D_800619F0_base[1], D_800619F0_base[2], D_800619F0_base[3], D_8002C1B0 + (temp_s0 * 0x10)); } while (0); } while (0);
            }
            while (0);
        }
    }
}
