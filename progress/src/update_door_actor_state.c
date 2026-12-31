typedef struct { f32 x, y, z; } Vec3f;
typedef struct { s32 id; s32 m4; s32 m8; s32 mC; s16 m10; s16 m12; s16 m14; s16 m16; s16 m18; s16 m1A; } AnimDef;
typedef struct { s32 id; s16 m4; s16 m6; s16 m8; s16 mA; } SlideDef;
typedef struct { s32 m0; s32 period; } AnimHdr;
typedef struct { s32 frame; s32 tick; s32 m8; s32 mC; AnimHdr *hdr; } Anim;
typedef struct { u32 state; Vec3f pos; f32 t; u8 open; s32 flags; void *def; } Door;
typedef struct { u8 pad0[0x24]; Vec3f pos; u8 pad30[4]; f32 mtx[9]; u8 pad58[0x10]; Anim *anim; Door *door; u8 pad70[0xA]; s16 m7A; } Obj;
typedef struct { u8 pad0[0xC]; Vec3f move; } Kind;
typedef struct { u8 pad0[8]; Obj *obj; Kind *kind; s32 m10; s16 id; } Actor;
typedef struct { s32 m0; s32 ticks; } Clock;
s32 play_sound(s32, Vec3f *, s32);
f32 distance_between_points(void *, void *);
f32 distance_sq_between_points(void *, void *);
s32 flagged_actor_within_dist(Obj *, f32);
s32 send_flagged_nearby_actors_to_node(Obj *, f32);
s32 get_level_flag_id(s32);
void retire_actor(Actor *);
s32 flag_is_set(s32);
s32 find_level_spawn_arg(Vec3f *);
void set_flag(s32);
void set_level_spawn_arg_at(Vec3f *, s32);
void set_object_spawn_arg(Obj *, s32);
extern u32 D_8002D4B4;
extern s32 D_8002DC40;
extern AnimDef D_8002DDAC[];
extern SlideDef D_8002DF18[];
extern Clock gFrameCounters;
extern s32 gSoundGroupIndex;
extern s32 gLevelId;
extern f32 gFrameDelta;
extern Vec3f gCameraPos;

static inline void xform(Vec3f *in, Vec3f *out, f32 *m) {
    f32 x = in->x;
    f32 y = in->y;
    f32 z = in->z;
    out->x = x * m[0] + y * m[1] + z * m[2];
    out->y = x * m[3] + y * m[4] + z * m[5];
    out->z = x * m[6] + y * m[7] + z * m[8];
}
#define ADEF ((AnimDef *) door->def)
#define SDEF ((SlideDef *) door->def)
#define SOUND(s) play_sound(s, &obj->pos, 0)
#define FORWARD() { anim->tick += gFrameCounters.ticks; if (hdr->period < anim->tick) { anim->tick -= hdr->period; anim->frame++; } }
#define BACK() { anim->tick += gFrameCounters.ticks; if (hdr->period < anim->tick) { anim->tick -= hdr->period; anim->frame--; } }
#define MOVE() { \
    in.x = door->t * kind->move.x; in.y = door->t * kind->move.y; in.z = door->t * kind->move.z; \
    xform(&in, &out, obj->mtx); \
    obj->pos.x = door->pos.x + out.x; obj->pos.y = door->pos.y + out.y; obj->pos.z = door->pos.z + out.z; }

/**
 * Door actor state machine: for animated doors it steps animation frames and plays sounds by state,
 * and for sliding doors it interpolates the door position, both reacting to spawn-arg commands,
 * proximity triggers and level flags to open, close or retire the door.
 */
