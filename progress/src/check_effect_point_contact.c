typedef struct { f32 x, y, z; } Vec3f;
typedef struct { char pad0[0x24]; f32 x, y, z; } Src;
typedef struct { char pad0[0x24]; f32 r; char pad28[0x2C]; Vec3f pos; } Ply;
typedef struct { u8 used; char pad1[0xB]; Vec3f pos; s32 arg; char pad1c[8]; } Ent;
extern u32 gEffectContactCount;
extern Ent gEffectContacts[];
extern Ply *gCurEffectOwner;

/**
 * Records an effect contact when the given point is within the current
 * effect owner's radius of the owner's position. The appended contact
 * (at most 10) is kind 1, carries the owner position, and stores the
 * caller's contact id.
 */
void check_effect_point_contact(s32 contactId, Src *point) {
    Ply *owner = gCurEffectOwner;
    f32 dx = point->x - owner->pos.x;
    f32 dy = point->y - owner->pos.y;
    f32 dz = point->z - owner->pos.z;
    if (dx * dx + dy * dy + dz * dz < owner->r * owner->r && gEffectContactCount < 10) {
        gEffectContacts[gEffectContactCount].used = 1;
        gEffectContacts[gEffectContactCount].pos = owner->pos;
        gEffectContacts[gEffectContactCount].arg = contactId;
        gEffectContactCount++;
    }
}
