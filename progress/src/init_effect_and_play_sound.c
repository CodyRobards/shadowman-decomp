typedef struct { f32 x, y, z; } Vec9130;
typedef struct {
    u8 pad00[0x1C];
    void *sound;
    u8 pad20[0x34];
    Vec9130 pos;
    Vec9130 vel;
} Obj9130;
extern s16 D_216C26;
void init_effect_lifetime(void *);
void *play_sound_at(Vec9130 *, s32, s16);

void init_effect_and_play_sound(Obj9130 *obj) {
    init_effect_lifetime(obj);
    obj->vel.x = 0.0f;
    obj->sound = play_sound_at(&obj->pos, 0x7F, D_216C26);
}
