typedef struct { s32 x, y, z; } V3;
s32 draw_object(void *, s32, s32, s32);
s32 acquire_object(s32);
s32 get_model(s32, s32);
extern s32 D_8002C774;

/* Stack frame handed to draw_object (the EffectDrawFrame layout through
 * the acquired-object word at +0x80; this drawer uses no trailing words). */
typedef struct {
    char pad00[0x18];
    V3 rotation;
    V3 position;
    f32 scale;
    char pad34[0x30];
    s32 model[3];
    volatile char alpha;
    char pad71[0xF];
    s32 object;
    char pad84[8];
} AcquiredEffectFrame;

/**
 * Draw the acquired effect object once: acquire object D_8002C774, and
 * when it is available build the draw_object frame from the source
 * record (position at +0x54, rotation at +0x84, model word at +0x34),
 * with the constant scale at ROM 0x2164DC, cleared model padding words
 * and full alpha (0xFF). Does nothing when no object is acquired.
 */
void draw_acquired_effect_object(char *source) {
    AcquiredEffectFrame frame;

    frame.object = acquire_object(D_8002C774);
    if (frame.object != 0) {
        frame.position = *(V3 *)(source + 0x54);
        frame.rotation = *(V3 *)(source + 0x84);
        frame.model[0] = get_model(0x13, *(s32 *)(source + 0x34));
        frame.model[2] = 0;
        frame.model[1] = 0;
        frame.alpha = 0xFF;
        frame.scale = *(f32 *)0x2164DC;
        draw_object(frame.pad00, 0, 6, -1);
    }
}
