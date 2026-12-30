typedef struct { u8 pad0[0x3B]; u8 unk3B; u8 pad3C[0x38]; f32 unk74; u8 pad78[0x2A]; s16 timer; u8 padA4[0x18]; f32 speed; } P80;
typedef struct { u8 pad0[0x10]; f32 unk10; u8 pad14[0x14]; f32 unk28; } C80;
extern C80 *gBody;
extern P80 *gActor;
extern s32 gVerticalSpeedMode;
extern f32 gLastBodyY;
s32 randomNext();
f32 cast_downward_ray_from_body(f32, u8);

/**
 * Updates the actor's vertical speed: saves the body Y to gLastBodyY, and if gVerticalSpeedMode is set
 * and the body Y differs from the actor's reference Y (field +0x74) by more than the pool threshold,
 * picks a constant speed depending on whether the body is above or below it. Otherwise, when the speed
 * timer (field +0xA2, post-decremented) expires, mode 0 picks the default pool speed (50% chance of an
 * alternate), probes downward with cast_downward_ray_from_body, and if the probe result differs from
 * the default (and lies within 0..probeLength) resets the timer to randomNext()%25+0x37 and may pick
 */
void update_actor_vertical_velocity(void) {
    f32 bodyY = gBody->unk28;

    gLastBodyY = bodyY;
    if (gVerticalSpeedMode != 0 && *(f64 *)0x214A08 < __builtin_fabs(gActor->unk74 - bodyY)) {
        gActor->speed = *(f32 *)0x214A10;
        if (bodyY < gActor->unk74) {
            gActor->speed = *(f32 *)0x214A28;
        }
    } else if (gActor->timer-- < 0) {
        if (gVerticalSpeedMode == 0) {
            f32 defaultSpeed = *(f32 *)0x214A14;
            f32 probeLength;
            f32 probeResult;
            gActor->speed = defaultSpeed;
            if (randomNext() % 100 < 50) {
                gActor->speed = *(f32 *)0x214A18;
            }
            probeLength = *(f32 *)0x214A1C;
            probeResult = cast_downward_ray_from_body(probeLength, gActor->unk3B);
            if (probeResult != defaultSpeed) {
                gActor->timer = randomNext() % 25 + 0x37;
                if (probeResult > 0.0f && probeResult < probeLength) {
                    gActor->speed = *(f32 *)0x214A20;
                }
            }
        } else {
            s32 roll = randomNext();
            gActor->speed = *(f32 *)0x214A24;
            gActor->timer = roll % 30 + 0x32;
            if (randomNext() % 100 < 60) {
                gActor->speed = *(f32 *)0x214A28;
            }
        }
    }
    gBody->unk10 = gActor->speed;
}

