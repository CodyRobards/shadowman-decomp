typedef struct { f32 x, y, z; } VecS;
typedef struct { u8 pad00[0x1C]; void *sound; u8 pad20[0x18]; f32 speed; u8 pad3C[0xC]; u8 r, g, b, a; u8 pad4C[4]; u8 flags; u8 pad51[3]; VecS pos; } ObjS;
extern const s16 D_216C2C;
void init_effect_lifetime(void *);
void *play_sound_at(VecS *, s32, s16);
/**
 * Effect start callback (dispatched through the effect class table, like init_cyan_tinted_effect):
 * initialises the effect's lifetime, sets flags bit 0, speed 400.0f and an orange tint (red 0xFF,
 * green 0xC8, blue 0), then plays the sound whose id is the constant at ROM 0x216C2C at the effect
 * position (arg 0x7F) and stores the returned sound handle in the effect's sound field.
 */
void init_orange_tinted_effect(ObjS *obj) {
    init_effect_lifetime(obj);
    obj->flags |= 1;
    obj->speed = 400.0f;
    obj->r = 0xFF;
    obj->g = 0xC8;
    obj->b = 0;
    obj->sound = play_sound_at(&obj->pos, 0x7F, D_216C2C);
}
