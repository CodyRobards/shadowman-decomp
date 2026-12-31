extern void end_effect_render_mode(void);
extern void emit_pending_effect_mode_commands(void);
extern void spawn_particle_burst(void);
extern void update_particle_burst(void);
extern void update_trail_set(void);
extern void spawn_particles_at_camera_motion_points(void);
typedef struct Obj96D8C Obj96D8C;
typedef struct {
    void (*update)(Obj96D8C *);
    void (*draw)(Obj96D8C *);
} Type96D8C;
struct Obj96D8C {
    u8 pad0[0x3C];
    Obj96D8C *next;
    u8 pad40[8];
    Type96D8C *type;
    u8 pad4C[4];
    f32 unk50;
    s32 unk54;
    u8 pad58[0x18];
    s16 level;
};
extern s32 gActiveModelId;
extern Type96D8C gCollectParticleType, gSwirlParticleType, D_80036C10, D_80036C20, gCenterFlashParticleType, D_80036D48, D_80036D50, D_80036D58;
extern s32 gActiveObjectIds[];
extern s32 D_80075F50;
extern s32 D_8007BADC;
extern Obj96D8C *gActiveParticles;
extern u8 gEffectState[];

/**
 * Updates trail/camera-motion particles and walks the active particle list: updates each particle
 * whose level matches the active model (level -1 = all; two types also accept the extra-levels list
 * gActiveObjectIds) unless effects are frozen, draws it regardless, then spawns/updates bursts.
 */
void update_and_draw_particles(void) {
    Obj96D8C *obj;
    Obj96D8C *next;
    s32 levelIdx;
    s32 inCurrentLevel;

    update_trail_set();
    emit_pending_effect_mode_commands();
    D_8007BADC = 0;
    if (D_80075F50 & 0x800) {
        spawn_particles_at_camera_motion_points();
    }
    for (obj = gActiveParticles; obj != NULL; obj = next) {
        next = obj->next;
        inCurrentLevel = 1;
        if (obj->type != NULL) {
            if (obj->level != -1 && obj->level != gActiveModelId) {
                inCurrentLevel = 0;
                if (obj->type == &D_80036C10 || obj->type == &gCenterFlashParticleType) {
                    for (levelIdx = 0; gActiveObjectIds[levelIdx] != -1; levelIdx++) {
                        if (gActiveObjectIds[levelIdx] == obj->level) {
                            inCurrentLevel = 1;
                            break;
                        }
                    }
                }
            }
            if (inCurrentLevel == 1 && gEffectState[0x23] == 0) {
                if (gEffectState[0x20] == 1) {
                    if (obj->type == &gCollectParticleType || obj->type == &gSwirlParticleType || obj->type == &D_80036C20 ||
                        obj->type == &D_80036C10 || obj->type == &D_80036D50 || obj->type == &D_80036D48 ||
                        obj->type == &D_80036D58) {
                        obj->type->update(obj);
                    }
                } else {
                    obj->type->update(obj);
                }
            } else if (obj->unk50 != -1.0f) {
                obj->unk54 = 0;
            }
            obj->type->draw(obj);
        }
    }
    spawn_particle_burst();
    update_particle_burst();
    end_effect_render_mode();
}
