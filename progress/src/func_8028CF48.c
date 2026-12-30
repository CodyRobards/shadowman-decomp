void transformVector(f32, f32, f32, f32 *, void *);
double fabs(double);
typedef struct { u8 pad0[0xC]; f32 x, y, z; u8 pad18[0xC]; f32 vx, vy, vz; u8 pad30[4]; u8 mtx[0x24]; } O28CF48;
typedef struct { u8 pad0[0x74]; f32 unk74; u8 pad78[0x26]; s16 unk9E; u8 padA0[0x10]; f32 unkB0; f32 unkB4; } P28CF48;
void update_object_rotation_matrix(O28CF48 *);
extern O28CF48 *gBody;
extern P28CF48 *gActor;
extern s32 D_80052770[];

void func_8028CF48(void)
{
    f32 dir[3];
    f32 x, y, z;
    f32 sx, sy, sz;
    f32 side;
    f32 speed;
    f32 i;
    f32 k;

    x = gBody->x;
    y = gBody->y;
    z = gBody->z;
    update_object_rotation_matrix(gBody);
    side = 0.0f;
    speed = gActor->unkB0;
    {
        f32 t = gActor->unkB4;
        if (!(fabs(gBody->vy - gActor->unk74) < 100.0)) {
            side = t;
            if (gActor->unk74 < gBody->vy) {
                side = -side;
            }
        }
    }
    if (gActor->unk9E == 4) {
        speed = gActor->unkB0 * 0.1f;
    }
    transformVector(0.0f, side, speed, dir, gBody->mtx);
    sx = 0.0f; sy = 0.0f; sz = 0.0f;
    k = 0.93f;
    x += dir[0]; y += dir[1]; z += dir[2];
    for (i = 0.0f; i < D_80052770[1]; i += 1.0f) { x += dir[0]; x *= k; sx += x; y += dir[1]; z += dir[2]; z *= k; y *= k; sy += y; sz += z; }
    gBody->x = x;
    gBody->y = y;
    gBody->z = z;
    gBody->vx += sx;
    gBody->vy += sy;
    gBody->vz += sz;
}

