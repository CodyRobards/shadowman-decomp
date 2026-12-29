typedef struct { u8 pad0[4]; s16 id; u8 pad6[0x16]; u16 flags; } Inner;
typedef struct { u8 pad[0x10C]; Inner *inner; } Outer;
extern Outer *gActor;
extern u8 play_actor_anim(s32, s32);

u8 func_80271F04(s32 a, s32 b, s32 c) {
    Inner *p;
    if (gActor->inner->id != a && gActor->inner->id != b) {
        return play_actor_anim(a, c);
    }
    p = gActor->inner;
    p->flags &= 2;
    if (p->flags == 0) return 0;
    if (gActor->inner->id == b) return 0;
    return play_actor_anim(b, c);
}

