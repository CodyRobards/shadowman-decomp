typedef struct { u8 p0[0xD]; s8 sD; s8 sE; u8 p1[0x6C - 0xF]; } E212078;
typedef struct { u8 p0[0x2C]; u16 u2C; u8 p1[0x12]; u8 b40; u8 p2[3]; s32 flags; u8 p3[0x14]; s8 s5C; } P7AFF8;
typedef struct { u8 p0[0x1C]; f32 f1C; } P6A4FC;
extern E212078 gWeaponInfo[];
extern P6A4FC *gBody;
extern P7AFF8 *gActor;
void set_actor_state(s32);
void turn_body_yaw(f32);
f32 absolute_yaw_difference(f32, f32);

s32 turn_body_toward_actor_yaw(u8 arg0) {
    E212078 *tbl = gWeaponInfo;
    E212078 *ent = &tbl[gActor->b40];
    s8 limit = ent->sD;
    u16 want = gActor->u2C;
    f32 cur = gBody->f1C;

    if (gActor->flags & 0x40) {
        limit = ent->sE;
    }
    if (absolute_yaw_difference(cur, want) <= limit || gActor->s5C == 0) {
        gBody->f1C = gActor->u2C;
        set_actor_state(arg0);
        gActor->flags &= ~0x40;
        gActor->flags &= ~0x400000;
        return 1;
    }
    turn_body_yaw(gActor->s5C);
    return 0;
}

