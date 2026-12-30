typedef struct { f32 x, y, z; } Vec3;
typedef struct { Vec3 r[3]; } Mtx3;
typedef struct { f32 x, y, z, d; } Plane;
typedef struct {
    u8 pad0[0x1C];
    Plane *planes;
} CollisionModel;
typedef struct {
    u8 pad0[0x34];
    Mtx3 mtx;
    u8 pad58[0x30];
    s32 unk88;
} Collider;
typedef struct {
    u8 pad0[8];
    u16 plane;
} Face;
typedef struct {
    CollisionModel *model;
    Collider *object;
    Face *face;
} ContactHit;
typedef struct {
    u8 pad0[0x16];
    s16 count;
    u8 pad18[4];
    ContactHit hits[5];
} ContactList;
typedef struct {
    u8 pad0[0x40C];
    s32 unk40C;
    s32 unk410;
} MotionState;
typedef struct {
    u8 pad0[0x30];
    MotionState *entries;
} CameraMotion;
typedef struct {
    Vec3 position;
    u8 padC[4];
    f32 velocity;
    u8 pad14[0x10];
    Vec3 eye;
} Actor;

void start_motion(Actor *, CameraMotion *, s32, s32, s32, s32);
s32 trace_collision(Vec3 *, Vec3 *, f32);
s32 trace_line_mode1(Vec3 *, Vec3 *, f32);
extern ContactList gContacts;
extern u16 gExternalMotionActive;
extern s32 gGroundContactState;
extern s32 gGroundContactTicks;
extern s32 gAirborneTicks;
extern s32 gFrameCounters[];
extern CollisionModel *gActiveModel;
extern s32 gTraceResult;
extern CameraMotion gCameraMotion;
extern MotionState *gCameraMotionEntries;
extern Actor gCamera;
extern Vec3 gExternalMotion;
extern Vec3 gGroundContactPos;

static inline void rotate_vec3(Vec3 *out, Vec3 *v, Mtx3 *m)
{
    f32 x = v->x;
    f32 y = v->y;
    f32 z = v->z;

    out->x = x * m->r[0].x + y * m->r[0].y + z * m->r[0].z;
    out->y = x * m->r[1].x + y * m->r[1].y + z * m->r[1].z;
    out->z = x * m->r[2].x + y * m->r[2].y + z * m->r[2].z;
}

/**
 * Keeps the camera's ground-contact bookkeeping in sync every frame.
 * While nothing is touching the ground it clears the contact counters and, during a
 * fast fall, traces 120 units below the camera; a trace that finds no floor restarts
 * the falling camera motion. While contacts are registered it ignores downward-facing
 * surfaces (normal.y < -0.8), accumulates gGroundContactTicks, and starts the landed
 * camera motion once contact has held long enough.
 */
void update_camera_ground_contact(void)
{
    Vec3 normal;
    Vec3 start;
    Vec3 end;
    Plane *plane;
    Face *face;
    s32 i;

    if (gGroundContactState == 2) {
        f32 dx = gCamera.eye.x - gGroundContactPos.x;
        f32 dy = gCamera.eye.y - gGroundContactPos.y;
        f32 dz = gCamera.eye.z - gGroundContactPos.z;

        if (dx * dx + dy * dy + dz * dz > 10000.0f) {
            gGroundContactState = 0;
        }
    }
    if (gContacts.count == 0) {
        gGroundContactTicks = 0;
        if (gExternalMotionActive == 0) {
            if (gCamera.velocity <= -3.0f) {
                start = gCamera.position;
                end = gCamera.position;
                end.y -= 120.00001f;
                trace_collision(&start, &end, 1.0f);
                if (gTraceResult == 0) {
                    gCameraMotion.entries->unk410 = 0;
                    gCameraMotion.entries->unk40C = 0;
                    start_motion(&gCamera, &gCameraMotion, 0x12, 0xA, 0x28, 2);
                }
            }
        } else if (gExternalMotion.x * gExternalMotion.x + gExternalMotion.y * gExternalMotion.y + gExternalMotion.z * gExternalMotion.z < 4.5f) {
            if (gCamera.velocity < -3.0f) {
                start = gCamera.position;
                end = gCamera.position;
                end.y -= 120.00001f;
                trace_line_mode1(&start, &end, 1.0f);
                if (gTraceResult == 0) {
                    if (++gAirborneTicks > 6) {
                        gCameraMotionEntries->unk410 = 0;
                    }
                    gCameraMotion.entries->unk40C = 0;
                    start_motion(&gCamera, &gCameraMotion, 0x12, 0xA, 0x28, 2);
                }
            }
        } else {
            gAirborneTicks = 0;
        }
    } else {
        gAirborneTicks = 0;
        if (gExternalMotion.x * gExternalMotion.x + gExternalMotion.y * gExternalMotion.y + gExternalMotion.z * gExternalMotion.z < 100.0f) {
            for (i = 0; i < 5; i++) {
                if (gContacts.hits[i].model == (CollisionModel *)-1) {
                    break;
                }
                face = gContacts.hits[i].face;
                if (face == NULL) {
                    break;
                }
                if (gContacts.hits[i].object != NULL) {
                    if (gContacts.hits[i].object->unk88 == 0) {
                        gActiveModel = gContacts.hits[i].model;
                        plane = &gActiveModel->planes[face->plane];
                        if (gActiveModel->planes != NULL) {
                            if (plane->y < -0.8f) {
                                gGroundContactState = 0;
                                gGroundContactTicks = 0;
                                return;
                            }
                        }
                    } else {
                        gActiveModel = gContacts.hits[i].model;
                        plane = &gActiveModel->planes[face->plane];
                        if (plane != NULL) {
                            rotate_vec3(&normal, (Vec3 *)plane, &gContacts.hits[i].object->mtx);
                            if (normal.y < -0.8f) {
                                gGroundContactTicks = 0;
                                gGroundContactState = 0;
                                return;
                            }
                        } else {
                            gActiveModel = gContacts.hits[i].model;
                            plane = &gActiveModel->planes[face->plane];
                            if (plane != NULL) {
                                rotate_vec3(&normal, (Vec3 *)plane, &gContacts.hits[i].object->mtx);
                                if (normal.y < -0.8f) {
                                    gGroundContactState = 0;
                                    gGroundContactTicks = 0;
                                    return;
                                }
                            }
                        }
                    }
                }
            }
            gGroundContactTicks += gFrameCounters[1];
            if (gGroundContactTicks >= 16 && gGroundContactState < 2) {
                start_motion(&gCamera, &gCameraMotion, 0x6B, 0xA, 0x4B, 2);
                gGroundContactTicks = 0;
            }
        }
    }
}
