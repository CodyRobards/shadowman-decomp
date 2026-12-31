void add_camera_shake(float, void *, int, int);

/**
 * Actor behaviour handler (called through a behaviour table): the actor is at entry+8 and its
 * behaviour state at actor+0x6C; when the state phase is 1 it advances to phase 2 and shakes the
 * camera at the actor's position (actor+0x24) with the strength constant at ROM 0x203080.
 */
void shake_camera_at_actor_position(void *entry) {
    char *actor = *(char **)((char *)entry + 8);
    s32 *state = *(s32 **)(actor + 0x6C);
    if (*state == 1) {
        float shakeStrength = *(float *)0x203080;
        *state = 2;
        add_camera_shake(shakeStrength, actor + 0x24, 0, -1);
    }
}

