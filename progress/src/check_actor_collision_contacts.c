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

extern CollEntry gContactEntries[1000];
extern s32 gContactEntryCount;
extern void *gActiveModel;

extern float sqrtf(float);

void transform_vector(f32, f32, f32, void *, void *);
void transform_vec3(void *, void *, void *);

/**
 * Tests actor A's bounding sphere (centre plus velocity-length radius, in B's local space) against
 * actor B's collision records in [start, start+count): records whose plane distance and sphere
 * distance pass are appended to the global contact entry list.
 */
void check_actor_collision_contacts(Actor *actorA, Actor *actorB, s32 start, s32 count)
{
    u8 dead_count_0 = 0;
    u8 dead_count_1 = 0;
    u8 dead_count_2 = 0;
    u8 dead_count_3 = 0;
    u8 dead_count_4 = 0;
    f32 sphereA[4];
    f32 sphereB[4];
    f32 relPos[4];
    f32 *relPosPtr = relPos;
    f32 localCenter[3];
    f32 scale;
    f32 sphereRadius;
    f32 tmp;
    f32 planeDist;
    f32 vx, vy, vz;
    f32 recordRadiusSq, r2, bx, by, bz;
    f32 rr, dx, dy, dz;
    CollisionData *collData;
    s16 *srcCenter;
s16 *__repair_phase_src;

    collData = actorA->coll;
    sphereA[0] = collData->x;
    srcCenter = &collData->x;
    {
        f32 *dst = sphereA;
        dst[1] = srcCenter[1];
        dst[2] = srcCenter[2];
        dst[3] = (u16)srcCenter[3];
    }
    collData = actorB->coll;
    sphereB[0] = collData->x;
    __repair_phase_src = &collData->x;
    sphereB[1] = __repair_phase_src[1];
    sphereB[2] = __repair_phase_src[2];
    sphereB[3] = (u16)__repair_phase_src[3];

    sphereRadius = sqrtf(actorA->velX * actorA->velX + actorA->velY * actorA->velY + actorA->velZ * actorA->velZ);
    sphereA[3] += sphereRadius;
    transform_vector(sphereA[0], sphereA[1], sphereA[2], relPosPtr, actorA->mtx);
    relPos[0] = (relPos[0] + actorA->posX) - actorB->posX;
    relPos[1] = (relPos[1] + actorA->posY) - actorB->posY;
    relPos[2] = (relPos[2] + actorA->posZ) - actorB->posZ;
    transform_vec3(relPosPtr, localCenter, actorB->mtx);

    tmp = sphereB[3];
    recordRadiusSq = tmp * tmp;
    tmp = sphereB[0] - localCenter[0];
    bx = tmp * tmp;
    tmp = sphereB[1] - localCenter[1];
    by = tmp * tmp;
    tmp = sphereB[2] - localCenter[2];
    bz = tmp * tmp;
    scale = sphereA[3] * sphereA[3] * 4.0f;
    count--;
    bx += by;
    planeDist = bx + bz;
    if (planeDist < recordRadiusSq + scale) {
        CollRecord *rec;
        CollPlane *planes;
        CollPlane *p;
        CollisionData *col;
        f32 lx, ly, lz;
        lx = localCenter[0];
        ly = localCenter[1];
        lz = localCenter[2];
        sphereRadius = sphereA[3];
        col = actorB->coll;
        gActiveModel = col;
        rec = (CollRecord *)col->records + start;
        planes = col->planes;
        for (; count != -1; count--) {
            if (!(rec->flags & 1)) {
                p = &planes[rec->planeIndex];
                planeDist = p->nx * lx + p->ny * ly + p->nz * lz + p->d;
                if (__builtin_fabsf(planeDist) < sphereRadius) {
                    tmp = lx - rec->x;
                    dx = tmp * tmp;
                    tmp = ly - rec->y;
                    dy = tmp * tmp;
                    tmp = lz - rec->z;
                    dz = tmp * tmp;
                    recordRadiusSq = (f32)rec->radius * (f32)rec->radius;
                    if (dx + dy + dz < recordRadiusSq + scale) {
                        if (gContactEntryCount >= 1000) {
                            return;
                        }
                        gContactEntries[gContactEntryCount].obj = gActiveModel;
                        gContactEntries[gContactEntryCount].record = rec;
                        gContactEntries[gContactEntryCount].owner = actorB;
                        gContactEntryCount++;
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
