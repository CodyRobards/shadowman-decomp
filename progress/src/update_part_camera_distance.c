typedef struct { f32 x, y, z; } V3;
typedef struct { u8 pad[0xC]; s16 x; s16 y; s16 z; u16 range; } PartDef;
typedef struct { s32 frame; s32 delay; s32 count; } PartAnimDef;
typedef struct { s32 frame; u8 pad[0xC]; PartAnimDef *anim; } EffectPart;
typedef struct { u32 state; s32 timer; } PartState;
typedef struct { u8 pad0[0x24]; V3 pos; u8 pad30[4]; f32 mtx[9]; V3 origin; PartDef *def; EffectPart *part; PartState *state; } PartObj;
typedef struct { u8 pad[8]; PartObj *obj; } PartUpdateArg;
extern s32 gFrameTicks;
extern V3 gCameraPos;
void play_sound(s16, void *, s32);
f32 distance_between_points(V3 *, V3 *);
void transform_vector(f32, f32, f32, void *, void *);

/* Part states: 0 idle, 1 playing forward, 2 held at the last frame, 3 rewinding. */

/**
 * Ticks one effect part (called through a pointer table, so it has no direct
 * callers): transforms the part definition's offset by the object's matrix
 * and measures its distance from the camera. Near the camera it plays the
 * part's animation forward (state 1, sound 0x136 on entry) and holds the last
 * frame (state 2); far away it rewinds to frame 0 (state 3, sound 0x137 on
 * leaving state 2). Each state gates on range times a different constant.
 */
void update_part_camera_distance(PartUpdateArg *arg) {
    PartObj *obj = arg->obj;
    PartState *st = obj->state;
    EffectPart *part = obj->part;
    PartDef *def = obj->def;
    PartAnimDef *anim = part->anim;
    V3 worldPos;
    f32 dist;

    transform_vector(def->x, def->y, def->z, &worldPos, obj->mtx);
    worldPos.x += obj->origin.x;
    worldPos.y += obj->origin.y;
    worldPos.z += obj->origin.z;
    dist = distance_between_points(&gCameraPos, &worldPos);
    switch (st->state) {
    case 0:
        if (dist < obj->def->range * *(f32 *)0x202E60) {
            st->state = 1;
            st->timer = 0;
            play_sound(0x136, &obj->pos, 0);
        }
        break;
    case 1:
        if (dist < obj->def->range * *(f32 *)0x202E64) {
            st->timer -= gFrameTicks;
            if (st->timer <= 0) {
                part->frame += gFrameTicks;
                st->timer = anim->delay;
            }
            if (part->frame >= anim->count - 1) {
                part->frame = anim->count - 1;
                st->state = 2;
            }
        } else {
            st->state = 3;
            st->timer = 0;
        }
        break;
    case 2:
        if (obj->def->range * *(f32 *)0x202E68 < dist) {
            st->state = 3;
            st->timer = 0;
            play_sound(0x137, &obj->pos, 0);
        }
        break;
    case 3:
        if (obj->def->range * *(f32 *)0x202E6C < dist) {
            st->timer -= gFrameTicks;
            if (st->timer <= 0) {
                part->frame -= gFrameTicks;
                st->timer = anim->delay;
            }
            if (part->frame <= 0) {
                part->frame = 0;
                st->state = 0;
            }
        } else {
            st->state = 1;
            st->timer = 0;
        }
        break;
    }
}
