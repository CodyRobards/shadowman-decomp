typedef struct Sub { u8 pad0[0x3E]; s16 entryCount; u8 pad40[4]; s32 allocatedEntries; } Sub;
typedef struct Obj {
    u8 pad0[0xC];
    s16 *nodeIds;
    u8 pad10[0x34];
    s32 flags44;
    s32 flags48;
    u8 pad4C[0x44];
    u16 nodeIdIndex;
    u8 pad92[0x7A];
    Sub *weaponData;
} Obj;
typedef struct Glob { u8 pad[0x15C]; s32 actorType; void *weaponData; } Glob;
extern Glob gObjectTypeTable;
extern s8 D_8007AFBC;
extern Obj *gActor;
extern u16 gNodeIdList[];
s32 mem_block_alloc_zeroed(s32, s32, s32);
void apply_weapon_model(s32);
void set_current_actor(void);
void restore_current_actor(void);
void force_play_actor_anim(s32, s32);

/**
 * Initialises the current actor for its weapon/object setup: stores the actor type, sets flags, forces
 * animation 0x13, applies weapon models 0x30 and 0x3D, copies the actor's node-id list (skipping the
 * first entry, terminated by -1) into gNodeIdList, then allocates a zeroed buffer of 0x30 bytes per
 * sub-object entry.
 */
void init_actor_weapons_and_nodes(s32 actorType) {
    s16 *nodeIds;
    u16 nodeId;

    set_current_actor();
    gObjectTypeTable.actorType = actorType;
    D_8007AFBC = 0;
    gObjectTypeTable.weaponData = gActor->weaponData;
    gActor->flags48 |= 0x4000;
    gActor->flags44 |= 0x22088;
    force_play_actor_anim(0x13, 0x4B);
    gActor->flags44 |= 0x10;
    apply_weapon_model(0x30);
    apply_weapon_model(0x3D);
    nodeIds = gActor->nodeIds;
    D_8007AFBC = 0;
    if (nodeIds != 0) {
        nodeIds++;
        nodeId = *nodeIds;
        if (*nodeIds != -1) {
            do {
                gNodeIdList[gActor->nodeIdIndex] = nodeId;
                nodeIds++;
                gActor->nodeIdIndex++;
                nodeId = *nodeIds;
            } while (*nodeIds != -1);
        }
    }
    gActor->weaponData->allocatedEntries = mem_block_alloc_zeroed(gActor->weaponData->entryCount * 0x30, 2, 0);
    restore_current_actor();
}
