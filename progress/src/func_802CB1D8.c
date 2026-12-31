typedef struct { f32 x, y, z; } Vec3;
typedef struct {
    u8 pad0[4];
    s16 state;
    u8 pad6[0x1C];
    s16 unk22;
    u8 pad24[0xC];
    struct { u8 pad[0x410]; f32 speed; } *anim;
} Player;
typedef struct { u8 pad[0x8C]; s32 hit; void *object; } Collision;
typedef struct { u8 pad[0x24]; Vec3 pos; f32 pad30; f32 matrix[3][3]; } Model;
extern s32 gInputHeld, gCameraYawTraceTimer, gFrameTicks, gActiveModel, gTraceResult, gTraceMode;
extern s32 gActorSlots[];
extern Collision gSweepState;
extern Player gCameraMotion;
extern char gCamera[], gCameraTransform[];
extern Vec3 gCameraPos;

void start_motion(void *, Player *, s32, s32, s32, s32);
void trace_sweep(Vec3 *, Vec3 *, f32);
f32 trace_line_mode1(Vec3 *, Vec3 *, f32);
void sweep_camera_floor(void);
s32 contacts_clear(void);
s32 camera_path_clear(void);
f32 get_object_longest_edge_yaw(void *);
s32 update_contact_camera_effects(void);
f32 trace_horiz_clearance(Vec3 *);
f32 trace_vert_clearance(Vec3 *);
f32 get_camera_downward_trace(Vec3 *);
f32 trace_camera_sweep2_clearance(Vec3 *);
f32 trace_camera_forward_clearance(void);

void func_802CB1D8(void) {
    Vec3 from, to;
    volatile Vec3 axis;
    Vec3 next;
    Vec3 *pos = &gCameraPos;
    s32 left, right;
    s32 *status;
    s32 flags;
    Player *player;

    left = (s32)trace_horiz_clearance(pos);
    right = (s32)trace_vert_clearance(pos);
    gCameraYawTraceTimer += gFrameTicks;
    if (gCameraYawTraceTimer >= 0x3D) {
        Vec3 *fromPtr = &from;
        f32 dy = *(f32 *)0x218684;
        f32 dz = *(f32 *)0x218688;
        f32 (*matrix)[3] = (f32 (*)[3])((u8 *)pos + 0x10);
        Model *model;
        f32 zero, hit;
        void *object;

        from.x = 0.0f;
        from.y = dy;
        from.z = dz;
        to.x = fromPtr->y * matrix[0][1] + fromPtr->z * matrix[0][2];
        to.y = fromPtr->y * matrix[1][1] + fromPtr->z * matrix[1][2];
        to.z = fromPtr->y * matrix[2][1] + fromPtr->z * matrix[2][2];
        model = (Model *)((u8 *)pos - 0x24);
        zero = from.x;
        to.x += model->pos.x;
        to.y += model->pos.y;
        to.z += model->pos.z;
        from = *pos;
        from.y += dy;
        gCameraYawTraceTimer = 0;
        hit = trace_line_mode1(&from, &to, 1.0f);
        gActiveModel = gSweepState.hit;
        object = gSweepState.object;
        if (object && hit != zero) {
            *(f32 *)((u8 *)model + 0x1C) = get_object_longest_edge_yaw(object);
        }
    }

    status = gActorSlots;
    if (status[2]) left = 0;
    if (status[6]) right = 0;
    player = &gCameraMotion;
    if (player->state == 0x1A) {
        if (!left) start_motion(gCamera, player, 0x3F, 0xA, 0x46, 2);
        if (!right) start_motion(gCamera, player, 0x3E, 0xA, 0x46, 2);
    } else if (player->state == 0x3E) {
        if (right && left) start_motion(gCamera, player, 0xA4, 0xA, 0x14, 2);
        if (!left) {
            if (trace_camera_forward_clearance() != 0.0f) {
                gCameraMotion.anim->speed = *(f32 *)0x21868C;
                start_motion(gCamera, &gCameraMotion, 0x40, 0xA, 0x14, 2);
            } else {
                gCameraMotion.anim->speed = *(f32 *)0x218694;
                start_motion(gCamera, &gCameraMotion, 0x12, 0xA, 0x28, 2);
            }
        }
    } else if (player->state == 0x3F) {
        if (right) {
            if (left) {
                player->anim->speed = *(f32 *)0x218690;
                start_motion(gCamera, player, 0xA5, 0xA, 0x14, 2);
            }
        } else {
            gCameraMotion.anim->speed = *(f32 *)0x218694;
            start_motion(gCamera, &gCameraMotion, 0x12, 0xA, 0x28, 2);
        }
    }

    sweep_camera_floor();
    if ((!left && !right) || !update_contact_camera_effects()) {
        gCameraMotion.anim->speed = *(f32 *)0x218698;
        start_motion(gCamera, &gCameraMotion, 0x12, 0xA, 0x28, 2);
    }

    if (gInputHeld & 2) {
        typeof(player->anim) anim;
        f32 speed;
        player = &gCameraMotion;
        anim = player->anim;
        speed = *(f32 *)0x21869C;
        anim->speed = speed;
        if (trace_camera_forward_clearance() != 0.0f) {
            if (player->state == 0x3E) start_motion(gCamera, player, 0x40, 0xA, 0, 2);
            else if (player->state == 0x3F) start_motion(gCamera, player, 0x4A, 0xA, 0, 2);
            else start_motion(gCamera, player, 0x49, 0xA, 0, 2);
        } else {
            player->anim->speed = speed;
            start_motion(gCamera, player, 0x12, 0xA, 0x28, 2);
            player->unk22 = 0x40;
        }
    }

    if (gInputHeld & 1) {
        f32 (*matrix)[3] = (f32 (*)[3])(gCameraTransform + 4);
        Vec3 *start = (Vec3 *)((u8 *)matrix - 0x10);
        Model *model = (Model *)((u8 *)matrix - 0x34);
        f32 z = *(f32 *)0x2186A0;
        axis.x = 0.0f;
        axis.y = 0.0f;
        axis.z = z;
        next.x = matrix[0][2] * z;
        next.y = matrix[1][2] * z;
        next.z = matrix[2][2] * z;
        next.x += model->pos.x;
        next.y += model->pos.y;
        next.z += model->pos.z;
        gTraceMode = 3;
        trace_sweep(start, &next, 1.0f);
        if (!gTraceResult) {
            if (camera_path_clear() && contacts_clear()) {
                start_motion(model, &gCameraMotion, 0x21, 0xA, 0x1E, 2);
            }
        } else if (contacts_clear()) {
            if (gCameraMotion.state == 0x3E) start_motion(model, &gCameraMotion, 0x4B, 0xA, 0x1E, 2);
            else if (gCameraMotion.state == 0x3F) start_motion(model, &gCameraMotion, 0x4C, 0xA, 0x1E, 2);
            else start_motion(model, &gCameraMotion, 0x1B, 0xA, 0x1E, 2);
        }
    }

    flags = gInputHeld;
    if (flags & 4) {
        if (right && left) {
            if (get_camera_downward_trace(&gCameraPos) != 0.0f) {
                start_motion((u8 *)&gCameraPos - 0x24, &gCameraMotion, 0x1C, 0xA, 0x28, 2);
            }
        }
    } else if ((flags & 8) && right && left) {
        if (trace_camera_sweep2_clearance(&gCameraPos) != 0.0f) {
            start_motion((u8 *)&gCameraPos - 0x24, &gCameraMotion, 0x1D, 0xA, 0x28, 2);
        }
    }
}
