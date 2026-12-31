typedef struct {
    u8 pad00[0x39];
    u8 m39;
    u8 pad3A;
    u8 m3B;
    u8 m3C;
    u8 pad3D[3];
    u8 m40;
    u8 pad41[0x13];
    s8 m54;
    u8 pad55[0x3D];
    u16 m92;
    u8 pad94[8];
    s16 m9C;
    s16 m9E;
    s16 mA0;
    s16 mA2;
    u8 padA4[4];
    s16 mA8;
    s16 mAA;
    s16 mAC;
    s16 mAE;
    u8 padB0[4];
    f32 mB4;
    u8 padB8[4];
    f32 mBC;
    u8 padC0[0x4C];
    u16 *m10C;
} Actor;

typedef struct {
    u8 pad00[0xC];
    s32 mC;
    s32 m10;
    s32 m14;
    u8 pad18[4];
    f32 m1C;
    u8 pad20[4];
    f32 m24;
    f32 m28;
    f32 m2C;
} Cam;

typedef struct {
    u8 pad00[0x10];
    f32 m10;
    u8 pad14[0x18];
    f32 m2C;
    u8 pad30[0x3C];
} Rec212;

extern Actor *gActor;
extern Cam *gBody;
extern f32 gTriggerVolumeBound;
extern S_D_80075568_Layout gCamera;
extern Rec212 gWeaponInfo[];

s32 random_next(void);
s32 apply_weapon_camera_shake(f32);
s32 try_set_actor_state_when_target_in_range(f32, s32);
void set_actor_state(u8);
void turn_body_yaw(f32);
s32 play_actor_anim(s32, s32);
void maybe_set_actor_state_by_chance(s16, s32);
u16 get_actor_weapon_stat_tenths(void);
void point_in_trigger_volume(f32, f32, f32);
u8 refresh_actor_line_of_sight_if_due(void);
void apply_actor_damage(void);
void accumulate_actor_velocity_and_move(void);
void update_actor_body_pitch(void);
void play_actor_state_animation(s32, s32, s32, s32);
void update_actor_attack_or_move_to_goal_node(s32);
void turn_body_toward_actor_yaw(s32);
f64 fabs(f64);

/**
 * Actor behaviour update, called through the actor update table. Periodically refreshes the
 * trigger-volume height bound and line of sight, then runs the actor's state machine (idle, chase,
 * attack, turning and strafing states with randomised timers and yaw rates), applies weapon camera
 * shake on a per-weapon cooldown, and finally moves the actor and updates its body pitch.
 */
