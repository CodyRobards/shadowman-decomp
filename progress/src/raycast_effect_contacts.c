typedef struct { f32 x, y, z; } V73;
typedef struct { u8 pad0[0x44]; s32 id; u8 pad48[0xC]; V73 pos; u8 pad60[0xC]; V73 vel; } A73;
typedef struct { u8 pad0[8]; s32 unk8; u8 padC[0x24]; u8 flags; u8 pad31[0x1F]; } I73;
typedef struct { u8 pad0[8]; I73 *items; } L73;
typedef struct { u8 pad0[0x18]; s32 kind; } T73;
typedef struct { u8 pad0[0x78]; s32 type; u8 pad7C[4]; f32 a, b, c; s32 d, e; u8 pad94[4]; T73 *obj; f32 f; } H73;
typedef struct { u8 type; s32 d; s32 e; f32 a, b, c; T73 *obj; s32 pad1C; f32 f; } E73;
extern L73 *gCurEffectClass;
extern f32 gEffectFrameTimes[];
extern s32 gObjectList;
extern s32 gActiveModelId;
extern s32 gTraceMode;
extern H73 gSweepState;
extern u32 gEffectContactCount;
extern E73 gEffectContacts[];
s32 set_active_model();
void trace_sweep();

static inline s32 nz73(s32 v) { return v != 0; }

/**
 * Raycasts the level from an effect owner's position along its velocity for this frame (gTraceMode
 * bits from the owner's state flags: bit 8 -> 1, bit 4 -> 2), nudging a stationary end point down so
 * the trace is not degenerate. A type-1 sweep hit (up to 10 recorded) becomes a kind-0 contact entry,
 * upgraded to kind 1 with the hit object when the object is a kind-2 actor.
 */
void raycast_effect_contacts(A73 *arg0) {
    s32 flags;
    u8 f;
    V73 start;
    V73 end;

    f = gCurEffectClass->items[arg0->id].flags;
    flags = nz73(f & 8);
    if (f & 4) {
        flags |= 2;
    }
    if (flags != 0) {
        end = arg0->pos;
        start = end;
        end.x += arg0->vel.x * gEffectFrameTimes[1];
        end.y += arg0->vel.y * gEffectFrameTimes[1];
        end.z += arg0->vel.z * gEffectFrameTimes[1];
        if (start.x == end.x && start.y == end.y && start.z == end.z) {
            end.y += *(f32 *)0x216304;
        }
        if (set_active_model(gObjectList, gActiveModelId, 0)) {
            gTraceMode = flags;
            trace_sweep(&start, &end, gCurEffectClass->items[arg0->id].unk8);
            {
                H73 *h = &gSweepState;
                s32 type = h->type;
                if (type == 1 && gEffectContactCount < 10) {
                    E73 *e;
                    T73 *o;
                    gEffectContacts[gEffectContactCount].type = 0;
                    e = &gEffectContacts[gEffectContactCount];
                    e->d = h->d;
                    e->e = h->e;
                    e->a = h->a;
                    e->b = h->b;
                    e->c = h->c;
                    e->f = h->f;
                    o = h->obj;
                    if (o != NULL && o->kind == 2) {
                        e->type = type;
                        gEffectContacts[gEffectContactCount].obj = o;
                    }
                    gEffectContactCount++;
                }
            }
        }
    }
}

