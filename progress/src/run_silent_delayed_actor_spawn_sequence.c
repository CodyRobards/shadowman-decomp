typedef struct Q { char pad[0x1C]; f32 f1C; } Q;
typedef struct P { char pad[0x10]; Q *q; } P;
typedef struct O2 { char pad[0x20]; f32 f20; char pad2[0x44]; P *p; s32 *r; char pad3[0xA]; s16 st; } O2;
typedef struct A { char pad[8]; O2 *o; } A;
extern s32 gPrevOverlayEffectAngle2;
extern s32 gOverlayEffectAngle;
extern s32 gFrameTicks;
void register_actor_spawn(O2 *, s32);
void run_silent_delayed_actor_spawn_sequence(A *arg0) {
    O2 *o;
    Q *q;
    s32 *r;
    u32 t;
    if (gPrevOverlayEffectAngle2 == gOverlayEffectAngle) return;
    o = arg0->o;
    gPrevOverlayEffectAngle2 = gOverlayEffectAngle;
    if (o->st == 0x7F) {
        q = o->p->q;
        q->f1C = 0;
    } else if (o->st == 0) {
        o->f20 = *(f32 *)0x2030C0;
    } else if (o->st == 1) {
        r = o->r;
        q = o->p->q;
        t = r[0];
        switch (t) {
        case 0:
            {f32 f = *(f32 *)0x2030C4;
            r[0] = 1;
            r[1] = 0x168;
            q->f1C = f;}
            break;
        case 1:
            r[1] -= gFrameTicks;
            if (r[1] < 0) {
                q->f1C = 0;
                r[0] = 2;
            }
            break;
        case 2:
            register_actor_spawn(o, 0x7F);
            o->st = t;
            break;
        default:
            break;
        }
    }
}

