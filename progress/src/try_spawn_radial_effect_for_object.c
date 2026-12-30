typedef struct { f32 x, y, z; } V_ADCB4;
typedef struct { u8 pad0[0x44]; s32 flags; u8 pad48[0x38]; f32 unk80; } I_ADCB4;
typedef struct { V_ADCB4 pos; u8 padC[0x60]; I_ADCB4 *info; } A_ADCB4;
typedef struct { u8 pad0[0x54]; V_ADCB4 pos; } P_ADCB4;
typedef struct { u8 pad0[0x98]; s32 owner; } Q_ADCB4;
typedef struct { u8 pad0[0xC]; Q_ADCB4 *unkC; } R_ADCB4;
f32 randomOffset(f32);
s32 traceLineOfSight(V_ADCB4 *, V_ADCB4 *, f32, s32);
R_ADCB4 *spawn_effect_at(V_ADCB4 *, V_ADCB4 *, u8 *, s32, s32, s32);
extern u8 D_00217A0C[];
extern s32 gTraceMode;
extern I_ADCB4 *gActor;
extern P_ADCB4 *gRadialBurstOrigin;
extern u32 gRadialBurstSpawnCount;

void try_spawn_radial_effect_for_object(s32 arg0, A_ADCB4 *arg1) {
    V_ADCB4 vel;
    V_ADCB4 start;
    V_ADCB4 end;
    R_ADCB4 *obj;
    f32 height;
    f32 range;

    if (gRadialBurstSpawnCount < 5) {
        gActor = arg1->info;
        if ((gActor->flags & 0x08000000) && gActor->unk80 < *(f32 *)0x2166B0) {
            height = *(f32 *)0x2166B4;
            start = gRadialBurstOrigin->pos;
            start.y += height;
            gTraceMode = 3;
            end = arg1->pos;
            if (traceLineOfSight(&start, &end, 1.0f, 3) == 0) {
                range = *(f32 *)0x2166B8;
                vel.x = randomOffset(range);
                vel.z = randomOffset(range);
                vel.y = height;
                obj = spawn_effect_at(&gRadialBurstOrigin->pos, &vel, D_00217A0C, 0, 0, 0);
                if (obj != NULL) {
                    if (obj->unkC != NULL) {
                        obj->unkC->owner = arg0;
                    }
                    gRadialBurstSpawnCount++;
                }
            }
        }
    }
}

