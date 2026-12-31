/* Actor record for the teleporting actor: state byte at +0x3B, away flag
 * at +0x90 (1 after teleporting to a random spot, 0 at home), the frame
 * timers at +0xA0..+0xA9, and the anchor point at +0xC8 the body is
 * range-checked against. */
typedef struct { u8 pad0[0x3B]; u8 state; u8 pad3C[0x54]; u16 atRandomSpot; u8 pad92[0xE]; s16 teleportTimer, turnStartTimer, turnTimer, turnRate, turnWaitTimer; u8 padAA[0x1E]; f32 anchorX, anchorY, anchorZ; } TeleportActor;
typedef struct { u8 pad0[0x24]; f32 pos[3]; } ActorBody;
extern TeleportActor *gActor;
extern ActorBody *gBody;
f32 distance_within_radius(f32, f32, f32, f32, f32, f32, f32);
s32 play_sound();
u32 random_next(void);
void turn_body_yaw(f32);
void apply_actor_damage(void);
s32 play_actor_state_animation(s32, s32, s32, s32);
void move_actor_forward(void);
void teleport_actor_to_random_spot(void);
void teleport_actor_home(void);

/**
 * Per-frame update for this actor, called through the actor update table.
 * Applies damage first. State 0 just plays the actor's reaction-state
 * animation (no animation ids). State 1 runs the wander cycle: after the
 * turn-wait and turn-start timers run down it plays a sound and starts a
 * random turn (turnTimer frames at +/-6 yaw per frame); between turns it
 * counts down the teleport timer - while the body is beyond the anchor
 * radius and the timer is still running it walks forward, otherwise it
 * teleports to a random spot when at home, or back home when away, and
 * walks forward. The radius and its clamped return value are ROM float
 * constants at 0x214DA0/0x214DA4.
 */
void update_actor_teleport_state(void) {
    apply_actor_damage();
    switch (gActor->state) {
    case 0:
        play_actor_state_animation(-1, -1, -1, 0);
        return;
    case 1:
        if (gActor->turnStartTimer > 0) {
            if (gActor->turnWaitTimer > 0) {
                gActor->turnWaitTimer--;
                return;
            }
            if (--gActor->turnStartTimer <= 0) {
                play_sound(0x7F, gBody->pos, 0);
                gActor->turnTimer = (s32)random_next() % 360 / 6;
                gActor->turnRate = -6;
                if (random_next() & 1) {
                    gActor->turnRate = 6;
                }
            }
        }
        if (gActor->turnTimer > 0) {
            turn_body_yaw(gActor->turnRate);
            if (--gActor->turnTimer <= 0) {
                gActor->teleportTimer = 0;
                gActor->turnStartTimer = (random_next() & 0x1F) + 0x1F;
                gActor->turnWaitTimer = (random_next() & 0x1F) + 0xF;
            }
            return;
        }
        gActor->teleportTimer--;
        if (distance_within_radius(gActor->anchorX, gActor->anchorY, gActor->anchorZ, gBody->pos[0], gBody->pos[1], gBody->pos[2], *(f32 *)0x214DA0) == *(f32 *)0x214DA4 && gActor->teleportTimer > 0) {
            break;
        }
        if (gActor->atRandomSpot == 0) {
            teleport_actor_to_random_spot();
        } else {
            teleport_actor_home();
        }
        break;
    }
    move_actor_forward();
}
