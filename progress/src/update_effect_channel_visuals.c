typedef struct { f32 x, y, z; } Vec3;
typedef struct { Vec3 p; f32 w; } Mark;
typedef struct { f32 f6C; f32 f70; f32 f74; f32 f78; } Ent;
typedef struct {
    u8 pad0[9];
    u8 unk9;
    u8 padA[0xA];
    f32 unk14;
    u8 pad18[8];
    u8 unk20;
    u8 pad21[2];
    u8 unk23;
    u8 pad24[8];
    u8 unk2C[4];
    s32 unk30[2];
    void *unk38[2];
    f32 unk40[2];
    u8 unk48[4];
    u8 pad4C[0x20];
    Ent e[2];
} S7DB78;
typedef struct { u8 pad0[4]; s32 unk4; u8 pad8[8]; } S2DBD0;
typedef struct { u8 pad0[0x54]; f32 unk54; u8 pad58[0x1B]; s8 unk73; } Obj38;
typedef struct { u8 pad0[0x18]; f32 r[3]; u8 pad24[0x18]; f32 m[0x30 / 4]; } Cam;
typedef struct {
    u8 pad0[0x18];
    f32 rx, ry, rz;
    Vec3 pos;
    f32 scale;
    f32 mtx[12];
    void *unk64;
    s32 unk68;
    s32 unk6C;
    u8 unk70;
    u8 pad71[0xF];
    s32 unk80;
    u8 pad84[0xC];
} Model;

extern S2DBD0 gActorSlots[];
extern S7DB78 gEffectState;
extern u8 gSlotAimEffectSpawned[];
extern s32 D_80075500[];
extern u8 gCameraPos[];
extern u8 gCameraMotion[];
extern s32 D_80072BC8;
extern s32 D_80072BCC;
extern s32 gOverlayEffectAngle;
extern u32 gMarkCount;
extern Vec3 gAimEffectAnchor0;
extern Vec3 gAimEffectAnchor1;
extern Mark gMarks[2][30];
extern u8 D_80030F90[];
extern u8 D_80030F9C[];
extern u8 *gView;
extern s32 gLoadedObject;
extern s32 gCameraPitch;
extern s32 gUnderwater;
extern u8 D_80031211;
extern s32 gNextLevelId;
extern s32 gCameraSnapFrames;
extern u8 gCamera[];
extern s16 D_216C56;

void *spawn_effect_emitter();
s32 random_next();
void set_mem();
void transform_motion_point();
f32 random_scaled(f32);
void spawn_effect(s32, void *, void *, f32, f32, s32);
void spawn_glow_particle(void *, f32, f32, s32, s32, s32);
s32 get_state_value();
void draw_mark_ribbon();
s32 call_effect_channel_handler();
s32 play_sound_at();
void draw_mirrored_effect_models();
void stop_sound();
void set_camera_mode();
void init_effect_channel();
void play_indexed_sound();
void update_swirl_mesh_colors_and_uvs(void *, f32, u8);
void stamp_per_vertex_byte();
void push_view_matrix();
void update_object_rotation_matrix();
void multiply_3x4_matrices();
void build_instance_vertex_lights();
void project_and_draw_model();
void pop_view_matrix();
s32 acquire_object();
void *get_model();
void start_screen_fade();
void spawn_center_flash_particle();
s32 screen_fade_active();
void reset_camera_mode_and_process_pending_transition();
void start_motion();
void set_slot_actor();
void request_actor_scene();

#define F32(a) (*(f32 *)(a))
#define TOU32(expr, addr) ({ f32 t_ = (expr); u32 w_; if (!(F32(addr) <= t_)) { w_ = (s32)t_; } else { w_ = (s32)(t_ - F32(addr)); w_ |= 0x80000000; } w_; })

/**
 * Runs the per-frame visuals for one of the two effect channels (slot 0/1), dispatching on the
 * channel's current effect kind: spawning emitters/particles, recording aim marks, mirrored-model and
 * underwater effects, and the swirl-screen transition that fades to the next scene. Advances the
 * channel's elapsed timer unless its hold flag is set.
 */
