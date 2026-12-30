typedef struct { f32 x, y, z; } Vec3f;
typedef struct { char pad0[0x24]; f32 x, y, z; } Src;
typedef struct { char pad0[0x24]; f32 r; char pad28[0x2C]; Vec3f pos; } Ply;
typedef struct { u8 used; char pad1[0xB]; Vec3f pos; s32 arg; char pad1c[8]; } Ent;
extern u32 gEffectContactCount;
extern Ent gEffectContacts[];
extern Ply *gCurEffectOwner;

void check_effect_point_contact(s32 arg0, Src *arg1) {
    Ply *pl = gCurEffectOwner;
    f32 dx = arg1->x - pl->pos.x;
    f32 dy = arg1->y - pl->pos.y;
    f32 dz = arg1->z - pl->pos.z;
    if (dx * dx + dy * dy + dz * dz < pl->r * pl->r && gEffectContactCount < 10) {
        gEffectContacts[gEffectContactCount].used = 1;
        gEffectContacts[gEffectContactCount].pos = pl->pos;
        gEffectContacts[gEffectContactCount].arg = arg0;
        gEffectContactCount++;
    }
}

