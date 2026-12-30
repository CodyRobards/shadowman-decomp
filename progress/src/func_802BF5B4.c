typedef struct { f32 x, y, z; } V_802BF5B4;
typedef struct { u8 pad0[0x24]; V_802BF5B4 pos; u8 pad30[0x10]; } M_802BF5B4;
typedef struct { u8 pad0[4]; s16 unk4; u8 pad6[0x3A]; M_802BF5B4 *unk40; } G_802BF5B4;
typedef struct { u8 pad0[0x24]; V_802BF5B4 unk24; u8 pad30[0x50]; s32 unk80; } O_802BF5B4;
typedef struct { u8 pad0[8]; O_802BF5B4 *unk8; } A_802BF5B4;
extern s32 gLoadedObject;
extern f32 gTransitionRadiusSq;
extern s16 D_80045624[];
extern u8 *gView;
extern s32 D_80072C18;
extern s32 gUpdateFlags;
extern s32 gAltViewActive;
extern G_802BF5B4 gCameraMotion;
extern u8 D_8007BDF8;
extern s32 D_8007BE14;
extern V_802BF5B4 D_8007BE38;
extern V_802BF5B4 gTransitionCenter;
void project_and_draw_model(void *, s32);
s32 func_8022C730(s16, s32, s32);
void push_view_matrix(void *);
void pop_view_matrix(void *);
void multiply_3x4_matrices(void *, void *, void *);
volatile unsigned int advance_object_animation(void *arg0);
void func_8023B094(void *);
s32 get_state_value(s32);

void func_802BF5B4(A_802BF5B4 *arg0) {
    u8 sp10[0x130];
    O_802BF5B4 *obj;
    M_802BF5B4 *m;
    f32 dx, dy, dz;
    s32 n;

    if (gUpdateFlags & 2) {
        if (gCameraMotion.unk4 != 0xB0 && D_8007BDF8 != 0 && gAltViewActive == 0) {
            obj = arg0->unk8;
            if (gTransitionRadiusSq > 0.0f) {
                m = (M_802BF5B4 *)((D_80072C18 << 6) + (s32)gCameraMotion.unk40);
                dx = m->pos.x - gTransitionCenter.x;
                dy = m->pos.y - gTransitionCenter.y;
                dz = m->pos.z - gTransitionCenter.z;
                if (dx * dx + dy * dy + dz * dz < gTransitionRadiusSq) {
                    return;
                }
            }
            obj->unk24 = D_8007BE38;
            push_view_matrix(gView + 0x3C);
            advance_object_animation(obj);
            func_8023B094(obj);
            multiply_3x4_matrices(&gCameraMotion.unk40[D_80072C18], (u8 *)obj + 0x34, sp10);
            multiply_3x4_matrices(gView + 0x3C, sp10, gView + 0x3C);
            gLoadedObject = obj->unk80;
            project_and_draw_model(obj, 1);
            pop_view_matrix(gView + 0x3C);
            n = get_state_value(3) / 1000;
            if (n != D_8007BE14) {
                obj->unk80 = func_8022C730(D_80045624[n], obj->unk80, 0);
                D_8007BE14 = n;
            }
        }
    }
}

