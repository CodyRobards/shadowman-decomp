typedef struct { char pad0[8]; f32 unk8; char padC[8]; s32 unk14; s32 unk18; f32 unk1C; char pad20[0x12]; u8 unk32; char pad33[2]; u8 unk35; char pad36[2]; } E200E6C;
typedef struct { char pad0[0x30]; s32 unk30[2]; s32 unk38[2]; s32 unk40[2]; s8 unk48[4]; f32 unk4C[2]; f32 unk54[2]; s32 unk5C[2]; s32 unk64[2]; } S8007DB78;
extern E200E6C *gEffectSets[];
extern S8007DB78 gEffectState;
extern int get_effect_index(int a);

void init_effect_channel(s32 arg0, s8 arg1)
{
    E200E6C *e;

    if (gEffectState.unk30[arg0] != -1) {
        gEffectState.unk40[arg0] = 0;
        gEffectState.unk48[arg0] = arg1;
        e = &gEffectSets[gEffectState.unk30[arg0]][get_effect_index(arg0)];
        if (e->unk32 == 1) {
            gEffectState.unk4C[arg0] = e->unk8;
        } else {
            gEffectState.unk4C[arg0] = *(f32 *)0x20E328;
        }
        if (e->unk35 == 1) {
            gEffectState.unk54[arg0] = e->unk1C;
        } else {
            gEffectState.unk54[arg0] = *(f32 *)0x20E32C;
        }
        gEffectState.unk5C[arg0] = e->unk14;
        gEffectState.unk64[arg0] = e->unk18;
    }
}

