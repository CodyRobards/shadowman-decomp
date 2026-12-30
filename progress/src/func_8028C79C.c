typedef struct {
    u8 pad0[0x3B];
    u8 unk3B;
    u8 pad3C[0x98 - 0x3C];
    u16 unk98;
    u8 pad9A[4];
    s16 unk9E;
    u8 padA0[0x18];
    f32 unkB8;
} State_8028C79C;
typedef struct { u8 pad[0x1C]; f32 unk1C; } Obj_8028C79C;
extern Obj_8028C79C *gBody;
extern State_8028C79C *gActor;
void update_object_rotation_matrix(void *);
s32 play_actor_anim(s32, s32);
s32 set_state_if_anim_done(s32);
s32 actor_near_body(f32);
void func_8028D100(void);
void update_body_movement_toward_target(void);

void func_8028C79C(void) {
    gBody->unk1C = gActor->unkB8;
    update_object_rotation_matrix(gBody);
    switch (gActor->unk9E) {
    case 5:
        play_actor_anim(5, 100);
        if ((u8)set_state_if_anim_done(gActor->unk3B) == 1) {
            gActor->unk9E = -1;
        }
        break;
    case 2:
        play_actor_anim(3, 100);
        if ((u8)set_state_if_anim_done(gActor->unk3B) == 1) {
            if (gActor->unk98 == 0) {
                gActor->unk98 = 1;
            } else {
                gActor->unk98 = 0;
            }
            gActor->unk9E = -1;
        }
        break;
    case 1:
        play_actor_anim(1, 100);
        if ((u8)set_state_if_anim_done(gActor->unk3B) == 1) {
            gActor->unk9E = -1;
        }
        break;
    case 3:
        play_actor_anim(2, 100);
        if ((u8)set_state_if_anim_done(gActor->unk3B) == 1) {
            gActor->unk9E = -1;
        }
        break;
    case 0:
        play_actor_anim(5, 100);
        /* fallthrough */
    case 4:
        if ((u8)actor_near_body(*(f32 *)0x2153B8) == 1) {
            gActor->unk9E = -1;
        } else {
            func_8028D100();
            update_body_movement_toward_target();
        }
        break;
    }
}
