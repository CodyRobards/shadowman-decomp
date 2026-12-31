typedef struct { f32 x, y, z; } VecR;
typedef struct { u8 pad0[0x24]; VecR pos; } CamR;
typedef struct { u8 pad0[0x5C]; s8 turnAmount; u8 pad5D[0x13]; VecR savedCameraPos; u8 pad7C[0x1B]; s8 turnMagnitude; } PathR;
extern s32 random_next(void);
extern s32 set_actor_state(s32);
extern s32 force_play_actor_anim(s32, s32);
extern f32 get_actor_yaw_difference(void);
extern s32 begin_actor_attack(s32);
extern s32 commit_actor_attack_with_flag(s32);
extern CamR gCamera;
extern PathR *gActor;

/**
 * Actor behaviour tick (reached through a table, not directly): saves the camera
 * position into the actor, then reacts to the yaw difference between the actor
 * and the camera. If the camera is roughly behind the actor (150-210 degrees),
 * a random roll picks between playing anim 8 and entering state 0x14, or
 * turning one way or the other (anim 1/2, turnAmount = +/- turnMagnitude,
 * state 0x1B). Otherwise it plays anim 2 (camera to the left) or anim 1
 * (to the right) and commits attack 0x1B.
 */
void choose_actor_attack_or_turn(void) {
    f32 yawDifference;
    u32 randomPercent;

    yawDifference = get_actor_yaw_difference();
    gActor->savedCameraPos.x = gCamera.pos.x;
    gActor->savedCameraPos.y = gCamera.pos.y;
    gActor->savedCameraPos.z = gCamera.pos.z;
    if (yawDifference > 150.0f && yawDifference < 210.0f) {
        randomPercent = random_next() % 100;
        if (randomPercent < 50) {
            force_play_actor_anim(8, 0x4B);
            set_actor_state(0x14);
        } else if (randomPercent < 75) {
            force_play_actor_anim(2, 0);
            gActor->turnAmount = gActor->turnMagnitude;
            set_actor_state(0x1B);
        } else {
            force_play_actor_anim(1, 0);
            gActor->turnAmount = -gActor->turnMagnitude;
            set_actor_state(0x1B);
        }
    } else {
        if (yawDifference < 150.0f) {
            force_play_actor_anim(2, 0);
        } else {
            force_play_actor_anim(1, 0);
        }
        commit_actor_attack_with_flag(0x1B);
    }
}
