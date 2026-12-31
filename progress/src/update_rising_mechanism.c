typedef struct { f32 x, y, z; } Vec;
/* spawn/info record read through obj->info: x,y,z placement and h = height */
typedef struct { u8 p0[0xC]; s16 x, y, z; u16 h; } Info;
typedef struct { u8 p0[8]; s32 count; } Anim;
/* child animation: frame counter, playback mode, anim table */
typedef struct { s32 frame; u8 p4[8]; s32 mode; Anim *anim; } Child;
/*
 * Per-object machine state: pos = fixed world position (spawn point transformed
 * through obj->unk34 plus vel), a = top anchor (home.y + h/2 * RO), b = rest
 * anchor (home.y), down/up = travel factors applied to home.y each frame.
 */
typedef struct { s32 state; Vec pos; Vec a; Vec b; s32 down; s32 up; } State;
typedef struct {
    u8 p0[0x24];
    Vec home;
    u8 p30[4];
    u8 unk34[0x24];
    Vec vel;
    Info *info;
    Child *child;
    State *state;
    u8 p70[0xA];
    s16 unk7A;
} Obj;
/* per-update argument: obj at +8, type id at +0x14 (0xF1 gets sounds/wider alert) */
typedef struct { u8 p0[8]; Obj *obj; u8 pC[8]; s16 unk14; } Arg;

void transform_vector(f32, f32, f32, Vec *, void *);
f32 distance_between_points(void *, Vec *);
void send_nearby_actors_to_node(Obj *, f32);
u8 flagged_actor_within_dist(Obj *, f32);
void seek_rising_mechanism_child_to_last_frame(Arg *);
void register_actor_spawn(Obj *, s32);
void play_sound(s32, Vec *, s32);
extern char gCameraPos[];
extern f32 gFrameDelta;

/* f32 constant stored in ROM (travel rates and camera range thresholds) */
#define RO(addr) (*(f32 *)(addr))

/*
 * Raise/lower mechanism driven by camera proximity. State 0 seeds pos and the
 * anchor pair from the spawn info and velocity; 1-2 run the intro animation
 * (unk7A == 1 fires register_actor_spawn, frame 0 sets mode 2); 3 waits until the
 * camera is within RO(0x203210) of pos and plays sound 0x180 (type 0xF1 only);
 * 4 raises home.y to a.y; 5 waits for the camera to back off past RO(0x203214);
 * 6 lowers home.y to b.y, playing sound 0x17F on touchdown and returning to 3,
 * but resuming the rise if the camera or a flagged teammate comes close.
 * While moving (states 4-6) and in any state outside 1-3, teammates within
 * 40000 (90000 for type 0xF1 while moving) are sent to the object's node.
 */
void update_rising_mechanism(Arg *arg0)
{
    Obj *obj = arg0->obj;
    State *s = obj->state;
    Child *c = obj->child;
    Anim *anim = c->anim;

    if (s->state >= 4 && s->state <= 6) {
        if (arg0->unk14 == 0xF1) {
            send_nearby_actors_to_node(obj, 90000.0f);
        } else {
            send_nearby_actors_to_node(obj, 40000.0f);
        }
    }
    switch (s->state) {
    case 0:
        seek_rising_mechanism_child_to_last_frame(arg0);
        transform_vector(obj->info->x, obj->info->y - obj->info->h, obj->info->z, &s->pos, obj->unk34);
        s->pos.x += obj->vel.x;
        s->pos.y += obj->vel.y;
        s->pos.z += obj->vel.z;
        s->a = obj->home;
        s->b = obj->home;
        s->a.y += (obj->info->h / 2) * RO(0x203204);
        s->down = (s->a.y - s->b.y) * RO(0x203208);
        s->up = (s->a.y - s->b.y) * RO(0x20320C);
        s->state = 1;
        if (c->frame == anim->count - 1) {
            s->state = 3;
        }
        break;
    case 1:
        if (obj->unk7A == 1) {
            register_actor_spawn(obj, 0x7F);
            s->state = 2;
        }
        break;
    case 2:
        if (c == NULL) {
            s->state = 3;
        } else if (c->frame == 0) {
            c->mode = 2;
        } else if (c->frame >= anim->count - 1) {
            s->state = 3;
        }
        break;
    case 3:
        if (distance_between_points(gCameraPos, &s->pos) < RO(0x203210)) {
            if (arg0->unk14 == 0xF1) {
                play_sound(0x180, &obj->home, 0);
            }
            s->state = 4;
        }
        break;
    case 4:
        obj->home.y += s->down * gFrameDelta;
        if (s->a.y <= obj->home.y) {
            obj->home.y = s->a.y;
            s->state = 5;
        }
        break;
    case 5:
        if (RO(0x203214) < distance_between_points(gCameraPos, &s->pos)) {
            s->state = 6;
        }
        break;
    case 6:
        if (RO(0x203218) < distance_between_points(gCameraPos, &s->pos) && !flagged_actor_within_dist(obj, 90000.0f)) {
            obj->home.y -= s->up * gFrameDelta;
            if (obj->home.y <= s->b.y) {
                if (arg0->unk14 == 0xF1) {
                    play_sound(0x17F, &obj->home, 0);
                }
                obj->home.y = s->b.y;
                s->state = 3;
            }
        } else {
            s->state = 4;
        }
        break;
    }
    if (s->state < 1 || s->state > 3) {
        send_nearby_actors_to_node(obj, 40000.0f);
    }
}
