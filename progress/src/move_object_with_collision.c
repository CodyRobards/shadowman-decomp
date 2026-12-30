typedef struct { s32 x, y, z; } Words802972BC;
typedef struct { f32 x, y, z; } Vec802972BC;
typedef struct { Vec802972BC pos; u8 padC[0xC]; Vec802972BC vel; u8 pad24[0x24]; void *unk48; } Obj802972BC;
typedef struct { u8 pad0[0x14]; f32 unk14; } Glob802972BC;
extern s32 gTraceResult;
extern u8 D_80036C90[];
extern Glob802972BC gEffectState;
void trace_collision(Vec802972BC *, Vec802972BC *, f32);
void func_80296F90(Obj802972BC *, s32);

void move_object_with_collision(Obj802972BC *arg0) {
    Vec802972BC start;
    Vec802972BC end;

    end = arg0->pos;
    start = end;
    end.x += arg0->vel.x * gEffectState.unk14;
    end.y += arg0->vel.y * gEffectState.unk14;
    end.z += arg0->vel.z * gEffectState.unk14;
    trace_collision(&start, &end, 1.0f);
    if (gTraceResult == 1) {
        if (arg0->unk48 == D_80036C90) {
            func_80296F90(arg0, 0);
        }
    } else {
        arg0->pos.x += arg0->vel.x * gEffectState.unk14;
    }
    arg0->pos.y += arg0->vel.y * gEffectState.unk14;
    arg0->pos.z += arg0->vel.z * gEffectState.unk14;
}

