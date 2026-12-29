typedef struct { f32 x, y, z; } Vec802C3274;
typedef struct { Vec802C3274 r[3]; } Mtx802C3274;
typedef struct { f32 x, y, z, d; } Plane802C3274;
typedef struct {
    u8 pad0[0x1C];
    Plane802C3274 *planes;
} Model802C3274;
typedef struct {
    u8 pad0[0x34];
    Mtx802C3274 mtx;
    u8 pad58[0x30];
    s32 unk88;
} Object802C3274;
typedef struct {
    u8 pad0[8];
    u16 plane;
} Face802C3274;
typedef struct {
    Model802C3274 *model;
    Object802C3274 *object;
    Face802C3274 *face;
} Hit802C3274;
typedef struct {
    u8 pad0[0x16];
    s16 count;
    u8 pad18[4];
    Hit802C3274 hits[5];
} Contact802C3274;
typedef struct {
    u8 pad0[0x40C];
    s32 unk40C;
    s32 unk410;
} State802C3274;
typedef struct {
    u8 pad0[0x30];
    State802C3274 *state;
} Anim802C3274;
typedef struct {
    Vec802C3274 position;
    u8 padC[4];
    f32 velocity;
    u8 pad14[0x10];
    Vec802C3274 eye;
} Actor802C3274;

void start_motion(Actor802C3274 *, Anim802C3274 *, s32, s32, s32, s32);
s32 trace_line_mode3(Vec802C3274 *, Vec802C3274 *, f32);
s32 trace_line_mode1(Vec802C3274 *, Vec802C3274 *, f32);
extern Contact802C3274 gContacts;
extern u16 D_8004541C;
extern s32 gGroundContactState;
extern s32 gGroundContactTicks;
extern s32 gAirborneTicks;
extern s32 D_80052770[];
extern Model802C3274 *gActiveModel;
extern s32 gTraceResult;
extern Anim802C3274 gCameraMotion;
extern State802C3274 *gCameraMotionEntries;
extern Actor802C3274 gCamera;
extern Vec802C3274 gExternalMotion;
extern Vec802C3274 gGroundContactPos;

static inline void rotate802C3274(Vec802C3274 *out, Vec802C3274 *v, Mtx802C3274 *m)
{
    f32 x = v->x;
    f32 y = v->y;
    f32 z = v->z;

    out->x = x * m->r[0].x + y * m->r[0].y + z * m->r[0].z;
    out->y = x * m->r[1].x + y * m->r[1].y + z * m->r[1].z;
    out->z = x * m->r[2].x + y * m->r[2].y + z * m->r[2].z;
}

void update_camera_ground_contact(void)
{
    Vec802C3274 normal;
    Vec802C3274 start;
    Vec802C3274 end;
    Plane802C3274 *plane;
    Face802C3274 *face;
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
        if (D_8004541C == 0) {
            if (gCamera.velocity <= -3.0f) {
                start = gCamera.position;
                end = gCamera.position;
                end.y -= 120.00001f;
                trace_line_mode3(&start, &end, 1.0f);
                if (gTraceResult == 0) {
                    gCameraMotion.state->unk410 = 0;
                    gCameraMotion.state->unk40C = 0;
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
                    gCameraMotion.state->unk40C = 0;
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
                if (gContacts.hits[i].model == (Model802C3274 *)-1) {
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
                            rotate802C3274(&normal, (Vec802C3274 *)plane, &gContacts.hits[i].object->mtx);
                            if (normal.y < -0.8f) {
                                gGroundContactTicks = 0;
                                gGroundContactState = 0;
                                return;
                            }
                        } else {
                            gActiveModel = gContacts.hits[i].model;
                            plane = &gActiveModel->planes[face->plane];
                            if (plane != NULL) {
                                rotate802C3274(&normal, (Vec802C3274 *)plane, &gContacts.hits[i].object->mtx);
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
            gGroundContactTicks += D_80052770[1];
            if (gGroundContactTicks >= 16 && gGroundContactState < 2) {
                start_motion(&gCamera, &gCameraMotion, 0x6B, 0xA, 0x4B, 2);
                gGroundContactTicks = 0;
            }
        }
    }
}
