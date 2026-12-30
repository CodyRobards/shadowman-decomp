typedef struct { u8 pad0[0x40]; u8 type; u8 pad41[0x5B]; s16 timer; u8 pad9E[0x1E]; f32 vel; } ActorAlt;
typedef struct { u8 pad0[0x30]; f32 height; u8 pad34[0x38]; } WeaponInfoAlt;
typedef struct { u8 pad0[0x1C]; f32 y; } BodyPosAlt;
extern ActorAlt *gActor;
extern u16 D_80052776;
extern BodyPosAlt *gBody;
extern const WeaponInfoAlt gWeaponInfo[];
f32 trace_aim_probe(f32, f32, f32);
void set_actor_state(s32);
f32 fabsf(f32);

/**
 * Periodic actor altitude adjustment, called through the actor update table.
 * Every 10 ticks (timer counts down by the frame tick count in D_80052776, the
 * low halfword of gFrameTicks) it probes the aim clearance upward and downward
 * from the actor body's weapon height, treating a miss (0) as the 600-unit
 * probe limit. If either side is blocked and the clearances differ by more
 * than 100 (or the actor is already drifting), it picks a vertical velocity of
 * 2 toward the more open side, moves the body by it, and switches to state 2.
 */
void update_actor_altitude(void) {
    f32 up, down;
    gActor->timer -= D_80052776;
    if (gActor->timer <= 0) {
        gActor->timer = 10;
        up = trace_aim_probe(-200.0f, gWeaponInfo[gActor->type].height, 600.0f);
        if (up == 0.0f) up = 600.0f;
        down = trace_aim_probe(200.0f, gWeaponInfo[gActor->type].height, 600.0f);
        if (down == 0.0f) down = 600.0f;
        if (up < 600.0f || down < 600.0f) {
            if (fabsf(up - down) > 100.0f || gActor->vel < 2.0f) {
                if (up < down) {
                    gActor->vel = -2.0f;
                } else {
                    gActor->vel = 2.0f;
                }
            }
            gBody->y += gActor->vel;
            set_actor_state(2);
        }
    }
}