void update_effect_channel_visuals(s32 arg0) {
    Vec3 v18;
    Vec3 v28;
    Vec3 v38;
    Vec3 v48;
    Vec3 v58;
    Vec3 v68;
    Model model;
    f32 mtx[12];
    u32 color;

    switch (gActorSlots[arg0].unk4) {
    case 11:
        if (gEffectState.unk48[arg0] == 0 && gEffectState.unk38[arg0] == NULL) {
            gEffectState.unk38[arg0] = spawn_effect_emitter(arg0);
        } else if (gEffectState.unk48[arg0] == 1 && gEffectState.unk40[arg0] == 0.0f) {
            Obj38 *p = gEffectState.unk38[arg0];
            if (p != NULL && p->unk73 == 0) {
                if (gSlotAimEffectSpawned[arg0] == 0) {
                    p->unk54 = 1.0f;
                } else {
                    p->unk54 = 200.0f;
                }
                p->unk73 = 1;
                gSlotAimEffectSpawned[arg0] = 0;
            }
        }
        break;
    case 30:
        if (gEffectState.unk48[arg0] != 1) {
            break;
        }
        if (random_next() % 10 >= 8) {
            f32 a;
            set_mem(&v28, 0, 0xC);
            switch (arg0) {
            case 0:
                transform_motion_point(gCameraMotion, D_80072BC8, &v28, &v38);
                break;
            case 1:
                transform_motion_point(gCameraMotion, D_80072BCC, &v28, &v38);
                break;
            }
            v18.x = v18.z = 0.0f;
            v18.y = random_scaled(0.5f) + 0.05f;
            a = random_scaled(3.5f) + 5.0f;
            spawn_effect(0xD, &v38, &v18, a, random_scaled(0.3f) + 0.05f, 3);
        }
        if (gOverlayEffectAngle & 3) {
            break;
        }
        set_mem(&v48, 0, 0xC);
        switch (arg0) {
        case 0:
            transform_motion_point(gCameraMotion, D_80072BC8, &v48, &v58);
            break;
        case 1:
            transform_motion_point(gCameraMotion, D_80072BCC, &v48, &v58);
            break;
        }
        spawn_glow_particle(&v58, 2.0f, 300.0f, 0xFF, 0xFF, 0xFF);
        break;
    case 18:
        if (get_state_value(5) == 0) {
            break;
        }
        if (gEffectState.unk48[arg0] == 1) {
            set_mem(&v68, 0, 0xC);
            if (gMarkCount < 29) {
                switch (arg0) {
                case 0:
                    v28 = gAimEffectAnchor0;
                    transform_motion_point(gCameraMotion, 9, &v28, &v38);
                    v28 = gAimEffectAnchor0;
                    v28.z -= 30.0f;
                    transform_motion_point(gCameraMotion, 9, &v28, &v48);
                    break;
                case 1:
                    v28 = gAimEffectAnchor1;
                    transform_motion_point(gCameraMotion, 0xD, &v28, &v38);
                    v28 = gAimEffectAnchor1;
                    v28.z -= 30.0f;
                    transform_motion_point(gCameraMotion, 0xD, &v28, &v48);
                    break;
                }
                gMarks[0][gMarkCount].p = v38;
                gMarks[0][gMarkCount].w = 25.0f;
                gMarks[1][gMarkCount].p = v48;
                gMarks[1][gMarkCount].w = 25.0f;
                gMarkCount++;
            }
        }
        draw_mark_ribbon();
        break;
    case 10: {
        s32 r = 0;
        if (gEffectState.unk48[arg0] == 1) {
            r = call_effect_channel_handler(5, -6);
        }
        if (r == -6 || gEffectState.unk9 == 1) {
            if (D_80075500[arg0] == 0) {
                D_80075500[arg0] = play_sound_at(gCameraPos, 0x7F, D_216C56);
            }
            draw_mirrored_effect_models(arg0);
            if (gEffectState.unk48[arg0] == 1) {
                spawn_glow_particle(gCameraPos, 2.0f, gEffectState.e[arg0].f6C * 300.0f, (u32)(gEffectState.e[arg0].f6C * 250.0f) & 0xFF,
                              (u32)(gEffectState.e[arg0].f6C * 143.0f) & 0xFF, 0);
                {
                f32 f;
                if (gEffectState.e[arg0].f6C < 1.0f) {
                    gEffectState.e[arg0].f6C += gEffectState.unk14 * 0.0065f;
                    if (1.0f < gEffectState.e[arg0].f6C) {
                        gEffectState.e[arg0].f6C = 1.0f;
                    }
                } else {
                    gEffectState.e[arg0].f6C = 1.0f;
                }
                }
            } else {
                gEffectState.e[arg0].f6C -= gEffectState.e[arg0].f6C * 0.15f;
            }
            if (0.0f < gEffectState.e[arg0].f78) {
                gEffectState.e[arg0].f78 -= gEffectState.e[arg0].f78 * 0.05f;
            } else {
                gEffectState.e[arg0].f78 = 0.0f;
            }
            gEffectState.e[arg0].f70 += gEffectState.e[arg0].f6C * (gEffectState.unk14 * 0.5f);
        } else {
            if (D_80075500[arg0] != 0) {
                stop_sound(D_80075500[arg0]);
                D_80075500[arg0] = 0;
            }
            gEffectState.e[arg0].f6C -= gEffectState.e[arg0].f6C * 0.25f;
            draw_mirrored_effect_models(arg0);
        }
        break;
    }
    case 2:
        if (gEffectState.unk48[arg0] == 1) {
            u32 i;
            switch (arg0) {
            case 0:
                transform_motion_point(gCameraMotion, D_80072BC8, D_80030F90, &v28);
                break;
            case 1:
                transform_motion_point(gCameraMotion, D_80072BCC, D_80030F9C, &v28);
                break;
            }
            for (i = 0; (f32)i < gEffectState.e[arg0].f6C * 0.125f; i++) {
                f32 a;
                v18.x = v18.z = 0.0f;
                v18.y = random_scaled(0.5f) + 0.05f;
                a = gEffectState.e[arg0].f6C * 0.041666668f + random_scaled(0.2f);
                spawn_effect(0x2C, &v28, &v18, a, random_scaled(0.5f) + 0.08f, 1);
            }
            if (gEffectState.e[arg0].f6C < 48.0f) {
                gEffectState.e[arg0].f6C += gEffectState.unk14 * 0.15f;
            } else {
                gEffectState.e[arg0].f6C = 48.0f;
            }
        } else {
            gEffectState.e[arg0].f6C -= gEffectState.unk14 * 0.5f;
            if (gEffectState.e[arg0].f6C < 0.0f) {
                gEffectState.e[arg0].f6C = 0.0f;
            }
        }
        break;
    case 29:
        if (gEffectState.unk48[arg0] == 1) {
            gEffectState.unk20 = 1;
            gEffectState.unk23 = 1;
            set_camera_mode(2);
            gEffectState.e[arg0].f74 = 0.0f;
            gEffectState.e[arg0].f78 = 0.0f;
            init_effect_channel(arg0, 2);
            gCameraPitch = 0;
            gUnderwater = 0;
            play_indexed_sound(gView + 0x60, 8);
            D_80031211 = 1;
            break;
        }
        if (gEffectState.unk48[arg0] != 2) {
            break;
        }
        set_mem(mtx, 0, 0x30);
        {
            u32 c = gEffectState.e[arg0].f6C;
            color = c;
        }
        if (gEffectState.e[arg0].f78 < 2.0f) {
            model.pos = *(Vec3 *)gView;
            model.rx = 90.0f - ((Cam *)gView)->r[0];
            model.ry = -((Cam *)gView)->r[1];
            model.rz = -((Cam *)gView)->r[2];
            model.scale = 1.0f;
            model.unk68 = 0;
            model.unk6C = 0;
            model.unk70 = 0xFF;
            mtx[0] = 1.0f;
            mtx[4] = 1.0f;
            mtx[8] = 1.0f;
            model.unk80 = acquire_object(0x13);
            model.unk64 = get_model(0xA, 0);
            update_swirl_mesh_colors_and_uvs(&model, (f32)gOverlayEffectAngle, ((u8 *)&color)[3]);
            stamp_per_vertex_byte(&model, 0);
            push_view_matrix(gView + 0x3C);
            update_object_rotation_matrix(&model);
            multiply_3x4_matrices(model.mtx, mtx, model.mtx);
            multiply_3x4_matrices(gView + 0x3C, model.mtx, gView + 0x3C);
            build_instance_vertex_lights(&model);
            gLoadedObject = model.unk80;
            project_and_draw_model(&model, 1);
            pop_view_matrix(gView + 0x3C);
            mtx[0] = 1.4f;
            mtx[4] = 1.4f;
            mtx[8] = 1.4f;
            update_swirl_mesh_colors_and_uvs(&model, (f32)gOverlayEffectAngle + 100.0f, ((u8 *)&color)[3]);
            stamp_per_vertex_byte(&model, 0);
            push_view_matrix(gView + 0x3C);
            update_object_rotation_matrix(&model);
            multiply_3x4_matrices(model.mtx, mtx, model.mtx);
            multiply_3x4_matrices(gView + 0x3C, model.mtx, gView + 0x3C);
            build_instance_vertex_lights(&model);
            gLoadedObject = model.unk80;
            project_and_draw_model(&model, 1);
            pop_view_matrix(gView + 0x3C);
            mtx[0] = 1.2f;
            mtx[4] = 1.2f;
            mtx[8] = 1.2f;
            update_swirl_mesh_colors_and_uvs(&model, (f32)gOverlayEffectAngle + 100.0f, ((u8 *)&color)[3]);
            model.unk80 = acquire_object(7);
            stamp_per_vertex_byte(&model, 2);
            push_view_matrix(gView + 0x3C);
            update_object_rotation_matrix(&model);
            multiply_3x4_matrices(model.mtx, mtx, model.mtx);
            multiply_3x4_matrices(gView + 0x3C, model.mtx, gView + 0x3C);
            build_instance_vertex_lights(&model);
            gLoadedObject = model.unk80;
            project_and_draw_model(&model, 1);
            pop_view_matrix(gView + 0x3C);
            if (gEffectState.e[arg0].f6C < 255.0f) {
                gEffectState.e[arg0].f6C += 0.8f;
            } else {
                gEffectState.e[arg0].f6C = 255.0f;
            }
            if (gEffectState.e[arg0].f70 < 255.0f) {
                gEffectState.e[arg0].f70 += 0.15f;
            } else {
                gEffectState.e[arg0].f70 = 255.0f;
            }
        }
        gEffectState.e[arg0].f74 += gEffectState.unk14 * 0.5f;
        if (200.0f < gEffectState.e[arg0].f74 && gEffectState.e[arg0].f78 == 0.0f) {
            start_screen_fade(4, 0x32, 0, 0, 0);
            gEffectState.e[arg0].f78 = 1.0f;
            spawn_center_flash_particle();
        }
        if (gEffectState.e[arg0].f78 == 1.0f) {
            if (!(screen_fade_active() & 0xFF)) {
                reset_camera_mode_and_process_pending_transition();
                if (gNextLevelId == -1) {
                    start_screen_fade(5, 0x32, 0, 0, 0);
                    gEffectState.unk23 = 0;
                    gEffectState.unk20 = 0;
                    start_motion(gCamera, gCameraMotion, 1, 0xA, 0, 2);
                    set_slot_actor(-1, 1);
                    request_actor_scene(-1, 1, 0);
                    D_80031211 = 0;
                    gCameraSnapFrames = 5;
                } else {
                    D_80031211 = 1;
                    gEffectState.unk23 = 1;
                }
            }
        }
        init_effect_channel(arg0, 2);
        break;
    }
    if (!(gEffectState.unk2C[arg0] & 1)) {
        gEffectState.unk40[arg0] += gEffectState.unk14;
    }
}
