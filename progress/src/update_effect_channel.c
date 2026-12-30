typedef struct { u8 unk0; char pad1[0xB]; f32 unkC; f32 unk10; char pad14[0xC]; f32 unk20; f32 unk24; f32 unk28; f32 unk2C; u8 unk30; u8 unk31; u8 unk32; u8 unk33; u8 unk34; u8 unk35; u8 unk36; u8 unk37; } E200E6C;
typedef struct { char pad0[0x14]; f32 unk14; char pad18[0x18]; s32 unk30[2]; s32 unk38[2]; f32 unk40[2]; u8 unk48[2]; s8 unk4A[2]; f32 unk4C[2]; f32 unk54[2]; } S8007DB78;
extern E200E6C *gEffectSets[];
extern S8007DB78 gEffectState;
void init_effect_channel(s32, s32);
void set_effect_channel_flag(s32, s32);
s32 get_effect_index(s32);
s32 get_effect_channel_flag(s32);

void update_effect_channel(s32 arg0) {
    E200E6C *e;
    f32 f;
    s32 v;

    v = gEffectState.unk30[arg0];
    if (v != -1) {
        e = &gEffectSets[v][gEffectState.unk48[arg0]];
        gEffectState.unk40[arg0] += e->unk2C * gEffectState.unk14;
        if (e->unk33) {
            gEffectState.unk4C[arg0] += e->unkC;
        }
        if (e->unk34) {
            if (gEffectState.unk4C[arg0] > e->unk10) {
                gEffectState.unk4C[arg0] = e->unk10;
            }
        }
        if (e->unk36) {
            gEffectState.unk54[arg0] += e->unk20;
        }
        if (e->unk37) {
            if (gEffectState.unk54[arg0] > e->unk24) {
                gEffectState.unk54[arg0] = e->unk24;
            }
        }
        if (gEffectState.unk54[arg0] < 0.0f) {
            gEffectState.unk54[arg0] = 0.0f;
        }
        if (gEffectState.unk4C[arg0] < 0.0f) {
            gEffectState.unk4C[arg0] = 0.0f;
        }
        f = gEffectState.unk40[arg0];
        if (!(*(f32 *)0x20E310 <= f)) {
            v = (s32)f;
        } else {
            v = (s32)(f - *(f32 *)0x20E310);
v = v | 0x80000000;
        }
        if ((u8)v >= e->unk0) {
            if (e->unk30 != 1 && e->unk31 != 1) {
                if (get_effect_channel_flag(arg0) == -1) {
                    init_effect_channel(arg0, get_effect_index(arg0));
                } else {
                    init_effect_channel(arg0, gEffectState.unk4A[arg0]);
                }
                set_effect_channel_flag(arg0, -1);
            } else if (get_effect_channel_flag(arg0) != -1) {
                init_effect_channel(arg0, gEffectState.unk4A[arg0]);
                set_effect_channel_flag(arg0, -1);
            }
            if (e->unk31 == 1) {
                gEffectState.unk40[arg0] = e->unk28;
            } else {
                gEffectState.unk40[arg0] = 0;
            }
        }
    }
}