void update_actor_state_machine(void) {
    Cam *body;
    S_D_80075568_Layout *camera;
    s32 weaponKind;
    s16 v;

    if (gActor->mAE-- <= 0) {
        gActor->mAE = 20;
        point_in_trigger_volume(gBody->m24, gBody->m28, gBody->m2C);
        gActor->mB4 = gTriggerVolumeBound - *(f32 *)0x214630;
        return;
    }
    if (refresh_actor_line_of_sight_if_due() == 0) {
        return;
    }
    if (gBody->m28 > gActor->mB4) {
        gBody->m28 = gActor->mB4;
    }
    apply_actor_damage();
    switch (gActor->m3B) {
    case 0:
        play_actor_state_animation(-1, -1, -1, 0);
        return;
    case 1:
        try_set_actor_state_when_target_in_range(gWeaponInfo[gActor->m40].m2C, 2);
        return;
    case 2:
        play_actor_anim(0, 0);
        if (gActor->m3C == 4) {
            body = gBody;
            camera = &gCamera;
            if (*(f32 *)0x2146A0 < __builtin_fabsf(body->m28 - camera->pos.y)) {
                gActor->mBC = *(f32 *)0x2146A4;
                if (body->m28 > camera->pos.y) {
                    gActor->mBC = *(f32 *)0x2146A8;
                }
            }
        }
        if (gActor->m3C == 2) {
            if (gActor->m9C != 0) {
                gActor->m9C--;
            } else if (--gActor->mA8 <= 0) {
                gActor->mA8 = 150;
                if ((random_next() & 0x1F) >= 0x10) {
                    gActor->m9E = (random_next() & 6) - 3;
                    gActor->mA0 = (random_next() & 0x14) + 0x14;
                    set_actor_state(0x14);
                } else {
                    gActor->m9E = (random_next() & 4) - 2;
                    gActor->mA0 = (random_next() & 0xA) + 0xA;
                    set_actor_state(0x16);
                }
            }
            if (random_next() % 100 < 20) {
                gActor->mBC = 0;
                if (random_next() % 100 < 16) {
                    gActor->mBC = *(f32 *)0x2146AC;
                }
                if (random_next() % 100 < 4) {
                    gActor->mBC = *(f32 *)0x2146B0;
                }
            }
        }
        if (gActor->m54-- <= 0) {
            set_actor_state(4);
        }
        break;
    case 4:
        update_actor_attack_or_move_to_goal_node(5);
        gActor->m54 = 10;
        break;
    case 5:
        turn_body_toward_actor_yaw(2);
        break;
    case 3:
        turn_body_yaw((f32)(random_next() & 7));
        gActor->m54 = 10;
        set_actor_state(2);
        break;
    case 15:
        if (gActor->m92 == 0) {
            gActor->m92 = 1;
            if ((random_next() & 0x3F) >= 0x20) {
                gActor->m9E = -10;
            } else {
                gActor->m9E = 10;
            }
            gActor->mA0 = random_next() % 3 + 15;
        } else if (--gActor->mA0 > 0) {
            turn_body_yaw(gActor->m9E);
        } else {
            gActor->m92 = 0;
            set_actor_state(2);
        }
        gBody->mC = 0;
        gBody->m10 = 0;
        gBody->m14 = 0;
        gActor->m54 = 20;
        return;
    case 24:
        if (gActor->mA2-- <= 0) {
            gActor->m54 = 0;
            set_actor_state(2);
        }
        break;
    case 21:
        gBody->m1C += gActor->m9E;
        if (gActor->mA0-- <= 0) {
            s32 r = random_next();
            gActor->mBC = 0;
            gActor->mA2 = r % 25 + 25;
            gActor->mA0 = random_next() % 10 + 15;
            set_actor_state(0x18);
        }
        break;
    case 20:
        gBody->m1C += gActor->m9E;
        if (gActor->mA0-- <= 0) {
            gActor->m9E -= gActor->m9E * 2;
            gActor->mA0 = random_next() % 10 + 15;
            set_actor_state(0x15);
        }
        break;
    case 23:
        gBody->m1C += gActor->m9E;
        if (gActor->mA0-- <= 0) {
            gActor->m9E -= gActor->m9E * 2;
            gActor->mA0 = random_next() % 10 + 15;
            set_actor_state(2);
        }
        break;
    case 22:
        gBody->m1C += gActor->m9E;
        if (gActor->mA0-- <= 0) {
            gActor->mA0 = random_next() % 10 + 15;
            set_actor_state(2);
        }
        break;
    case 25:
        gActor->m9E = (random_next() & 0x18) - 12;
        gActor->mA0 = (random_next() & 0xA) + 10;
        maybe_set_actor_state_by_chance(0x7F, 0x17);
        break;
    }
    if (gActor->mAA != 0) {
        gActor->mAA--;
    } else {
        weaponKind = get_actor_weapon_stat_tenths();
        if (weaponKind != 0 && fabs(gBody->m28 - gCamera.pos.y) < *(f64 *)0x2146B8) {
            if ((u8)apply_weapon_camera_shake(gWeaponInfo[gActor->m40].m10) == 1) {
                if (weaponKind == 1) {
                    gActor->mAA = 60;
                }
                if (weaponKind == 2) {
                    gActor->mAA = 50;
                }
                if (weaponKind == 3) {
                    gActor->mAA = 40;
                }
                if (weaponKind == 4) {
                    gActor->mAA = 30;
                }
                if (weaponKind == 5) {
                    gActor->mAA = 20;
                }
                if (weaponKind == 6) {
                    gActor->mAA = 15;
                }
                if (weaponKind == 7) {
                    gActor->mAA = 10;
                }
                if (weaponKind == 8) {
                    gActor->mAA = 5;
                }
                if (weaponKind == 9) {
                    gActor->mAA = 2;
                }
                gActor->mAC = 2;
                if ((random_next() & 0x3F) >= 0x20) {
                    gActor->m9E = -30;
                } else {
                    gActor->m9E = 30;
                }
            }
        }
        gActor->m9C = 50;
    }
    gActor->m10C[0xE] |= 0x60;
    accumulate_actor_velocity_and_move();
    update_actor_body_pitch();
    if (gActor->m39 != 0) {
        set_actor_state(0xF);
    }
}
