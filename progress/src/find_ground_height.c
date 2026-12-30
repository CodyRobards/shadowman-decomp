typedef struct { f32 x, y, z; } V738C8;
typedef struct { char pad0[0x3E]; u8 unk3E; char pad3F; u8 unk40; char pad41[7]; s32 unk48; char pad4C[0x40]; f32 unk8C; } P738C8;
typedef struct { f32 a, b, c, d; } E738C8;
typedef struct { char pad0[0x1C]; E738C8 *unk1C; } M738C8;
typedef struct { char pad0[8]; u16 unk8; } T738C8;
typedef struct { char pad0[0x78]; s32 type; f32 dist; f32 pos[3]; M738C8 *unk8C; T738C8 *unk90; s32 unk94; s32 unk98; } C738C8;
typedef struct { char pad0[0x30]; f32 unk30; char pad34[0x38]; } K738C8;
typedef struct { char pad0[0x28]; f32 unk28; } Q738C8;
void normalizeVec(f32 *);
void run_trace_sweep_with_mode(f32 *, f32 *, s32, s32);
extern K738C8 gWeaponInfo[];
extern Q738C8 *gBody;
extern C738C8 gSweepState;
extern f32 gStepHeight;
extern P738C8 *gActor;

f32 find_ground_height(V738C8 pos, f32 dx, f32 dz)
{
    f32 start[3];
    f32 end[3];
    C738C8 *c;

    start[0] = dx;
    start[1] = 0.0f;
    start[2] = dz;
    normalizeVec(start);
    start[0] *= gActor->unk3E;
    start[2] *= gActor->unk3E;
    start[0] += pos.x;
    start[1] += pos.y + gStepHeight;
    start[2] += pos.z;
    end[0] = start[0];
    end[1] = pos.y - *(f32 *)0x21412C;
    end[2] = start[2];
    if (gActor->unk48 & 0x40000) {
        run_trace_sweep_with_mode(start, end, 0x40A00000, 7);
    } else {
        run_trace_sweep_with_mode(start, end, 0x40A00000, 3);
    }
    gActor->unk8C = *(f32 *)0x214130;
    c = &gSweepState;
    if (c->type == 1 && c->unk98 == 0) {
        gActor->unk8C = -c->unk8C->unk1C[c->unk90->unk8].b;
        return c->pos[1] - gWeaponInfo[gActor->unk40].unk30;
    }
    return gBody->unk28 - *(f32 *)0x214134;
}

