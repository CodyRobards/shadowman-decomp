typedef struct { f32 x, y, z; } VecBDA0;
typedef struct {
    u8 pad00[0x24];
    VecBDA0 pos;
    u8 pad30[4];
    f32 mtx[9];
} ObjBDA0;
typedef struct {
    u8 pad00[0x40];
    u8 type;
    u8 pad41[7];
    s32 flags;
    u8 pad4C[0x44];
    u16 unk90;
} StateBDA0;
typedef struct {
    u8 pad00[0x38];
    f32 height;
    u8 radius;
    u8 pad3D[0x2F];
} InfoBDA0;
void transformVector(f32, f32, f32, VecBDA0 *, f32 *);
s32 traceLineOfSight(VecBDA0 *, VecBDA0 *, f32, s32);
extern InfoBDA0 gWeaponInfo[];
extern s32 gTraceActive;
extern ObjBDA0 *gBody;
extern s32 gTraceResult;
extern StateBDA0 *gActor;
extern VecBDA0 D_8007B220;

void func_8028BDA0(void) {
    VecBDA0 start;
    VecBDA0 end;
    f32 radius;

    if (gActor->unk90 != 0) {
        start.x = gBody->pos.x;
        start.z = gBody->pos.z;
        start.y = gBody->pos.y + gWeaponInfo[gActor->type].height;
        radius = gWeaponInfo[gActor->type].radius;
        transformVector(0.0f, 0.0f, radius, &end, gBody->mtx);
        end.x += start.x;
        end.y += start.y;
        end.z += start.z;
        gTraceActive = 1;
        traceLineOfSight(&start, &end, radius, 3);
        gTraceActive = 0;
        if (gTraceResult == 1 || (gActor->flags & 8)) {
            gBody->pos = D_8007B220;
        }
    }
}

