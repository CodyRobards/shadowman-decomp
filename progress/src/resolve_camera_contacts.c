typedef struct { f32 x, y, z; } Vec3f;
typedef struct { f32 x, y, z, d; } Plane;
typedef struct { u8 pad0[0x24]; Vec3f pos; u8 pad30[4]; f32 rot[9]; } Body;
typedef struct { s32 unk0; Vec3f pos; f32 radius; u8 pad14[0x44]; } Sphere;
typedef struct { void *active; u8 pad4[0x10]; u16 flags; s16 touched; u8 pad18[0x40]; } Collider;
typedef struct { u8 pad0[0x2C]; Collider *entries; } ColliderSet;
typedef struct Actor Actor;
typedef struct { u8 pad0[0x24]; void (*touch)(Actor *, s32); } ActorClass;
struct Actor { u8 pad0[0xC]; ActorClass *cls; };
typedef struct { u8 pad0[0x1C]; Plane *planes; } Model;
typedef struct {
    u8 pad0[0x34];
    f32 rot[9];
    Vec3f pos;
    Model *model;
    u8 pad68[0x16];
    u16 flags;
    u8 pad80[8];
    Actor *actor;
} Object;
typedef struct { u8 unk0; u8 type; u8 pad2[6]; u16 plane; } Face;
typedef struct { Model *model; Object *object; Face *face; } Candidate;
typedef struct { u8 pad0[4]; u16 flags; u8 pad6[0x32]; } Surface;
typedef struct { u8 pad0[4]; s16 index; u8 pad6[0x2A]; Surface *surfaces; } World;

void transform_vec3(Vec3f *, Vec3f *, f32 *);
void transformVector(f32, f32, f32, Vec3f *, f32 *);
s32 point_in_face_polygon(f32, f32, f32, Face *);
extern void D_247600(Actor *, s32);
extern Sphere gContacts[];
extern ColliderSet gCameraSweep;
extern Vec3f gLevelOrigin;
extern f32 gPlaneNormalY;
extern Candidate gContactEntries[];
extern s32 gContactEntryCount;
extern Model *gActiveModel;
extern World gCameraMotion;
extern Body gCamera;
extern s32 D_8007BE5C;
extern Plane *gCurrentContactPlane;
extern Vec3f gExternalMotion;

#define DOT(out, v, p) (*(out) = (v).x * (p)->x + (v).y * (p)->y + (v).z * (p)->z + (p)->d)

/**
 * Transforms the camera's 15 sweep spheres into world space and tests each against nearby level or
 * actor faces for penetration. On a hit inside the face it marks the sweep slot touched, optionally
 * calls the actor's touch handler, and adds a push-back along the plane normal to the camera's
 * external motion.
 */
void resolve_camera_contacts(s32 arg0, s32 arg1) {
    Vec3f pos[15];
    u16 flags[15];
    Vec3f local;
    Vec3f hit;
    Vec3f push;
    Vec3f move;
    f32 side[1];
    f32 *m; ActorClass *cls;
    void (*touch)(Actor *, s32);
    s32 n;
    s32 sphere;
    Object *obj;
    Plane *plane;
    f32 dist;

    for (sphere = 0; sphere < 15; sphere++) {
        if (gCameraSweep.entries[sphere].active != NULL) {
            transformVector(gContacts[sphere].pos.x, gContacts[sphere].pos.y, gContacts[sphere].pos.z, &pos[sphere], gCamera.rot);
            pos[sphere].x += gCamera.pos.x;
            pos[sphere].y += gCamera.pos.y;
            pos[sphere].z += gCamera.pos.z;
            flags[sphere] = gCameraSweep.entries[sphere].flags;
        } else {
            flags[sphere] = 0;
        }
    }
    for (n = 0; n < gContactEntryCount; n++) {
        obj = gContactEntries[n].object;
        for (sphere = 0; sphere < 15; sphere++) {
            if (flags[sphere] == 0) {
                continue;
            }
            if (obj->actor == NULL) {
                if (flags[sphere] & 0x20) {
                    continue;
                }
                gActiveModel = gContactEntries[n].model;
                local.x = pos[sphere].x - gLevelOrigin.x;
                local.y = pos[sphere].y - gLevelOrigin.y;
                local.z = pos[sphere].z - gLevelOrigin.z;
            } else {
                cls = obj->actor->cls;
                if (cls->touch == NULL && !(obj->flags & 0x800)) {
                    continue;
                }
                if ((flags[sphere] & 0x20) && cls->touch != D_247600) {
                    continue;
                }
                gActiveModel = obj->model;
                local.x = pos[sphere].x - gContactEntries[n].object->pos.x;
                local.y = pos[sphere].y - gContactEntries[n].object->pos.y;
                local.z = pos[sphere].z - gContactEntries[n].object->pos.z;
                transform_vec3(&local, &local, obj->rot);
            }
            plane = &gActiveModel->planes[gContactEntries[n].face->plane];
            if (!(flags[sphere] & 1)) {
                if (obj->actor != NULL) {
                    gPlaneNormalY = -plane->y * obj->rot[4];
                } else {
                    gPlaneNormalY = -plane->y;
                }
                if ((flags[sphere] & 4) && 0.7f < gPlaneNormalY) {
                    continue;
                }
            }
            if ((gCameraMotion.surfaces[gCameraMotion.index].flags & 0x40) && sphere != 0 && sphere != 5) {
                continue;
            }
            if ((flags[sphere] & 0x10) && !(gContactEntries[n].face->type & 0x22)) {
                continue;
            }
            dist = local.x * plane->x + local.y * plane->y + local.z * plane->z + plane->d;
            dist = __builtin_fabsf(dist);
            if (dist + 2.0f < gContacts[sphere].radius) {
                hit.x = local.x + dist * plane->x;
                hit.y = local.y + dist * plane->y;
                hit.z = local.z + dist * plane->z;
                if (point_in_face_polygon(hit.x, hit.y, hit.z, gContactEntries[n].face)) {
                    DOT(side, local, plane);
                    if (side[0] < 0.0f) {
                        if (obj->actor == NULL) {
                            gCameraSweep.entries[sphere].touched = 1;
                            dist = (gContacts[sphere].radius - dist) * 0.1f;
                            push.x = -plane->x * dist;
                            push.y = -plane->y * dist;
                            push.z = -plane->z * dist;
                            gExternalMotion.x += 2.0f * push.x;
                            gExternalMotion.y += 2.0f * push.y;
                            gExternalMotion.z += 2.0f * push.z;
                        } else {
                            cls = obj->actor->cls;
                            gCurrentContactPlane = plane;
                            D_8007BE5C = sphere;
                            touch = cls->touch;
                            gCameraSweep.entries[sphere].touched = 1;
                            if (touch != NULL) {
                                touch(obj->actor, 0);
                            }
                            dist = (gContacts[sphere].radius - dist) * 0.1f;
                            push.x = -plane->x * dist;
                            push.y = -plane->y * dist;
                            push.z = -plane->z * dist;
                            m = obj->rot;
                            move.x = push.x * m[0] + push.y * m[1] + push.z * m[2];
                            move.y = push.x * m[3] + push.y * m[4] + push.z * m[5];
                            move.z = push.x * m[6] + push.y * m[7] + push.z * m[8];
                            gExternalMotion.x += move.x * 5.0f;
                            gExternalMotion.y += move.y * 5.0f;
                            gExternalMotion.z += move.z * 5.0f;
                        }
                    }
                }
            }
        }
    }
}
