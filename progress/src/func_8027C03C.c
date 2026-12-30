typedef struct { u8 pad0[0x24]; f32 x, y, z; } A;
typedef struct { u8 pad0[0x44]; s32 flags; u8 pad1[0x98-0x48]; s16 s98; s16 sx; s16 s9c; u8 pad2[0x12]; f32 b0, b4, b8; } B;
extern A *gBody;
extern B *gActor;
u32 randomNext(void);
void set_current_actor(char *);
void restore_current_actor(void);
s32 play_actor_anim(s32, s32);

void func_8027C03C(char *arg0) {
    B *p;
    s32 r;
    set_current_actor(arg0);
    p = gActor;
    p->b0 = gBody->x;
    p->b4 = gBody->y;
    p->b8 = gBody->z;
    p->s9c = 2;
    p->flags |= 0x20004;
    r = (s32)randomNext();
    gActor->s98 = r % 127;
    { s32 a = 0x11; s32 b = 0xA; play_actor_anim(a, b); }
    restore_current_actor();
}

