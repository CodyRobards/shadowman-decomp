typedef struct { u8 pad0[0x9A]; u16 subState; u8 pad1[0xA6 - 0x9C]; s16 countdown; } BodyMotionActor;
typedef struct { u8 pad0[0x28]; f32 positionY; u8 pad1[0x71 - 0x2C]; s8 teamId; u8 pad2[0x88 - 0x72]; void *teamNode; } BodyMotionBody;
extern s32 D_800458F0; /* effect flag word; also gates this update's sound/effect path elsewhere */
extern u16 D_80052776; /* frame tick count subtracted from the countdown */
extern void *gBody;
extern BodyMotionActor *gCurrentBodyActor;
extern BodyMotionBody *gCurrentBodyObject;
void refresh_body_variant(void *);
void move_node_to_team_list(void *, s32);
void accumulate_actor_velocity_and_move(void);

/**
 * Per-frame update for the current body motion (the gCurrentBodyActor actor /
 * gCurrentBodyObject body pair that start_current_body_motion and
 * start_body_motion_from_spawn launch, reached through a behaviour
 * table). When the effect flag D_800458F0 is set it instead hands the
 * body to refresh_body_variant. Otherwise it steps the actor's sub-state:
 * state 0 puts the body node on team list 9 (if not already there) and
 * sets its height to the constant at 0x2142E0; state 1 advances the
 * actor by its animation velocity, counts the sub-state countdown
 * down by the frame tick count, and when it expires drops the height
 * by the constant at 0x2142E4 and returns to state 0.
 */
void update_body_motion_state(void) {
    if (D_800458F0 != 0) {
        refresh_body_variant(gBody);
    } else {
        switch (gCurrentBodyActor->subState) {
        case 0:
            if (gCurrentBodyObject->teamId != 9) {
                move_node_to_team_list(gCurrentBodyObject->teamNode, 9);
                gCurrentBodyObject->positionY = *(f32 *)0x2142E0;
            }
            break;
        case 1:
            accumulate_actor_velocity_and_move();
            gCurrentBodyActor->countdown -= D_80052776;
            if (gCurrentBodyActor->countdown < 0) {
                gCurrentBodyObject->positionY -= *(f32 *)0x2142E4;
                gCurrentBodyActor->subState = 0;
            }
            break;
        }
    }
}
