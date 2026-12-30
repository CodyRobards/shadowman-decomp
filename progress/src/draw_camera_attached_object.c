typedef struct { f32 x, y, z; } V_802BF5B4;
typedef struct { u8 pad0[0x24]; V_802BF5B4 pos; u8 pad30[0x10]; } M_802BF5B4;
typedef struct { u8 pad0[4]; s16 unk4; u8 pad6[0x3A]; M_802BF5B4 *unk40; } G_802BF5B4;
typedef struct { u8 pad0[0x24]; V_802BF5B4 unk24; u8 pad30[0x50]; s32 unk80; } O_802BF5B4;
typedef struct { u8 pad0[8]; O_802BF5B4 *unk8; } A_802BF5B4;
extern s32 gLoadedObject;
extern f32 gTransitionRadiusSq;
extern s16 gTextureBankByLevel[];
extern u8 *gView;
extern s32 gCameraMotionJointIndex;
extern s32 gUpdateFlags;
extern s32 gAltViewActive;
extern G_802BF5B4 gCameraMotion;
extern u8 gCameraObjectEnabled;
extern s32 gCameraObjectTextureLevel;
extern V_802BF5B4 gCameraObjectOffset;
extern V_802BF5B4 gTransitionCenter;
void project_and_draw_model(void *, s32);
s32 load_texture_bank(s16, s32, s32);
void push_view_matrix(void *);
void pop_view_matrix(void *);
void multiply_3x4_matrices(void *, void *, void *);
volatile unsigned int advance_object_animation(void *arg0);
void update_object_rotation_matrix(void *);
s32 get_state_value(s32);

/**
 * Draw callback for the camera-attached object (type 0x2E, spawned at the camera with this function as
 * its draw routine). When drawing is enabled and the camera motion is not 0xB0, it skips drawing while
 * the selected camera-motion joint frame is inside the transition radius, otherwise it places the
 * object at its camera offset, advances its animation, premultiplies the joint frame matrix into the
 * view matrix and draws it. Afterwards it reloads the object's texture bank if the level (state value
 * 3 / 1000) changed.
 */
void draw_camera_attached_object(A_802BF5B4 *arg0) {
    u8 sp10[0x130];
    O_802BF5B4 *obj;
    M_802BF5B4 *m;
    f32 dx, dy, dz;
    s32 n;

    if (gUpdateFlags & 2) {
        if (gCameraMotion.unk4 != 0xB0 && gCameraObjectEnabled != 0 && gAltViewActive == 0) {
            obj = arg0->unk8;
            if (gTransitionRadiusSq > 0.0f) {
                m = (M_802BF5B4 *)((gCameraMotionJointIndex << 6) + (s32)gCameraMotion.unk40);
                dx = m->pos.x - gTransitionCenter.x;
                dy = m->pos.y - gTransitionCenter.y;
                dz = m->pos.z - gTransitionCenter.z;
                if (dx * dx + dy * dy + dz * dz < gTransitionRadiusSq) {
                    return;
                }
            }
            obj->unk24 = gCameraObjectOffset;
            push_view_matrix(gView + 0x3C);
            advance_object_animation(obj);
            update_object_rotation_matrix(obj);
            multiply_3x4_matrices(&gCameraMotion.unk40[gCameraMotionJointIndex], (u8 *)obj + 0x34, sp10);
            multiply_3x4_matrices(gView + 0x3C, sp10, gView + 0x3C);
            gLoadedObject = obj->unk80;
            project_and_draw_model(obj, 1);
            pop_view_matrix(gView + 0x3C);
            n = get_state_value(3) / 1000;
            if (n != gCameraObjectTextureLevel) {
                obj->unk80 = load_texture_bank(gTextureBankByLevel[n], obj->unk80, 0);
                gCameraObjectTextureLevel = n;
            }
        }
    }
}

