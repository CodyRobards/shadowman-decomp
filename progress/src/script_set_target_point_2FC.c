typedef struct { float x, y, z; } Vec3f;
typedef struct { float opcode; Vec3f point; } ScriptPointEntry;
typedef struct { char pad[0x2FC]; Vec3f prevTarget; char pad1[0x314-0x308]; Vec3f otherTarget; char pad2[0x388-0x320]; unsigned char flag388; } G;
extern G gScriptQueueState;
extern Vec3f D_8007C868;

/**
 * Script command handler consuming one 4-float entry (entry[0] is the
 * dispatch word, not read here; entry->point holds the new point).
 * The point is stored into prevTarget (+0x2FC) of the script queue
 * state and, when flag388 (+0x388) is set, also into otherTarget
 * (+0x314), like its twins script_set_target_point_308/314. It is
 * copied to D_8007C868 as well. Returns entry + 1, the next script
 * entry.
 */
ScriptPointEntry *script_set_target_point_2FC(ScriptPointEntry *entry) {
    ScriptPointEntry *p = entry;
    gScriptQueueState.prevTarget.x = entry->point.x;
    gScriptQueueState.prevTarget.y = entry->point.y;
    gScriptQueueState.prevTarget.z = entry->point.z;
    if (gScriptQueueState.flag388 != 0) {
        gScriptQueueState.otherTarget.x = entry->point.x;
        gScriptQueueState.otherTarget.y = entry->point.y;
        gScriptQueueState.otherTarget.z = entry->point.z;
    }
    D_8007C868.x = p->point.x;
    D_8007C868.y = p->point.y;
    D_8007C868.z = p->point.z;
    return p + 1;
}
