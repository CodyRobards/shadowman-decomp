typedef struct { f32 x, y, z; } ActorVec3;
typedef struct { u8 pad00[0x24]; ActorVec3 pos; } ActorCameraState;
typedef struct { u8 pad00[0x5C]; s8 field5C; u8 pad5D[0x13]; ActorVec3 savedCameraPos; u8 pad7C[0x1B]; s8 field97; } ActorAttackNode;
extern s32 random_next(void);
extern s32 set_actor_state(s32);
extern s32 force_play_actor_anim(s32, s32);
extern f32 get_actor_yaw_difference(void);
extern s32 begin_actor_attack(s32);
extern s32 commit_actor_attack_with_flag(s32);
extern ActorCameraState gCamera;
extern ActorAttackNode *gActor;

/**
 * Starts this actor's attack, choosing the lead-in animation from the yaw
 * difference between the body and the actor (0-360 degrees). The camera
 * position is first saved into the actor node at +0x70. When the actor is
 * roughly facing away (difference near 180), a random roll picks between
 * the rear animations/state 0x15 and the side animations; otherwise the
 * actor turns one way or the other (animations 6/7) and attacks (0x17).
 */
void start_actor_attack_by_yaw(void) {
    f32 yawDifference;
    u32 randomRoll;

    yawDifference = get_actor_yaw_difference();
    gActor->savedCameraPos.x = gCamera.pos.x;
    gActor->savedCameraPos.y = gCamera.pos.y;
    gActor->savedCameraPos.z = gCamera.pos.z;
    if (yawDifference > 150.0f && yawDifference < 210.0f) {
        randomRoll = random_next() % 100;
        if (randomRoll < 50) {
            force_play_actor_anim(0xB, 0x1E);
            if (randomRoll < 25) {
                force_play_actor_anim(0xD, 0x1E);
            }
            set_actor_state(0x15);
        } else {
            force_play_actor_anim(6, 0x1E);
            if (randomRoll < 75) {
                force_play_actor_anim(7, 0x1E);
                begin_actor_attack(0x17);
            }
            begin_actor_attack(0x17);
        }
    } else {
        if (yawDifference < 150.0f) {
            force_play_actor_anim(6, 0x1E);
        } else {
            force_play_actor_anim(7, 0x1E);
        }
        begin_actor_attack(0x17);
    }
}
