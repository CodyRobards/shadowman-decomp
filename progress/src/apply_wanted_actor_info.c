typedef struct { char pad[0x14]; f32 f14; char pad2[0x14]; } T2C;
extern T2C gActorInfoTable[];
extern s32 gWantedActorId;

/**
 * Actor state handler called through a pointer table. If the actor object's id (at +0x14) equals
 * gWantedActorId, it fills the record pointed to by the entity (+0x6C): word 0 = 2, word 1 (float) =
 * the entity's rotation-Y float at +0x1C, word 2 = the actor-info table entry's z float at +0x14
 * truncated to int, and word 4 = 1.
 */
void apply_wanted_actor_info(void *actorObj) {
    char *objBytes = actorObj;
    if (*(s16 *)(objBytes + 0x14) == gWantedActorId) {
        char *entity = *(char **)(objBytes + 8);
        s32 *infoRecord = *(s32 **)(entity + 0x6C);
        T2C *infoTable = gActorInfoTable;
        infoRecord[4] = 1;
        *(f32 *)(infoRecord + 1) = *(f32 *)(entity + 0x1C);
        infoRecord[0] = 2;
        infoRecord[2] = (s32) infoTable[*(s16 *)(objBytes + 0x14)].f14;
    }
}

