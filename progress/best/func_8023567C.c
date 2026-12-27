typedef struct { f32 x, y, z; } SweepVec;
typedef struct {
    u8 pad00[0x24];
    SweepVec translation;
    u8 pad30[4];
    f32 matrix[3][3];
    SweepVec origin;
} SweepTransform;
typedef struct {
    u8 pad00[0x1C];
    f32 (*planes)[4];
    u8 pad20[0x1C];
    u16 flags;
} SweepMesh;
typedef struct {
    u8 pad00[8];
    u16 plane;
} SweepHit;
typedef struct {
    SweepMesh *mesh;
    SweepTransform *transform;
    SweepHit *hit;
} SweepContact;
typedef struct {
    s32 active;
    SweepVec offset;
    f32 parameter;
    u16 flags;
    s16 result;
    u16 surface, pad1A;
    SweepContact contacts[5];
} SweepProbe;
typedef struct {
    s32 unk00;
    SweepVec start, direction, motion;
    s32 count;
    SweepProbe *probes;
    f32 cosPitch, cosYaw, sinPitch, sinYaw, planeNormal;
    s16 collided;
    u16 contactId;
    SweepVec end, outDirection;
    f32 (*matrix)[3];
} Sweep;
extern Sweep D_800453D8;
extern f32 D_8005EA40, D_8005EA44, D_8005EA48, D_8005EA4C, D_8005EA50;
extern u16 D_8005EA5C;
extern SweepTransform *D_8005EA60;
extern f32 D_8005EA64, D_8005EA68, D_8005EA6C;
extern SweepContact D_8005EA80[];
extern f32 D_80061960, D_80061964, D_80061968, D_80061970, D_80061974;
extern s32 D_8006197C;
extern s32 D_80061980;
extern SweepMesh *D_80061A10;
extern void func_8023A0DC(f32, f32, f32, SweepVec *, f32 (*)[3]);
extern void func_8023A154(f32, f32, f32, SweepVec *, f32 (*)[3]);
extern s32 func_80235FD8(SweepVec *, SweepVec *, f32, s32);
extern void func_80235F38(SweepHit *);
extern void func_802CB820(void);

