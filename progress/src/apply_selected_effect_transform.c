extern u8 gEffectState[];
extern s32 gEffectTableIndex, gEffectCodeIndex, D_21A15C[], gEffectTriggers[];
extern f32 gEffectSpawnTransforms[];
extern s32 flag_list_met(s32);

/**
 * Applies the selected effect's spawn transform to a freshly spawned object
 * (called by spawn_actor for type 0x1D). Picks the effect index the same way
 * select_next_effect does: the current table entry's effect code when
 * gEffectState mode is 4-5, the cycling gEffectCodeIndex when flag 0x8D is
 * clear, otherwise the first gEffectTriggers entry whose condition list is
 * met. Then copies that entry of gEffectSpawnTransforms (a position/rotation
 * pair) into the object at +0x24 (position) and +0x18 (rotation).
 */
void apply_selected_effect_transform(u8 *object) {
    s32 effectIndex=0, *p;
    f32 *position, *rotation;
    f32 posX,posY,posZ;
    f32 rotX,rotY,rotZ;
    if ((u32)(gEffectState[0x8C]-4)<2) { struct Row_ { s32 pad[4]; s32 effectCodeIndex; } *t = (struct Row_ *)D_21A15C; effectIndex = t[gEffectTableIndex].effectCodeIndex; }
    else if (gEffectState[0x8D]==0) effectIndex=gEffectCodeIndex;
    else {
        while (gEffectTriggers[effectIndex*3] != 0) {
            if (flag_list_met(gEffectTriggers[effectIndex*3])) break;
            effectIndex++;
        }
    }
    {
        u8 *base = (u8 *)gEffectSpawnTransforms;
        s32 i = effectIndex * 2;
        position = (f32 *)(base + (i + effectIndex) * 8);
        i++;
        rotation = (f32 *)(base + (i * 2 + i) * 4);
    }
    posX=position[0]; posY=position[1]; posZ=position[2];
    rotX=rotation[0]; rotY=rotation[1]; rotZ=rotation[2];
    *(f32 *)(object+0x24)=posX; *(f32 *)(object+0x28)=posY; *(f32 *)(object+0x2c)=posZ;
    *(f32 *)(object+0x18)=rotX; *(f32 *)(object+0x1c)=rotY; *(f32 *)(object+0x20)=rotZ;
}
