typedef struct { f32 x, y, z; } Vec1EB4;
typedef struct {
    u8 pad0[0x3B];
    u8 unk3B;
    u8 pad3C[4];
    u8 weapon;
    u8 pad41[3];
    s32 flags;
    u8 pad48[0x38];
    f32 dist;
    f32 yaw;
} Player1EB4;
typedef struct {
    Vec1EB4 pos;
    u8 padC[0x60];
    Player1EB4 *player;
} Actor1EB4;
typedef struct { u8 pad0[0x20]; s32 unk20; s32 unk24; } Info1EB4;
typedef struct { u8 pad0[0xC]; Info1EB4 *info; u8 pad10[8]; s32 type; } Entry1EB4;
typedef struct { u8 pad0[0xA]; s8 unkA; u8 padB[5]; f32 range; u8 pad14[0x58]; } Weapon1EB4;
typedef struct { u8 pad0[0x18]; f32 pitch; f32 yaw; u8 pad20[4]; Vec1EB4 pos; } Camera1EB4;
typedef struct { u8 pad0[0x18]; f32 pitch; } View1EB4;
extern Weapon1EB4 gWeaponInfo[];
extern f32 gAimConeHalfAngle;
extern s32 gAimSlot;
extern View1EB4 *gView;
extern s32 gAltViewActive;
extern u16 gCameraMotionMode;
extern Camera1EB4 gCamera;
extern s32 gUnderwater;
extern Actor1EB4 *gAimTargets[];
extern s32 gAimCandidateCount;
extern s32 gAimFallbackPlayerCount;
extern f32 gAimBestScore;
extern f32 gAimMaxDistSq;
s32 is_actor_visible(Actor1EB4 *);
void calc_angles_to_target(Vec1EB4 *, Actor1EB4 *, f32 *);
s32 trace_line_of_sight(Vec1EB4 *, Actor1EB4 *, f32, s32);
#define NORM(a) while ((a) < 0.0f) (a) += 360.0f; while ((a) > 360.0f) (a) -= 360.0f;

/**
 * Evaluate one auto-aim candidate: filter it by entry type, distance and the camera aim cone, then
 * score how centered and how close the target is. If the score beats gAimBestScore and the
 * line-of-sight trace is clear, the actor is locked into gAimTargets[gAimSlot] and the candidate
 * counters are bumped; this runs per candidate from the aim update (update_aim_targets).
 */
void evaluate_target_candidate(Entry1EB4 *entry, Actor1EB4 *actor) {
    f32 ang[3];
    f32 weight;
    f32 dist;
    f32 yaw;
    f32 pitch;
    f32 score;

    if (entry->type == 1) {
        Player1EB4 *player = actor->player;
        if (player->unk3B == 0 && gAimSlot != 2) {
            return;
        }
        if (!(player->flags & 0x8000000)) {
            return;
        }
        weight = gWeaponInfo[player->weapon].unkA;
        if (weight == 0.0f) {
            weight = 1.0f;
        }
        dist = player->dist;
        if (dist == -1.0f || dist > gAimMaxDistSq) {
            return;
        }
        ang[1] = player->yaw;
        if (dist != 0.0f && dist < gWeaponInfo[player->weapon].range * gWeaponInfo[player->weapon].range) {
            player->flags |= 0x800000;
        }
    } else if (entry->type == 2) {
        f32 dx, dy, dz;
        Info1EB4 *info = entry->info;
        if (gAimSlot == 2) {
            if (info->unk20 == 0 && info->unk24 == 0) {
                return;
            }
        } else if (info->unk20 == 0) {
            return;
        }
        dx = gCamera.pos.x - actor->pos.x;
        dy = gCamera.pos.y - actor->pos.y;
        dz = gCamera.pos.z - actor->pos.z;
        dist = dx * dx + dy * dy + dz * dz;
        if (dist > gAimMaxDistSq) {
            return;
        }
        weight = 1.0f;
    } else {
        return;
    }
    calc_angles_to_target(&gCamera.pos, actor, ang);
    yaw = ang[1] - gCamera.yaw;
    NORM(yaw)
    if (yaw > 360.0f - gAimConeHalfAngle || yaw < gAimConeHalfAngle) {
        if (gAltViewActive == 0) {
            ang[0] += gCamera.pitch;
            NORM(ang[0])
            if (gUnderwater != 0 && (gCameraMotionMode & 0x100)) {
                ang[0] -= 90.0f;
                NORM(ang[0])
                if (!(ang[0] > 335.0f || ang[0] < 25.0f)) {
                    return;
                }
            } else if (!(ang[0] > 315.0f || ang[0] < 45.0f)) {
                return;
            }
        } else {
            pitch = ang[0] + gView->pitch;
            NORM(pitch)
            if (!(pitch > 340.0f || pitch < 20.0f)) {
                return;
            }
        }
        if (dist != 0.0f && is_actor_visible(actor) != 0) {
            if (yaw > 180.0f) {
                yaw -= 360.0f;
            }
            yaw = fabsf(yaw);
            score = fabsf((gAimConeHalfAngle - yaw) / gAimConeHalfAngle);
            score = (score + 5.0f) * 0.16666667f;
            dist = 1.0f - dist / gAimMaxDistSq;
            dist *= (weight * score);
            if (actor == gAimTargets[0] || actor == gAimTargets[1]) {
                dist *= 0.5f;
            }
            if (dist > gAimBestScore) {
                if (entry->type == 1) {
                    if (gAimSlot != 2) {
                        gAimCandidateCount++;
                    } else {
                        gAimFallbackPlayerCount++;
                    }
                    if (trace_line_of_sight(&gCamera.pos, actor, 1.0f, 1) == 0) {
                        gAimBestScore = dist;
                        gAimTargets[gAimSlot] = actor;
                    }
                } else {
                    gAimCandidateCount++;
                    if (trace_line_of_sight(&gCamera.pos, actor, 1.0f, 1) == 0) {
                        gAimBestScore = dist;
                        gAimTargets[gAimSlot] = actor;
                    }
                }
            }
        }
    }
}
