extern void spawn_sprite(f32, f32, s32, s32, f32, f32, s32, s32, s32, s32, s32);
extern s32 acquire_object(s32);
extern s32 gLoadedObject;
extern s32 gEffectColor;

/**
 * Acquires the effect emitter's object (word at emitter+0x40) into gLoadedObject and, if it loaded,
 * spawns one sprite at the emitter position (emitter+0x54..0x5C) sized by the float at +0x20, scaled
 * by the ROM constant at 0x216668 and coloured from gEffectColor, with the display word at the loaded
 * object plus 16 times the frame index converted from the float at +0x34 (the explicit 2^31 split
 * below is match-required float-to-int conversion code). Called through a pointer/table rather than
 * directly.
 */
void spawn_sprite_for_effect_emitter(void *emitter)
{
    s8 *emitterBytes = emitter;
    s32 object = acquire_object(*(s32 *)(emitterBytes + 0x40));
    s32 *loadedObjectPtr = &gLoadedObject;
    *loadedObjectPtr = object;
    if (object != 0) {
        u8 *colourBytes = (u8 *)&gEffectColor;
        f32 sizeY = *(f32 *)(emitterBytes + 0x20);
        f32 scale = *(f32 *)0x216668;
        s32 colourR = colourBytes[0];
        s32 colourG = colourBytes[1];
        s32 colourB = colourBytes[2];
        s32 colourA = colourBytes[3];
        spawn_sprite(*(f32 *)(emitterBytes + 0x54), *(f32 *)(emitterBytes + 0x58),
                      *(s32 *)(emitterBytes + 0x5C), *(s32 *)(emitterBytes + 0x20),
                      sizeY, scale, colourR, colourG, colourB, colourA, ({
        f32 frameFloat = *(f32 *)(emitterBytes + 0x34);
        f32 conversionLimit = *(f32 *)0x21666C;
        s32 frameIndex;
        s32 *loadedObjectBase = loadedObjectPtr;
        if (!(conversionLimit <= frameFloat)) {
            frameIndex = (s32)frameFloat;
        } else {
            frameFloat -= conversionLimit;
            frameIndex = (s32)frameFloat;
            frameIndex |= 0x80000000;
        }
            *loadedObjectBase + frameIndex * 16;
        }));
    }
}
