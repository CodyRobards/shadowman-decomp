extern s32 gLoadedObject;
extern u8 gEffectColor[];
extern s32 acquireObject(s32);
extern void spawnSprite(f32, f32, s32, s32, f32, f32, s32, s32, s32, s32, s32);

void acquire_and_spawn_offset_sprite(void *arg0, void *arg1) {
    f32 sp30[3];
    s32 temp;
    s32 idx;

    temp = acquireObject(*(s32 *)((u8 *)arg0 + 0x6C));
    gLoadedObject = temp;
    if (temp != 0) {
        sp30[0] = *(f32 *)((u8 *)arg0 + 0x0) + *(f32 *)((u8 *)arg1 + 0x54);
        sp30[1] = *(f32 *)((u8 *)arg0 + 0x4) + *(f32 *)((u8 *)arg1 + 0x58);
        sp30[2] = *(f32 *)((u8 *)arg0 + 0x8) + *(f32 *)((u8 *)arg1 + 0x5C);
        idx = (s32)*(f32 *)((u8 *)arg0 + 0x58);
        spawnSprite(sp30[0], sp30[1], *(s32 *)&sp30[2], *(s32 *)((u8 *)arg0 + 0x4C),
                      *(f32 *)((u8 *)arg0 + 0x4C), *(f32 *)0x216834, gEffectColor[0],
                      gEffectColor[1], gEffectColor[2], gEffectColor[3],
                      temp + idx * 16);
    }
}

