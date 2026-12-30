typedef struct { f32 x, y, z; } Vec3f;
typedef struct { u8 pad0[0x12]; u16 m12; } M64;
typedef struct {
    u8 pad0[0x24];
    Vec3f pos;
    u8 pad30[0x34];
    M64 *m64;
    u8 pad68[4];
    void *m6C;
} Arg1;
typedef struct {
    u8 pad0[8];
    void *m8;
    u8 pad0C[0x18];
    s32 m24;
    u8 pad28[8];
    f32 m30;
    u8 pad34[0x10];
    s32 m44;
    u8 pad48[0x0C];
    Vec3f pos;
    u8 pad60[0x0C];
    f32 m6C;
    f32 m70;
    f32 m74;
} Ply;
typedef struct {
    u8 pad0[8];
    void *m8;
    u8 pad0C[0x10];
    void (*m1C)(Ply *, s32, s32);
} S4;
typedef struct {
    u8 pad0[8];
    s32 m8;
    u8 pad0C[0x44];
} Ent50;
typedef struct {
    u8 pad0[0x40];
    u8 m40;
    u8 pad41[3];
    s32 m44;
    u8 pad48[0xC4];
    void *m10C;
} S2;
typedef struct {
    u8 pad0[0x3E];
    s16 m3E;
    s32 m40;
} S22;
typedef struct {
    u8 pad0[0x24];
    Vec3f pos;
    u8 pad30[0x10];
} Ent40;
typedef struct {
    u8 used;
    u8 pad1[0xB];
    Vec3f pos;
    s32 arg;
    s32 m1C;
    s32 pad20;
} Ent;
extern u32 gEffectContactCount;
extern S2 *gActor;
extern Ent gEffectContacts[];
extern void *gEffectContactList;
extern s32 gEffectContactIndex;
extern Vec3f gEffectContactPos;
extern Ply *gCurEffectOwner;
extern f32 gEffectDelta;
s32 segment_point_within_radius(Vec3f *, Vec3f *, s32, Vec3f *, f32);

/**
 * Tests the current effect owner's swept movement (position to position + velocity*delta) against a
 * target actor. If the segment sphere-test hits the actor, it then tests each contact point in the
 * actor's contact list and records the first hit (position, index and callerArg) in the global contact
 * table, capped at ten entries; with no contact list it records the actor position and invokes the
 * effect class callback instead.
 */
void sweep_effect_actor_contacts(s32 callerArg, Arg1 *target)
{
    Ply *owner;
    S2 *actor;
    S4 *effectClass;
    S22 *contactList;
    Vec3f contactPos;
    Vec3f start;
    Vec3f end;
    f32 contactRadius;
    s32 contactIndex;
    Ent40 *contactPoint;

    owner = gCurEffectOwner;
    actor = target->m6C;
    effectClass = owner->m8;
    if (owner->m30 == 0.0f) {
        return;
    }
    end = owner->pos;
    start = end;
    end.x = end.x + owner->m6C * gEffectDelta;
    end.y = end.y + owner->m70 * gEffectDelta;
    end.z = end.z + owner->m74 * gEffectDelta;
    gActor = actor;
    if (end.x == start.x && end.x == start.y && end.z == start.z) {
        end.y = end.y + *(f32 *)0x2162F8;
    }
    if (!(gActor->m44 & 0x08000000)) {
        return;
    }
    if (segment_point_within_radius(&start, &end, ((Ent50 *)effectClass->m8)[owner->m44].m8, target, (f32)target->m64->m12) == 0) {
        return;
    }
    contactList = actor->m10C;
    if (contactList == NULL) {
        gEffectContactPos = target->pos;
        gEffectContactList = NULL;
        if (effectClass->m1C != NULL) {
            effectClass->m1C(owner, 1, callerArg);
        }
        return;
    }
    gEffectContactList = contactList;
    contactRadius = *(f32 *)0x2162FC;
    if (gActor->m40 == 0x38) {
        contactRadius = *(f32 *)0x216300;
    }
    contactPoint = (Ent40 *)contactList->m40;
    if (contactList->m3E <= 0) {
        return;
    }
    contactIndex = 0;
    do {
        contactPos.x = contactPoint->pos.x;
        contactPos.y = contactPoint->pos.y;
        contactPos.z = contactPoint->pos.z;
        if (segment_point_within_radius(&start, &end, owner->m24, &contactPos, contactRadius) != 0) {
            gEffectContactPos = contactPos;
            gEffectContactIndex = contactIndex & 0xFFFF;
            if (gEffectContactCount < 10) {
                gEffectContacts[gEffectContactCount].used = 2;
                gEffectContacts[gEffectContactCount].pos = contactPos;
                gEffectContacts[gEffectContactCount].m1C = contactIndex & 0xFFFF;
                gEffectContacts[gEffectContactCount].arg = callerArg;
                gEffectContactCount = gEffectContactCount + 1;
            }
            return;
        }
        contactIndex++;
        contactPoint++;
    } while ((contactIndex & 0xFFFF) < contactList->m3E);
}

