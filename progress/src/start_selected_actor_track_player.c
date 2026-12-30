typedef struct { s32 a; s32 b; s32 c; s32 d; s32 e; } G;
typedef struct { char pad[0x6C]; s32 *p; } O;
extern G *gActorPairStatePtr;
extern s32 flag_is_set(s32);
extern void queue_random_sound(void);
extern void playSound(s32, void *, s32);

void start_selected_actor_track_player(s32 *arg0) {
    G *g;
    O *o;
    s32 *q;
    if (flag_is_set(0xA7) == 0) {
        queue_random_sound();
        return;
    }
    g = gActorPairStatePtr;
    o = (O *)arg0[2];
    q = o->p;
    if ((s32)o == g->d) {
        if (g->a == 1 && g->b == 0 && *q == 0) {
            *q = g->a;
            playSound(0x15E, (char *)o + 0x24, 0);
        }
    } else if ((s32)o == g->e) {
        if (g->a == 1 && g->b == g->a && *q == 0) {
            *q = g->b;
            playSound(0x15E, (char *)o + 0x24, 0);
        }
    }
}

