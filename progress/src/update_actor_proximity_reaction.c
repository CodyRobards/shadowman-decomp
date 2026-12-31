f32 distance_within_radius(f32, f32, s32, s32, f32, f32, f32);
s32 play_actor_anim(s32, s32);
void set_actor_state(u8);
extern S_D_80075568_Layout gCamera;
extern ShadowmanActorBody *gBody;
extern ShadowmanActorNode *gActor;

/**
 * Plays the actor's proximity reaction when the camera is within the
 * radius constant at 0x2148D4 of the actor's body: distance_within_radius
 * returns the squared distance in range and -1.0f (0x2148D8) out of
 * range. Plays animation 0xDC, sets the actor's field92 to 2 and moves
 * it to state 3. The third/fourth arguments are passed as s32 holding
 * the float bits of camera z / body x, as this function's prototype in
 * the original requires.
 */
void update_actor_proximity_reaction(void) {
    S_D_80075568_Layout *camera = &gCamera;
    ShadowmanActorBody *body = gBody;
    if (distance_within_radius(camera->pos.x, camera->pos.y, *(s32 *)&camera->pos.z, *(s32 *)&body->position[0], body->position[1], body->position[2], *(f32 *)0x2148D4) != *(f32 *)0x2148D8) {
        play_actor_anim(1, 0xDC);
        gActor->field92 = 2;
        set_actor_state(3);
    }
}
