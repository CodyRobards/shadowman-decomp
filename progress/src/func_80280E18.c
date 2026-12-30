typedef struct { f32 x, y, z; } VecR;
typedef struct { u8 pad0[0x24]; VecR pos; } CamR;
typedef struct { u8 pad0[0x5C]; s8 b5C; u8 pad5D[0x13]; VecR v; u8 pad7C[0x1B]; s8 b97; } PathR;
extern s32 randomNext(void);
extern s32 set_actor_state(s32);
extern s32 force_play_actor_anim(s32, s32);
extern f32 get_actor_yaw_difference(void);
extern s32 begin_actor_attack(s32);
extern s32 commit_actor_attack_with_flag(s32);
extern CamR gCamera;
extern PathR *gActor;

void func_80280E18(void) {
    f32 t;
    u32 r;

    t = get_actor_yaw_difference();
    gActor->v.x = gCamera.pos.x;
    gActor->v.y = gCamera.pos.y;
    gActor->v.z = gCamera.pos.z;
    if (t > 150.0f && t < 210.0f) {
        r = randomNext() % 100;
        if (r < 50) {
            force_play_actor_anim(0xB, 0x1E);
            if (r < 25) {
                force_play_actor_anim(0xD, 0x1E);
            }
            set_actor_state(0x15);
        } else {
            force_play_actor_anim(6, 0x1E);
            if (r < 75) {
                force_play_actor_anim(7, 0x1E);
                begin_actor_attack(0x17);
            }
            begin_actor_attack(0x17);
        }
    } else {
        if (t < 150.0f) {
            force_play_actor_anim(6, 0x1E);
        } else {
            force_play_actor_anim(7, 0x1E);
        }
        begin_actor_attack(0x17);
    }
}
