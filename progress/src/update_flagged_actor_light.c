typedef struct {
    s16 unk0;
    u8 pad2[2];
    f32 x, y, z;
    f32 unk10;
    f32 unk14;
    f32 unk18;
    u8 unk1C;
    u8 unk1D;
    u8 unk1E;
    u8 pad1F;
    f32 oldX, oldY, oldZ;
    void *owner;
    s32 unk30;
    u8 pad34[0x14];
    f32 unk48;
    u8 pad4C[0x10];
} Part80249744;

typedef struct {
    u8 pad0[0x24];
    f32 x, y, z;
    u8 pad30[0x3C];
    Part80249744 **slot;
    u8 pad70;
    s8 unk71;
} Obj80249744;

typedef struct {
    u8 pad0[8];
    Obj80249744 *obj;
} Arg80249744;

typedef struct {
    u8 pad0[0x10];
    Part80249744 *unk10;
} S8005E9F0;

extern s32 gActiveModelId;
extern S8005E9F0 *gCurrentLevel;
extern s32 gFrameCount;
extern Part80249744 *gEntityPool;
s32 find_free_entity_slot();
s32 flag_is_set(s32);

/**
 * Keeps a steady (type 6) pooled light attached to this actor entry when global flag 0xA7 is set: if
 * the actor is the active model on the current level and no light is linked to it yet, allocates a
 * free pool slot, links it to the entry, and stamps it with the current frame.
 */
void update_flagged_actor_light(Arg80249744 *arg0) {
    Obj80249744 *obj;
    Part80249744 **slot;
    Part80249744 *light;
    s32 freeSlot;
    f32 brightness;

    if (flag_is_set(0xA7) != 0) {
        obj = arg0->obj;
        slot = obj->slot;
        if (obj->unk71 == gActiveModelId) {
            if (gEntityPool == gCurrentLevel->unk10) {
                light = *slot;
                if (light == NULL || light->owner != arg0) {
                    freeSlot = find_free_entity_slot();
                    if (freeSlot == -1) {
                        return;
                    }
                    brightness = *(f32 *)0x202D70;
                    light = &gEntityPool[freeSlot];
                    *slot = light;
                    light->owner = arg0;
                    light->unk48 = light->unk18 = brightness;
                    light->oldX = light->x;
                    light->oldY = light->y;
                    light->oldZ = light->z;
                    light->x = obj->x;
                    light->y = obj->y - *(f32 *)0x202D74;
                    light->z = obj->z;
                    light->unk14 = *(f32 *)0x202D78;
                    light->unk10 = *(f32 *)0x202D7C;
                    light->unk0 = 6;
                    light->unk1C = 0x78;
                    light->unk1D = 0xC4;
                    light->unk1E = 0xFF;
                }
                light->unk30 = gFrameCount + 1;
            }
        }
    }
}

