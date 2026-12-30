/* Node attached to a spawned object: kind 1 goes to a team list, kind 2
 * with id 0x20B goes to an object list (see move_node_to_object_list). */
typedef struct { char pad0[0x14]; s16 nodeId; char pad16[2]; s32 nodeKind; } SpawnNode;
/* Spawned object: +0x71 holds its current list index, +0x88 its node. */
typedef struct { char pad0[0x71]; u8 listIndex71; char pad72[0x88 - 0x72]; SpawnNode *spawnNode; } SpawnObject;
typedef struct { s32 a; s32 b; SpawnObject *object; char pad[8]; } ObjectTypeEntry;
extern ObjectTypeEntry gObjectTypeTable[];
extern char gCamera[];
s32 move_node_to_object_list();
s32 move_node_to_team_list();

/**
 * Applies one 12-byte object spawn record and returns the next record.
 * The s32 at +4 indexes gObjectTypeTable to find the object; the low
 * byte of the s32 at +8 (byte +0xB) becomes the object's list-index
 * byte at +0x71. If the object has a spawn node: a kind-1 node (unless
 * the object is the camera) is moved to team list [word at +8], and a
 * kind-2 node with id 0x20B is moved to object list [word at +8].
 */
void *handle_object_spawn_record(char *record) {
    ObjectTypeEntry *typeEntry = gObjectTypeTable;
    SpawnObject *object = typeEntry[*(s32 *)(record + 4)].object;
    object->listIndex71 = record[0xB];
    if (object->spawnNode != NULL) {
        if ((char *)object != gCamera && object->spawnNode->nodeKind == 1) {
            move_node_to_team_list(object->spawnNode, *(s32 *)(record + 8));
        }
        if (object->spawnNode->nodeKind == 2 && object->spawnNode->nodeId == 0x20B) {
            move_node_to_object_list(object->spawnNode, *(s32 *)(record + 8));
        }
    }
    return record + 0xC;
}
