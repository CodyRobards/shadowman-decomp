typedef struct { char pad[0x24]; f32 a; f32 b; s32 c; } A;
typedef struct { char pad[0x24]; s32 a; f32 b; f32 c; } B;
f32 distance_within_radius(f32, f32, s32, s32, f32, f32, f32);
s32 play_actor_anim(s32, s32);
void set_actor_state(u8);
extern A gCamera;
extern B *gBody;
extern char *gActor;

void update_actor_proximity_reaction(void) {
    A *p = &gCamera;
    B *q = gBody;
    if (distance_within_radius(p->a, p->b, p->c, q->a, q->b, q->c, *(f32*)0x2148D4) != *(f32*)0x2148D8) {
        play_actor_anim(1, 0xDC);
        *(s16*)(gActor + 0x92) = 2;
        set_actor_state(3);
    }
}