void update_door_actor_state(Actor *actor) {
    Vec3f in, out;
    Obj *obj = actor->obj;
    Kind *kind = actor->kind;
    Door *door = obj->door;
    Anim *anim = obj->anim;
    AnimHdr *hdr;
    s32 near;
    s32 t;
    s32 i;
    SlideDef *d;

    if (distance_sq_between_points(&gCameraPos, obj) < 40000.0f && door->open == 0 && door->state != 1) {
        D_8002DC40 = 1;
    }
    if (actor->id == 0x12A && door->state == 3) {
        retire_actor(actor);
        return;
    }
    near = 0;
    if (door->open == 0 && (door->flags & 8)) {
        if (door->state == 1 || door->state == 3 || door->state == 4) {
            if (door->flags & 0x10) {
                if (door->state == 1) {
                    flagged_actor_within_dist(obj, 40000.0f);
                    near = 0;
                } else {
                    send_flagged_nearby_actors_to_node(obj, 40000.0f);
                    near = 0;
                }
            } else {
                near = flagged_actor_within_dist(obj, 40000.0f);
            }
        }
    }
    if (anim != NULL) {
        hdr = anim->hdr;
        if (door->def == NULL && door->state != 0) {
            return;
        }
        switch (door->state) {
        case 0:
            if (actor->id == 0x31) {
                if (flag_is_set(get_level_flag_id(gLevelId)) != 0) {
                    obj->m7A |= 2;
                }
            } else {
                t = find_level_spawn_arg(&obj->pos);
                if (t >= 0) {
                    obj->m7A = (obj->m7A & 0xFFFC) | t;
                }
            }
            door->open = obj->m7A & 1;
            door->flags = obj->m7A;
            door->flags ^= 0xC;
            for (i = 0; D_8002DDAC[i].id >= 0; i++) {
                if (D_8002DDAC[i].id == actor->id) {
                    door->def = &D_8002DDAC[i];
                }
            }
            if (door->def == NULL) {
                return;
            }
if (obj->m7A & 2) { door->state = 3; anim->frame = ADEF->mC; anim->tick = 0; } else { door->state = 1; {AnimDef *def = ADEF; anim->frame = *(door->open ? &def->m4 : &def->m8); anim->tick = 0;} }
            break;
        case 1:
            if (obj->m7A == 3) {
                if (door->open) {
                    switch (D_8002D4B4) {
                    case 1:
                    case 7:
                        SOUND(ADEF->m1A);
                        door->open = 0;
                        door->state = 5;
                        set_object_spawn_arg(obj, 0);
                        break;
                    case 4:
                    case 8:
                        SOUND(ADEF->m16);
                        SOUND(ADEF->m1A);
                        door->open = 0;
                        door->state = 7;
                        set_object_spawn_arg(obj, 2);
                        break;
                    }
                } else {
                    switch (D_8002D4B4) {
                    case 2:
                    case 3:
                    case 7:
                        SOUND(ADEF->m1A);
                        door->open = 1;
                        door->state = 6;
                        set_object_spawn_arg(obj, 1);
                        break;
                    case 5:
                    case 8:
                        SOUND(actor->id != 0x31 ? ADEF->m16 : ADEF->m1A);
                        door->state = 2;
                        set_object_spawn_arg(obj, 2);
                        break;
                    case 9:
                        if (gLevelId == 8 && gSoundGroupIndex == 0) {
                            if (flag_is_set(0xA1) != 0) {
                                break;
                            }
                            set_flag(0xA1);
                        }
                        SOUND(ADEF->m16);
                        door->state = 10;
                        break;
                    case 4:
                    case 6:
                        break;
                    }
                }
                obj->m7A = 0;
            } else if ((near & 0xFF) && !(door->flags & 0x10)) {
                SOUND(ADEF->m16);
                door->state = 2;
                set_object_spawn_arg(obj, 2);
            }
            break;
        case 13:
            SOUND(ADEF->m16);
            door->state = 2;
            break;
        case 6:
            if (ADEF->m4 < anim->frame) {
                BACK();
            } else {
                door->state = 1;
                anim->tick = 0;
            }
            break;
        case 5:
            if (anim->frame < ADEF->m8) {
                FORWARD();
            } else {
                door->state = 1;
                anim->tick = 0;
            }
            break;
        case 7:
            if (anim->frame < ADEF->mC) {
                FORWARD();
            } else {
                door->state = 3;
                anim->tick = 0;
            }
            break;
        case 10:
            if (anim->frame < ADEF->mC) {
                FORWARD();
            } else {
                door->state = 11;
                door->t = 90.0f;
                anim->tick = 0;
            }
            break;
        case 11:
            door->t -= 1.0f;
            if (door->t <= 0.0f) {
                door->t = 1.0f;
                door->state = 12;
            }
            break;
        case 12:
            if (ADEF->m8 < anim->frame) {
                BACK();
            } else {
                door->state = 1;
                SOUND(ADEF->m12);
                anim->tick = 0;
            }
            break;
        case 2:
            if (anim->frame < ADEF->mC) {
                FORWARD();
            } else {
                if (actor->id == 0x31) {
                    SOUND(ADEF->m16);
                }
                door->state = 3;
                anim->tick = 0;
                break;
            }
            if (obj->m7A == 3) {
                if (door->open) {
                    switch (D_8002D4B4) {
                    case 1:
                        SOUND(ADEF->m1A);
                        door->open = 0;
                        set_object_spawn_arg(obj, 2);
                        break;
                    }
                } else {
                    switch (D_8002D4B4) {
                    case 2:
                    case 7:
                        SOUND(ADEF->m1A);
                        door->open = 1;
                        set_object_spawn_arg(obj, 3);
                        break;
                    case 6:
                        door->state = 4;
                        set_object_spawn_arg(obj, 0);
                        break;
                    case 3:
                    case 8:
                        SOUND(ADEF->m1A);
                        door->state = 8;
                        door->open = 1;
                        set_object_spawn_arg(obj, 1);
                        break;
                    case 4:
                    case 5:
                        break;
                    }
                }
                obj->m7A = 0;
            }
            break;
        case 3:
            if (obj->m7A == 3) {
                if (door->open) {
                    if (D_8002D4B4 == 1 || D_8002D4B4 == 7 || D_8002D4B4 == 4) {
                        SOUND(ADEF->m1A);
                        door->open = 0;
                        set_object_spawn_arg(obj, 2);
                    }
                } else {
                    switch (D_8002D4B4) {
                    case 2:
                    case 7:
                        SOUND(ADEF->m1A);
                        door->open = 1;
                        set_object_spawn_arg(obj, 3);
                        break;
                    case 3:
                    case 8:
                        door->open = 1;
                        door->state = 8;
                        set_object_spawn_arg(obj, 1);
                        break;
                    case 6:
                        door->state = 4;
                        set_object_spawn_arg(obj, 0);
                        break;
                    }
                }
                obj->m7A = 0;
            }
            if (door->state == 3 && (door->flags & 4) && door->open == 0 &&
                distance_between_points(&gCameraPos, obj) > 200.0f && !(near & 0xFF)) {
                door->state = 4;
                set_object_spawn_arg(obj, 0);
            }
            break;
        case 8:
            if (ADEF->m4 < anim->frame) {
                BACK();
            } else {
                SOUND(ADEF->m12);
                door->state = 1;
                anim->tick = 0;
            }
            break;
        case 4:
            if (ADEF->m8 < anim->frame) {
                BACK();
                if (obj->m7A == 3) {
                    if (door->open) {
                        switch (D_8002D4B4) {
                        case 1:
                        case 7:
                            SOUND(ADEF->m1A);
                            door->open = 0;
                            set_object_spawn_arg(obj, 0);
                            break;
                        case 4:
                            SOUND(ADEF->m16);
                            door->open = 0;
                            door->state = 2;
                            set_object_spawn_arg(obj, 2);
                            break;
                        }
                    } else {
                        switch (D_8002D4B4) {
                        case 2:
                        case 3:
                        case 7:
                            SOUND(ADEF->m1A);
                            door->open = 1;
                            door->state = 8;
                            set_object_spawn_arg(obj, 1);
                            break;
                        case 1:
                        case 4:
                        case 8:
                            SOUND(ADEF->m16);
                            door->open = 0;
                            door->state = 2;
                            set_object_spawn_arg(obj, 2);
                            break;
                        }
                    }
                    obj->m7A = 0;
                } else if (near & 0xFF) {
                    SOUND(ADEF->m16);
                    door->open = 0;
                    door->state = 2;
                    set_object_spawn_arg(obj, 2);
                }
            } else {
                door->state = 1;
                SOUND(ADEF->m12);
                anim->tick = 0;
            }
            break;
        case 14:
            door->state = 1;
            door->open = 0;
            anim->tick = 0;
            anim->frame = ADEF->m8;
            break;
        case 15:
            door->state = 1;
            door->open = 1;
            anim->tick = 0;
            anim->frame = ADEF->m4;
            break;
        }
    } else {
        switch (door->state) {
        case 0:
            door->pos = obj->pos;
            t = find_level_spawn_arg(&obj->pos);
            if (t >= 0) {
                obj->m7A = (obj->m7A & 0xFFFC) | t;
            }
            door->open = obj->m7A & 1;
            door->flags = obj->m7A;
            door->flags ^= 0xC;
            if (obj->m7A & 2) {
                door->state = 9;
            } else {
                door->state = 1;
            }
            door->def = D_8002DF18;
            for (d = D_8002DF18; d->id >= 0; d++) {
                if (d->id == actor->id) {
                    door->def = d;
                }
            }
            obj->m7A = 0;
            break;
        case 9:
            xform(&kind->move, &out, obj->mtx);
            obj->pos.x += out.x;
            obj->pos.y += out.y;
            obj->pos.z += out.z;
            door->t = 1.0f;
            door->state = 3;
            break;
        case 1:
            if (obj->m7A == 3) {
                if (door->open) {
                    switch (D_8002D4B4) {
                    case 1:
                    case 7:
                        door->open = 0;
                        set_level_spawn_arg_at(&door->pos, 0);
                        break;
                    case 4:
                        door->open = 0;
                        door->t = 0.0f;
                        door->state = 2;
                        SOUND(SDEF->m6);
                        set_level_spawn_arg_at(&door->pos, 2);
                        break;
                    }
                } else {
                    switch (D_8002D4B4) {
                    case 2:
                    case 7:
                        door->open = 1;
                        set_level_spawn_arg_at(&door->pos, 1);
                        break;
                    case 5:
                    case 8:
                        door->open = 0;
                        door->t = 0.0f;
                        door->state = 2;
                        SOUND(SDEF->m6);
                        set_level_spawn_arg_at(&door->pos, 2);
                        break;
                    case 9:
                        door->t = 0.0f;
                        door->state = 10;
                        break;
                    }
                }
                obj->m7A = 0;
            } else if ((near & 0xFF) && !(door->flags & 0x10)) {
                door->open = 0;
                door->t = 0.0f;
                door->state = 2;
                set_level_spawn_arg_at(&door->pos, 2);
            }
            break;
        case 13:
            door->state = 2;
            SOUND(SDEF->m6);
            break;
        case 2:
            door->t += gFrameDelta * 0.01f;
            if (door->t >= 1.0f) {
                door->t = 1.0f;
                door->state = 3;
                if (actor->id == 0x128) {
                    SOUND(SDEF->mA);
                }
            }
            MOVE();
            if (obj->m7A == 3) {
                if (door->open) {
                    switch (D_8002D4B4) {
                    case 1:
                        door->open = 0;
                        set_level_spawn_arg_at(&door->pos, 2);
                        break;
                    }
                } else {
                    switch (D_8002D4B4) {
                    case 2:
                    case 7:
                        door->open = 1;
                        set_level_spawn_arg_at(&door->pos, 3);
                        break;
                    case 6:
                    case 8:
                        door->state = 4;
                        set_level_spawn_arg_at(&door->pos, 0);
                        break;
                    case 3:
                        door->state = 4;
                        door->open = 1;
                        set_level_spawn_arg_at(&door->pos, 1);
                        break;
                    }
                }
                obj->m7A = 0;
            }
            break;
        case 10:
            door->t += gFrameDelta * 0.01f;
            MOVE();
            if (door->t >= 1.0f) {
                door->state = 11;
                door->t = 90.0f;
            }
            break;
        case 11:
            door->t -= 1.0f;
            if (door->t <= 0.0f) {
                door->t = 1.0f;
                door->state = 12;
            }
            break;
        case 12:
            door->t -= gFrameDelta * 0.01f;
            MOVE();
            if (door->t <= 0.0f) {
                door->state = 1;
                door->t = 0.0f;
                SOUND(SDEF->mA);
            }
            break;
        case 3:
            if (obj->m7A == 3) {
                if (door->open) {
                    if (D_8002D4B4 == 1 || D_8002D4B4 == 7 || D_8002D4B4 == 4) {
                        door->open = 0;
                        set_level_spawn_arg_at(&door->pos, 2);
                    }
                } else {
                    switch (D_8002D4B4) {
                    case 2:
                    case 7:
                        door->open = 1;
                        set_level_spawn_arg_at(&door->pos, 3);
                        break;
                    case 3:
                        door->open = 1;
                        door->state = 4;
                        door->t = 1.0f;
                        set_level_spawn_arg_at(&door->pos, 1);
                        break;
                    case 6:
                    case 8:
                        door->state = 4;
                        door->t = 1.0f;
                        set_level_spawn_arg_at(&door->pos, 0);
                        break;
                    }
                }
                obj->m7A = 0;
            }
            if (door->state == 3 && (door->flags & 4) && door->open == 0 &&
                distance_between_points(&gCameraPos, &door->pos) > 200.0f && !(near & 0xFF)) {
                door->state = 4;
                door->t = 1.0f;
                set_level_spawn_arg_at(&door->pos, 0);
            }
            break;
        case 4:
            door->t -= (f32) gFrameCounters.ticks * 0.01f;
            if (door->t <= 0.0f) {
                door->t = 0.0f;
                door->state = 1;
                obj->pos = door->pos;
                SOUND(SDEF->mA);
            }
            MOVE();
            if (obj->m7A == 3) {
                if (door->open) {
                    switch (D_8002D4B4) {
                    case 1:
                    case 7:
                        door->open = 0;
                        set_level_spawn_arg_at(&door->pos, 0);
                        break;
                    case 4:
                        door->open = 0;
                        door->state = 2;
                        set_level_spawn_arg_at(&door->pos, 2);
                        break;
                    }
                } else {
                    switch (D_8002D4B4) {
                    case 2:
                    case 7:
                        door->open = 1;
                        set_level_spawn_arg_at(&door->pos, 0);
                        break;
                    case 1:
                    case 4:
                    case 8:
                        door->open = 0;
                        door->state = 2;
                        set_level_spawn_arg_at(&door->pos, 2);
                        break;
                    }
                }
                obj->m7A = 0;
            } else if (near & 0xFF) {
                door->open = 0;
                door->state = 2;
                set_level_spawn_arg_at(&door->pos, 2);
            }
            break;
        }
    }
}
