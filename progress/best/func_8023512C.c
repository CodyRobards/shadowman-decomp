typedef struct {
    u8 pad00[0xC];
    s16 x;
    s16 y;
    s16 z;
    u16 radius;
    s32 records;
    s32 pad18;
    void *planes;
} CollisionData;

typedef struct {
    u8 pad0;
    u8 flags;
    u8 pad2[6];
    u16 planeIndex;
    s16 x;
    s16 y;
    s16 z;
    u16 radius;
} CollRecord;

typedef struct {
    f32 nx, ny, nz, d;
} CollPlane;

typedef struct {
    void *obj;
    void *owner;
    void *record;
} CollEntry;

typedef struct {
    u8 pad00[0xC];
    f32 velX;
    f32 velY;
    f32 velZ;
    u8 pad18[0x1C];
    f32 mtx[9];
    f32 posX;
    f32 posY;
    f32 posZ;
    CollisionData *coll;
} Actor;

extern CollEntry D_8005EA80[1000];
extern s32 D_8006196C;
extern void *D_80061A10;

extern float sqrtf(float);

void func_8023A0DC(f32, f32, f32, void *, void *);
void func_80239FCC(void *, void *, void *);

void func_8023512C(Actor *a, Actor *b, s32 start, s32 count)
{
    u8 dead_count_0 = 0;
    u8 dead_count_1 = 0;
    u8 dead_count_2 = 0;
    u8 dead_count_3 = 0;
    u8 dead_count_4 = 0;
    f32 sa[4];
    f32 sb[4];
    f32 rel[4];
    f32 *relPtr = rel;
    f32 loc[3];
    f32 dx;
    f32 dz;
f32 __repair_phase_dz;
    f32 rr;
    f32 scale;
    f32 rad;
    f32 broadX, broadY, broadZ, broadRadius;
    CollisionData *cd;
    s16 *src;
s16 *__repair_phase_src;

    cd = a->coll;
    sa[0] = cd->x;
    src = &cd->x;
    {
        f32 *dst = sa;
        dst[1] = src[1];
        dst[2] = src[2];
        dst[3] = (u16)src[3];
    }
    cd = b->coll;
    sb[0] = cd->x;
    __repair_phase_src = &cd->x;
    sb[1] = __repair_phase_src[1];
    sb[2] = __repair_phase_src[2];
    sb[3] = (u16)__repair_phase_src[3];

    rad = sqrtf(a->velX * a->velX + a->velY * a->velY + a->velZ * a->velZ);
    sa[3] += rad;
    func_8023A0DC(sa[0], sa[1], sa[2], relPtr, a->mtx);
    rel[0] = (rel[0] + a->posX) - b->posX;
    rel[1] = (rel[1] + a->posY) - b->posY;
    rel[2] = (rel[2] + a->posZ) - b->posZ;
    func_80239FCC(relPtr, loc, b->mtx);

    {
        f32 tmp = sb[3];
        f32 arad = sa[3];
        f32 ax, ay, az;
        broadRadius = tmp * tmp;
        scale = arad * arad;
        ax = loc[0];
        tmp = sb[0] - ax; loop_goto_1:
        {
        do { broadX = tmp * tmp;
        ay = loc[1];
        tmp = sb[1] - ay;
        broadY = tmp * tmp; } while (0);
        az = loc[2];
        tmp = sb[2] - az;
        broadZ = tmp;
        broadZ *= tmp;
        tmp = *(f32 *)0x2023A8;
        }
        if (0)
        {
            do { goto loop_goto_1; } while (0);
        }
 scale = scale * tmp;
    }
    do { count--; } while (0);
    if (broadX + broadY + broadZ < broadRadius + scale) {
        CollRecord *rec;
        CollPlane *planes;
        f32 ly = loc[1];
        f32 lx = loc[0];
        f32 lz = loc[2];
        rad = sa[3];
        cd = b->coll;
        D_80061A10 = cd;
        rec = (CollRecord *)cd->records;
        rec += start;
        planes = cd->planes;
        for (; count != -1; count--) {
            if (!(rec->flags & 1)) {
                CollPlane *p = &planes[rec->planeIndex];
                if (__builtin_fabsf(p->d + ((p->nx * lx + p->ny * ly) + p->nz * lz)) < rad) {
                    dx = lx - rec->x;
                    broadY = ly - rec->y;
                    __repair_phase_dz = lz - rec->z;
                    rr = rec->radius;
                    broadRadius = rr * rr;
                    if (dx * dx + broadY * broadY + __repair_phase_dz * __repair_phase_dz < broadRadius + scale) {
                        if (D_8006196C >= 1000) {
                            return;
                        }
                        D_8005EA80[D_8006196C].obj = cd;
                        D_8005EA80[D_8006196C].record = rec;
                        D_8005EA80[D_8006196C].owner = b;
                        D_8006196C++;
                    } else {
                        dead_count_0++;
                    }
                }
            }
            rec++;
            dead_count_1++;
            dead_count_2++;
            dead_count_3++;
            dead_count_4++;
        }
    }
}