void func_8023567C(Sweep *sweep, f32 bounce) {
    s16 pass;
    s16 i;
    f32 sinYaw, cosYaw, cosPitch, sinPitch;
    f32 dx, dy, dz;
    f32 vx, vy, vz;
    f32 x, y, z;
    SweepProbe *probe;
    SweepVec rotated;
    SweepVec local;
    SweepVec start;
    SweepVec end;

    i = pass = 0;
    cosPitch = sinPitch = cosYaw = sinYaw = 0.0f;
    dx = sweep->motion.x;
    dy = sweep->motion.y;
    dz = sweep->motion.z;
    vx = sweep->direction.x;
    vy = sweep->direction.y;
    vz = sweep->direction.z;
    probe = sweep->probes;
    D_80061980 = -1;
    sweep->collided = 0;
    D_80061960 = sweep->start.x;
    D_80061964 = sweep->start.y;
    D_80061968 = sweep->start.z;
    sweep->planeNormal = 0.0f;
    D_8005EA64 = D_80061960 + dx;
    D_8005EA68 = D_80061964 + dy;
    D_8005EA6C = D_80061968 + dz;
    for (; i < sweep->count;) {
        i++;
        probe->result = 0;
        probe++;
    }
    do {
        x = D_8005EA64;
        y = D_8005EA68;
        z = D_8005EA6C;
        probe = sweep->probes;
        D_8006197C = -1;
        D_80061974 = *(f32 *)0x2023B0;
        for (i = 0; i < sweep->count; probe++, i++) {
            if (probe->active) {
                f32 ox = probe->offset.x;
                f32 oy = probe->offset.y;
                f32 oz = probe->offset.z;
                s32 previous = D_8006197C;

                if (ox != 0.0f || oz != 0.0f) {
                    func_8023A0DC(ox, oy, oz, &rotated, sweep->matrix);
                    ox = rotated.x;
                    oy = rotated.y;
                    oz = rotated.z;
                }
                D_8005EA5C = probe->flags;
                start.x = D_80061960 + ox;
                start.y = D_80061964 + oy;
                start.z = D_80061968 + oz;
                end.x = D_8005EA64 + ox;
                end.y = D_8005EA68 + oy;
                end.z = D_8005EA6C + oz;
                probe->result |= func_80235FD8(&start, &end, probe->parameter, i);
                if (probe->result) {
                    if (D_8006197C != -1) {
                        probe->surface = D_8006197C;
                        probe->contacts[pass] = D_8005EA80[D_8006197C];
                    } else {
                        probe->contacts[pass].mesh = 0;
                        probe->contacts[pass].transform = 0;
                        probe->contacts[pass].hit = 0;
                    }
                    if (D_8005EA5C & 8) {
                        D_8006197C = previous;
                    }
                } else {
                    probe->contacts[pass].mesh = (SweepMesh *)-1;
                }
            }
        }
        if (D_8006197C == -1) {
            break;
        }
        {
            SweepContact *__repair_base = D_8005EA80; SweepContact *contact = &__repair_base[D_8006197C];
            SweepMesh *mesh = contact->mesh;
            SweepTransform *transform = contact->transform;
            SweepHit *hit = contact->hit;
            f32 fraction, remainder;
            f32 stepX, stepY, stepZ;

            D_80061A10 = mesh;
            D_8005EA60 = transform;
            if (mesh->flags & 2) {
                func_8023A154(D_80061960 - transform->origin.x, D_80061964 - transform->origin.y,
                              D_80061968 - transform->origin.z, &local, transform->matrix);
                D_80061960 = local.x;
                D_80061964 = local.y;
                D_80061968 = local.z;
                func_8023A154(dx, dy, dz, &local, D_8005EA60->matrix);
                dx = local.x;
                dy = local.y;
                dz = local.z;
                func_8023A154(vx, vy, vz, &local, D_8005EA60->matrix);
                vx = local.x;
                vy = local.y;
                vz = local.z;
            } else {
                D_80061960 -= transform->translation.x;
                D_80061964 -= transform->translation.y;
                D_80061968 -= transform->translation.z;
            }
            fraction = D_80061970;
            stepX = fraction * dx;
            stepY = fraction * dy;
            remainder = *(f32 *)0x2023B4 - fraction;
            stepZ = fraction * dz;
            dx *= remainder;
            dy *= remainder;
            dz *= remainder;
            x = D_80061960 + stepX;
            sweep->collided = 1;
            sweep->contactId = D_80061980;
            y = D_80061964 + stepY;
            D_8005EA50 = -D_80061A10->planes[hit->plane][1];
            sweep->planeNormal = D_8005EA50;
            z = D_80061968 + stepZ;
            func_80235F38(hit);
        }
        {
            f32 a, c, d, f, by;
            f32 e, g, h, j, ez;

            cosYaw = D_8005EA44;
            sinYaw = D_8005EA4C;
            cosPitch = D_8005EA40;
            sinPitch = D_8005EA48;

            a = dx * cosYaw + dz * -sinYaw;
            by = dy * cosPitch;
            ez = vz * -sinYaw;
            c = dy * sinPitch + (dx * sinYaw + dz * cosYaw) * cosPitch;
            d = -((by + (dx * sinYaw + dz * cosYaw) * -sinPitch) * bounce);
            f = d * -sinPitch + c * cosPitch;
            dx = a * cosYaw + f * sinYaw;
            dz = a * -sinYaw + f * cosYaw;
            dy = d * cosPitch + c * sinPitch;

            g = vx * sinYaw + vz * cosYaw;
            d = vy * cosPitch + g * -sinPitch;
            h = vy * sinPitch + g * cosPitch;
            d = -(d * bounce);
            vy = d * cosPitch + h * sinPitch;
            e = vx * cosYaw + ez;
            j = d * -sinPitch + h * cosPitch;
            vx = e * cosYaw + j * sinYaw;
            vz = e * -sinYaw + j * cosYaw;
        }
        if (D_80061A10->flags & 2) {
            { func_8023A0DC(x, y, z, &local, D_8005EA60->matrix);
            x = local.x + D_8005EA60->origin.x;
            y = local.y + D_8005EA60->origin.y;
            z = local.z + D_8005EA60->origin.z;
            func_8023A0DC(dx, dy, dz, &local, D_8005EA60->matrix);
            dx = local.x;
            dy = local.y;
            dz = local.z;
            func_8023A0DC(vx, vy, vz, &local, D_8005EA60->matrix);
            vx = local.x; }
            vy = local.y;
            vz = local.z;
        } else {
            x += D_8005EA60->translation.x;
            y += D_8005EA60->translation.y;
            z += D_8005EA60->translation.z;
        }
        pass++;
        D_80061960 = x;
        D_80061964 = y;
        D_80061968 = z;
        D_8005EA64 = x + dx;
        D_8005EA68 = y + dy;
        D_8005EA6C = z + dz;
        if (pass >= 5) {
            if (sweep == &D_800453D8) {
                func_802CB820();
            }
            break;
        }
    } while (*(f32 *)0x2023B8 < __builtin_fabsf(dx) + __builtin_fabsf(dy) + __builtin_fabsf(dz));
    if (pass < 5) {
        probe = sweep->probes;
        for (i = 0; i < sweep->count; probe++, i++) {
            probe->contacts[pass].mesh = (SweepMesh *)-1;
        }
    }
    sweep->end.x = x;
    sweep->end.y = y;
    sweep->end.z = z;
    sweep->outDirection.x = vx;
    sweep->outDirection.y = vy;
    sweep->outDirection.z = vz;
    sweep->cosPitch = cosPitch;
    { sweep->cosYaw = cosYaw;
    sweep->sinPitch = sinPitch; }
    sweep->sinYaw = sinYaw;
}


