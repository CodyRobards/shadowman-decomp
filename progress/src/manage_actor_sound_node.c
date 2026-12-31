typedef struct Actor {
    u8 pad0[0x40];
    u8 unk40;
    u8 pad41[0x14];
    s8 unk55;
} Actor;

typedef struct SndNode {
    Actor *owner;
    s32 unk04;
    s32 unk08;
    s32 unk0C;
    s32 unk10;
    s8 unk14;
    u8 unk15;
    s8 unk16;
    s8 unk17;
    s8 unk18;
    s8 unk19;
    u8 pad1A[2];
    f32 unk1C;
    s32 unk20;
    f32 *unk24;
    struct SndNode *next;
    struct SndNode *prev;
} SndNode;

void *alloc_zeroed_block(s32, s32, s32);
SndNode *pop_sound_node_free_list();
void free_sound_node(SndNode *, s32);
s32 lookup_actor_table_value(u8, s32);
s32 lookup_weapon_spawn_def_value(s8);
typedef struct { s32 value; } __repair_global_s32;
extern __repair_global_s32 gCurrentActorEntry;
extern s32 gEffectNodeFreeList;
extern SndNode *gEffectNodeList;
extern s32 D_8007BD8C;

/**
 * Find or create the sound node for an actor, then apply a command.
 *
 * Searches the active sound list (head gEffectNodeList) for a node owned
 * by `actor`. If there is none and the command type is 1, 6, 7 or 8,
 * a node is popped from the free list, initialised and linked at the
 * head of the active list (types 6/7/8 get subtype 1/2/3 in unk10 and
 * an allocated pair of default volumes). The command is then applied
 * to the node: type 1 sets its volume field from a ROM constant and
 * resolves its sound id from the actor's fields, type 2 sets unk15 if
 * clear, and type 4 frees the node. Returns 1 when a node was found
 * or created and the command applied, 0 otherwise.
 */
s32 manage_actor_sound_node(u32 commandType, Actor *actor, s32 soundParam) {
    SndNode *activeCursor;
    SndNode *nextNode;
    SndNode *existingNode;
    SndNode *selectedNode;
    s16 hasNodeForActor;
    u8 result;
    s32 resolvedSoundId;
    f32 *volumePair;
    f32 defaultVolume;

    result = hasNodeForActor = 0;
    activeCursor = gEffectNodeList;
    existingNode = selectedNode = NULL;
    while (activeCursor != NULL) {
        nextNode = activeCursor->next;
        if (activeCursor->owner == actor) {
            hasNodeForActor = 1;
            existingNode = activeCursor;
        }
        activeCursor = nextNode;
    }
    if (((u8) hasNodeForActor) == 1) {
        if (existingNode == NULL) {
            return 1;
        }
        selectedNode = existingNode;
    } else {
        switch (commandType) {
        case 1:
            if (gEffectNodeFreeList == 0) {
                return 0;
            }
            selectedNode = pop_sound_node_free_list();
            defaultVolume = *(f32 *)0x217CA0;
            selectedNode->unk16 = 0;
            selectedNode->unk18 = 0;
            selectedNode->unk17 = 0;
            selectedNode->unk14 = commandType;
            selectedNode->unk19 = 0;
            resolvedSoundId = gCurrentActorEntry.value;
            selectedNode->owner = actor;
            selectedNode->unk08 = soundParam;
            selectedNode->unk20 = 0;
            selectedNode->unk1C = defaultVolume;
            selectedNode->unk04 = resolvedSoundId;
            resolvedSoundId = lookup_weapon_spawn_def_value(actor->unk55);
            if (resolvedSoundId != -1) {
                resolvedSoundId = lookup_actor_table_value(actor->unk40, resolvedSoundId);
                if (resolvedSoundId != -1) {
                    selectedNode->unk0C = resolvedSoundId;
                }
            }
            selectedNode->next = gEffectNodeList;
            if (gEffectNodeList != NULL) {
                gEffectNodeList->prev = selectedNode;
            }
            result = 1;
            selectedNode->prev = NULL;
            gEffectNodeList = selectedNode;
            D_8007BD8C++;
            goto check;
        case 6:
        case 7:
        case 8:
            if (gEffectNodeFreeList == 0) {
                return 0;
            }
            selectedNode = pop_sound_node_free_list();
            defaultVolume = *(f32 *)0x217CA4;
            selectedNode->unk17 = 1;
            selectedNode->owner = actor;
            selectedNode->unk08 = soundParam;
            selectedNode->unk20 = 0;
            { selectedNode->unk16 = 0;
            selectedNode->unk18 = 0;
            selectedNode->unk14 = 0;
            selectedNode->unk15 = 0;
            selectedNode->unk19 = 0;
            selectedNode->unk1C = defaultVolume;
            if (commandType == 6) {
                selectedNode->unk10 = 1;
            } else if (commandType == 7) {
                selectedNode->unk10 = 2;
            } else {
                selectedNode->unk10 = 3;
            }
            volumePair = alloc_zeroed_block(8, 2, 0);
            selectedNode->unk24 = volumePair;
            if (volumePair != NULL) {
                defaultVolume = *(f32 *)0x217CA8;
                volumePair[0] = defaultVolume;
                volumePair[1] = defaultVolume;
                selectedNode->unk16 = 1;
            } }
            selectedNode->unk04 = gCurrentActorEntry.value;
            selectedNode->next = gEffectNodeList;
            if (gEffectNodeList != NULL) {
                gEffectNodeList->prev = selectedNode;
            }

            result = 1;
            selectedNode->prev = NULL;
            gEffectNodeList = selectedNode;
            D_8007BD8C++;
            goto check;
        }
        result = 0;
    }
check:
    if (((u8) hasNodeForActor) == 1) {
        switch (commandType) {
        case 2:
            if (selectedNode->unk15 == 0) {
                result = 1;
                selectedNode->unk15 = 1;
            }
            break;
        case 1:
            selectedNode->unk1C = *(f32 *)0x217CAC;
            resolvedSoundId = lookup_weapon_spawn_def_value(actor->unk55);
            if (resolvedSoundId != -1) {
                resolvedSoundId = lookup_actor_table_value(actor->unk40, resolvedSoundId);
                if (resolvedSoundId != -1) {
                    selectedNode->unk0C = resolvedSoundId;
                }
            }
            selectedNode->unk14 = 1;
            result = 1;
            break;
        case 4:
            free_sound_node(selectedNode, 1);
            result = 1;
            break;
        }
    }
    return result;
}
