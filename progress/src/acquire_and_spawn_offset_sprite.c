extern s32 gLoadedObject;
extern u8 gEffectColor[];
extern s32 acquire_object(s32);
extern void spawn_sprite(f32, f32, s32, s32, f32, f32, s32, s32, s32, s32, s32);

/**
 * Acquires the object named at effect+0x6C (stored to gLoadedObject) and, on success,
 * spawns its sprite at the world position parent+0x54 plus the effect's local offset
 * (effect+0x0/+0x4/+0x8). The float at effect+0x58 picks the sprite word
 * (object + 16 * index); the float at effect+0x4C is passed both as the size word and
 * as the size float, the ROM float at 0x216834 is the scale, and the four
 * gEffectColor bytes are the sprite colour. Called by
 * draw_state3_effect_and_child_sprites for each child effect entry.
 */
void acquire_and_spawn_offset_sprite(void *effect, void *parent) {
    f32 worldPos[3];
    s32 object;
    s32 objectIndex;

    object = acquire_object(*(s32 *)((u8 *)effect + 0x6C));
    gLoadedObject = object;
    if (object != 0) {
        worldPos[0] = *(f32 *)((u8 *)effect + 0x0) + *(f32 *)((u8 *)parent + 0x54);
        worldPos[1] = *(f32 *)((u8 *)effect + 0x4) + *(f32 *)((u8 *)parent + 0x58);
        worldPos[2] = *(f32 *)((u8 *)effect + 0x8) + *(f32 *)((u8 *)parent + 0x5C);
        objectIndex = (s32)*(f32 *)((u8 *)effect + 0x58);
        spawn_sprite(worldPos[0], worldPos[1], *(s32 *)&worldPos[2], *(s32 *)((u8 *)effect + 0x4C),
                      *(f32 *)((u8 *)effect + 0x4C), *(f32 *)0x216834, gEffectColor[0],
                      gEffectColor[1], gEffectColor[2], gEffectColor[3],
                      object + objectIndex * 16);
    }
}
