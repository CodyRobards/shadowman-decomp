typedef struct { f32 x, y, z; } D8FC_Vec3;

typedef struct {
    s32 state;
    D8FC_Vec3 velocity;
    D8FC_Vec3 direction;
    s32 timer;
} D8FC_State;

typedef struct {
    char pad0[0x18];
    D8FC_Vec3 pos;
    char soundAnchor[0x48];
    D8FC_State *st;
    char pad70[0xA];
    s16 pendingLaunch;
    s16 invertDir;
} D8FC_Obj;

typedef struct {
    char pad0[0xC];
    D8FC_Vec3 vec;
} D8FC_Src;

typedef struct {
    char pad0[0x8];
    D8FC_Obj *obj;
    D8FC_Src *src;
    char pad10[0x4];
    s16 groupId;
} D8FC_Arg;

s32 play_sound(s32, void *, s32);
s32 play_sound_at(void *, s32, s32);
s32 set_flag(s32);
s32 flag_is_set(s32);
extern s32 gSwayClock;
extern s32 gFrameCounters[];
extern f32 gFrameDelta;

/*
 * Movement state machine for one object (with its state block at obj->st).
 * State 0 aims direction along src->vec (negated when invertDir is set)
 * and either parks in state 1 until pendingLaunch is set, or, if flag
 * 0x8F is already set, launches straight to state 3. Launching (state 1
 * with pendingLaunch, or the state-0 shortcut via the sound: label) sets
 * flag 0x8F and plays the launch sounds when groupId is 0x168. State 2
 * accelerates velocity = direction * timer * const over this frame's
 * tick substeps until the timer caps out, then state 3 drifts by
 * gFrameDelta * velocity. Finally each position axis is wrapped into
 * [0, limit] using the per-axis limits at 0x20303C/40/44.
 */
void update_object_movement(D8FC_Arg *arg0) {
    D8FC_Obj *obj = arg0->obj;
    D8FC_Src *src = arg0->src;
    D8FC_State *st = obj->st;
    f32 negDirScale;
    f32 posDirScale;
    f32 timerScale;
    f32 wrapX;
    f32 wrapY;
    f32 wrapZ;
    f32 speedFactor;
    f32 coord;
    s32 i;
    s32 subSteps;

    switch (st->state) {
    case 0:
        if (obj->invertDir != 0) {
            negDirScale = *(f32 *)0x203030;
            st->direction.x = -src->vec.x * negDirScale;
            st->direction.y = -src->vec.y * negDirScale;
            st->direction.z = -src->vec.z * negDirScale;
        } else {
            st->direction.x = src->vec.x * *(f32 *)0x203034;
            st->direction.y = src->vec.y * *(f32 *)0x203034;
            st->direction.z = src->vec.z * *(f32 *)0x203034;
        }
        if (flag_is_set(0x8F) == 0) {
            st->state = 1;
            obj->pendingLaunch = 0;
            break;
        }
        st->state = 3;
        st->velocity = st->direction;
        goto sound;
    case 1:
        if (obj->pendingLaunch == 1) {
            st->state = 2;
            st->timer = 0;
            obj->pendingLaunch = 0;
            set_flag(0x8F);
        sound:
            if (arg0->groupId == 0x168) {
                if (gSwayClock >= 0x1F) {
                    play_sound(0x1CB, &obj->soundAnchor, 0);
                }
                play_sound_at(&obj->soundAnchor, 0x7F, 0x1CA);
                play_sound_at(&obj->soundAnchor, 0x7F, -1);
            }
        }
        break;
    case 2:
        subSteps = gFrameCounters[1];
        i = 0;
        if (subSteps > 0) {
            s32 bound;
            s32 nextState = 3;
            timerScale = *(f32 *)0x203038;
            bound = subSteps;
            do {
                if (st->timer < 0x12C) {
                    st->timer++;
                } else {
                    st->state = nextState;
                }
                speedFactor = st->timer * timerScale;
                st->velocity.x = st->direction.x * speedFactor;
                st->velocity.y = st->direction.y * speedFactor;
                st->velocity.z = st->direction.z * speedFactor;
                obj->pos.x += st->velocity.x;
                obj->pos.y += st->velocity.y;
                obj->pos.z += st->velocity.z;
            } while (++i < bound);
        }
        break;
    case 3:
        obj->pos.x += gFrameDelta * st->velocity.x;
        obj->pos.y += gFrameDelta * st->velocity.y;
        obj->pos.z += gFrameDelta * st->velocity.z;
        break;
    }
    coord = obj->pos.x;
    wrapX = *(f32 *)0x20303C;
    if (coord > wrapX) {
        obj->pos.x = coord - wrapX;
    } else if (coord < 0.0f) {
        obj->pos.x = coord + wrapX;
    }
    coord = obj->pos.y;
    wrapY = *(f32 *)0x203040;
    if (coord > wrapY) {
        obj->pos.y = coord - wrapY;
    } else if (coord < 0.0f) {
        obj->pos.y = coord + wrapY;
    }
    coord = obj->pos.z;
    wrapZ = *(f32 *)0x203044;
    if (coord > wrapZ) {
        obj->pos.z = coord - wrapZ;
    } else if (coord < 0.0f) {
        obj->pos.z = coord + wrapZ;
    }
}
