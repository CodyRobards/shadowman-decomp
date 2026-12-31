extern void spawn_sprite(f32, f32, s32, s32, f32, f32, s32, s32, s32, s32, s32);
extern s32 acquire_object(s32);
extern s32 gLoadedObject;
extern s32 gEffectColor;

/**
 * Acquires the effect object named at +0x40 in the source record and stores
 * it in gLoadedObject. If an object was acquired, spawns a sprite at the
 * record's position (+0x54/+0x58/+0x5C) sized by the float at +0x20 and the
 * ROM constant at 0x21661C, tinted with the four bytes of gEffectColor. The
 * object's frame entry is picked from the float at +0x34: the value is
 * truncated to an index, and once it reaches the ROM limit at 0x216620 the
 * excess is used instead with the entry's flag bit (0x80000000) set; the
 * entry is 16 bytes into the loaded object.
 */
void spawn_acquired_effect_sprite(void *effectSource)
{
    s8 *source = effectSource;
    s32 loadedObjectId = acquire_object(*(s32 *)(source + 0x40));
    s32 *loadedObjectPtr = &gLoadedObject;
    *loadedObjectPtr = loadedObjectId;
    if (loadedObjectId != 0) {
        u8 *color = (u8 *)&gEffectColor;
        f32 size = *(f32 *)(source + 0x20);
        f32 scale = *(f32 *)0x21661C;
        s32 colorR = color[0];
        s32 colorG = color[1];
        s32 colorB = color[2];
        s32 colorA = color[3];
        spawn_sprite(*(f32 *)(source + 0x54), *(f32 *)(source + 0x58),
                      *(s32 *)(source + 0x5C), *(s32 *)(source + 0x20),
                      size, scale, colorR, colorG, colorB, colorA, ({
        f32 frameFloat = *(f32 *)(source + 0x34);
        f32 frameLimit = *(f32 *)0x216620;
        s32 frameIndex;
        s32 *frameObjectPtr = loadedObjectPtr;
        if (!(frameLimit <= frameFloat)) {
            frameIndex = (s32)frameFloat;
        } else {
            frameFloat -= frameLimit;
            frameIndex = (s32)frameFloat;
            frameIndex |= 0x80000000;
        }
            *frameObjectPtr + frameIndex * 16;
        }));
    }
}
