typedef struct { f32 x, y, z, w; } Vt;
typedef struct { u8 pad0[0x1C]; Vt *verts; } Mdl;
typedef struct { u8 pad0[0x34]; f32 m[3][3]; u8 pad58[0x30]; s32 unk88; } Obj;
typedef struct { u8 pad0[8]; u16 idx; } Pt;
typedef struct { Mdl *mdl; Obj *obj; Pt *pt; } Ent;
struct S_D_80044EB0 { u8 pad0[0x16]; s16 unk16; u8 pad18[4]; Ent ent[5]; };
typedef struct { f32 x, y, z; } Vec3;
extern S_D_80044EB0 gContacts;
extern Mdl *gActiveModel;
extern s16 gCameraMotionCounter;
void update_camera_velocity_motion(void);

static inline void applyMat(Vec3 *out, Vt *in, f32 (*m)[3]) {
    f32 x = in->x, y = in->y, z = in->z;
    out->x = x * m[0][0] + y * m[0][1] + z * m[0][2];
    out->y = x * m[1][0] + y * m[1][1] + z * m[1][2];
    out->z = x * m[2][0] + y * m[2][1] + z * m[2][2];
}

/**
 * Checks the camera contact entries for a vertex below the camera. For each
 * of the first five gContacts entries with a model, point and object, the
 * vertex Y is taken directly when the object's flag at +0x88 is zero, or
 * transformed by the object's 3x3 matrix otherwise; a Y below -0.8 sets
 * gActiveModel and calls update_camera_velocity_motion, then stops. The
 * same update also runs up front when contacts are flagged (unk16 nonzero)
 * and the camera-motion field gCameraMotionCounter is at least 0x29.
 */
void check_contact_vertices_for_camera_motion(void) {
    S_D_80044EB0 *contacts = &gContacts;
    Vec3 transformed;
    f32 vertexY;
    s32 entryIndex;
    Mdl *model;
    Pt *point;
    Obj *object;
    Vt *vertex;

    if (contacts->unk16 != 0 && gCameraMotionCounter >= 0x29) {
        update_camera_velocity_motion();
    }
    entryIndex = 0;
    for (; entryIndex < 5; entryIndex++) {
        model = contacts->ent[entryIndex].mdl;
        if (model == (Mdl *)-1) {
            break;
        }
        point = contacts->ent[entryIndex].pt;
        if (point == NULL) {
            continue;
        }
        object = contacts->ent[entryIndex].obj;
        if (object == NULL) {
            continue;
        }
        if (object->unk88 == 0) { { Vt *vp = model->verts + point->idx; vertexY = vp->y; } gActiveModel = model; if (vertexY < -0.8f) { update_camera_velocity_motion(); break; } } else {
            vertex = &model->verts[point->idx];
            gActiveModel = model;
            if (vertex == NULL) {
                continue;
            }
            applyMat(&transformed, vertex, contacts->ent[entryIndex].obj->m);
            if (transformed.y < -0.8f) { update_camera_velocity_motion(); break; }
        }
    }
}
