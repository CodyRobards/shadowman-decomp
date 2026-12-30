typedef struct { char pad[0x14]; s16 id; char pad2[2]; void *p; } Obj;
typedef struct { char pad[0x18]; char rotation[0x24-0x18]; char position[0x7A-0x24]; s16 owner; s16 time; u16 flags; } Sub;
typedef struct { char pad[4]; s16 savedId04; s16 savedId06; } Tab;
extern struct { char pad[0x14]; s16 id; char pad2[2]; Sub *sub; } *D_8007BE78;
extern Tab gSlotActorSaveRecord;
extern char D_2040F0[];
void set_flag(s32);
void spawn_object(void *, void *, s32, s32, s32, void *);

/**
 * If the current actor record is id 0x27, spawns a fresh object from the template Object* at +8 of
 * that record (flag 0x16+owner, type 0x28, template position/rotation/owner/time), clears saved actor
 * id 0x17 entries in the slot save record, and sets flag 0x1000 on the template. Called when a camera
 * actor slot is cleared. The initial load of sourceObject from D_8007BE78->sub is overwritten by the
 * +8 pointer before use and is kept for the match.
 */
void maybe_spawn_id27_object(void) {
    Sub *sourceObject = D_8007BE78->sub;
    if (D_8007BE78->id == 0x27) {
        sourceObject = *(Sub **)((char *)D_8007BE78 + 8);
        switch (sourceObject->owner) {
        case 1: set_flag(0x17); break;
        case 2: set_flag(0x18); break;
        case 3: set_flag(0x19); break;
        default: return;
        }
        spawn_object((char *)sourceObject + 0x24, (char *)sourceObject + 0x18, 0x28, sourceObject->owner, sourceObject->time, D_2040F0);
        if (gSlotActorSaveRecord.savedId06 == 0x17) gSlotActorSaveRecord.savedId06 = -1;
        if (gSlotActorSaveRecord.savedId04 == 0x17) gSlotActorSaveRecord.savedId04 = -1;
        sourceObject->flags |= 0x1000;
    }
}
