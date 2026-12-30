typedef struct { f32 x, y, z; } VecR;
typedef struct { u8 pad0[0x24]; VecR pos; } CamR;
typedef struct { u8 pad0[0x5C]; s8 b5C; u8 pad5D[0x13]; VecR v; u8 pad7C[0x1B]; s8 b97; } PathR;
extern s32 randomNext(void);
extern s32 set_actor_state(s32);
extern s32 force_play_actor_anim(s32, s32);
extern f32 get_actor_yaw_difference(void);
extern s32 begin_actor_attack(s32);
extern s32 func_80285564(s32);
extern CamR gCamera;
extern PathR *gActor;

void func_802853B0(void) {
    f32 t;
    u32 r;

    t = get_actor_yaw_difference();
    gActor->v.x = gCamera.pos.x;
    gActor->v.y = gCamera.pos.y;
    gActor->v.z = gCamera.pos.z;
    if (t > 150.0f && t < 210.0f) {
        r = randomNext() % 100;
        if (r < 50) {
            force_play_actor_anim(8, 0x4B);
            set_actor_state(0x14);
        } else if (r < 75) {
            force_play_actor_anim(2, 0);
            gActor->b5C = gActor->b97;
            set_actor_state(0x1B);
        } else {
            force_play_actor_anim(1, 0);
            gActor->b5C = -gActor->b97;
            set_actor_state(0x1B);
        }
    } else {
        if (t < 150.0f) {
            force_play_actor_anim(2, 0);
        } else {
            force_play_actor_anim(1, 0);
        }
        func_80285564(0x1B);
    }
}
