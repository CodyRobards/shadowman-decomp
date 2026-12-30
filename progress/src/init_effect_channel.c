typedef struct { char pad0[8]; f32 unk8; char padC[8]; s32 unk14; s32 unk18; f32 unk1C; char pad20[0x12]; u8 unk32; char pad33[2]; u8 unk35; char pad36[2]; } E200E6C;
typedef struct { char pad0[0x30]; s32 unk30[2]; s32 unk38[2]; s32 unk40[2]; s8 unk48[4]; f32 unk4C[2]; f32 unk54[2]; s32 unk5C[2]; s32 unk64[2]; } S8007DB78;
extern E200E6C *gEffectSets[];
extern S8007DB78 gEffectState;
extern int get_effect_index(int a);

/**
 * Initialises one effect channel from its selected effect definition: stores the starting effect index
 * and copies the definition's float and integer parameters into the per-channel state, falling back to
 * ROM defaults when a parameter is not overridden by the definition.
 */
void init_effect_channel(s32 channel, s8 effectIndex)
{
    E200E6C *effectDef;

    if (gEffectState.unk30[channel] != -1) {
        gEffectState.unk40[channel] = 0;
        gEffectState.unk48[channel] = effectIndex;
        effectDef = &gEffectSets[gEffectState.unk30[channel]][get_effect_index(channel)];
        if (effectDef->unk32 == 1) {
            gEffectState.unk4C[channel] = effectDef->unk8;
        } else {
            gEffectState.unk4C[channel] = *(f32 *)0x20E328;
        }
        if (effectDef->unk35 == 1) {
            gEffectState.unk54[channel] = effectDef->unk1C;
        } else {
            gEffectState.unk54[channel] = *(f32 *)0x20E32C;
        }
        gEffectState.unk5C[channel] = effectDef->unk14;
        gEffectState.unk64[channel] = effectDef->unk18;
    }
}

