typedef struct { f32 x, y, z; } Vec3;
typedef struct {
    f32 radius;
    Vec3 start;
    Vec3 dir;
    Vec3 vel;
    s32 unk28;
    void *params;
    u8 pad30[0x14];
    u16 hit;
    Vec3 pos;
    Vec3 out;
    void *list;
    u8 pad64[4];
} Trace;
typedef struct {
    s32 unk0;
    Vec3 off;
    f32 radius;
    s16 unk14;
    u8 pad16[0x42];
} Params;
typedef struct { u8 pad0[0x24]; Vec3 pos; u8 pad30[4]; u8 list[4]; } Actor;
typedef struct { u8 pad0[0x3C]; u8 radius; u8 pad3D[0x2F]; } Row;
typedef struct { u8 pad0[0x40]; u8 type; } Ent;
typedef struct { u8 pad0[0x138]; s8 timer; } Act;
extern Actor *gBody;
extern Ent *gActor;
extern const Row gWeaponInfo[];
extern s32 gFrameTicks;
void func_8023988C(void *);
void reset_contact_entry_count(void *);
void begin_contact_query(Vec3 *, f32);
void func_8023641C(Vec3 *, f32);
void sweep_with_collision_response(Trace *, f32);

s32 func_8010CACC(void *arg0, Act *act, Vec3 *vel) {
    Trace tr;
    Params pm;
    f32 mtx[4][4];
    Vec3 old;
    Vec3 step;
    Vec3 end;
    f32 radius;

    old = gBody->pos;
    func_8023988C(mtx);
    step.x = vel->x * 0.5f;
    step.y = vel->y * 0.5f;
    step.z = vel->z * 0.5f;
    end.x = gBody->pos.x + step.x;
    end.y = gBody->pos.y + step.y;
    end.z = gBody->pos.z + step.z;
    tr.radius = gWeaponInfo[gActor->type].radius;
    tr.start.x = old.x;
    tr.start.y = old.y;
    tr.start.z = old.z;
    tr.dir.x = vel->x;
    tr.dir.y = vel->y;
    tr.dir.z = vel->z;
    tr.vel.x = vel->x * (f32)gFrameTicks;
    tr.vel.y = vel->y * (f32)gFrameTicks;
    tr.vel.z = vel->z * (f32)gFrameTicks;
    radius = sqrt(step.x * step.x + step.y * step.y + step.z * step.z) + 225.0;
    tr.unk28 = 1;
    pm.unk0 = 1;
    tr.list = gBody->list;
    tr.hit = 0;
    pm.off.x = 0.0f;
    pm.off.y = 140.0f;
    pm.off.z = 0.0f;
    pm.radius = gWeaponInfo[gActor->type].radius;
    pm.unk14 = 4;
    tr.params = &pm;
    reset_contact_entry_count(gBody->list);
    begin_contact_query(&end, radius);
    func_8023641C(&end, radius);
    sweep_with_collision_response(&tr, 1.0f);
    if (tr.hit == 0) {
        gBody->pos.x += vel->x;
        gBody->pos.y += vel->y;
        gBody->pos.z += vel->z;
        if (act->timer - gFrameTicks < 0) {
            act->timer = 0;
        } else {
            act->timer -= gFrameTicks;
        }
    } else {
        vel->x = tr.out.x;
        vel->z = tr.out.z;
        gBody->pos.x = tr.pos.x;
        gBody->pos.y += vel->y;
        gBody->pos.z = tr.pos.z;
        act->timer += gFrameTicks;
    }
    return 0;
}
