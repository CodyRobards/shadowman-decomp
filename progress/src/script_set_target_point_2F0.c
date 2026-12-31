typedef struct { float x, y, z; } Vec3f;
typedef struct { float w; Vec3f point; } Ent;
typedef struct { char pad[0x2F0]; Vec3f startPoint; char pad1[0x308-0x2FC]; Vec3f targetPoint; char pad2[0x388-0x314]; unsigned char flag388; } G;
extern G gScriptQueueState;
extern Vec3f D_8007C888;

/**
 * Script command handler (dispatched through gScriptCommandHandlers by
 * tick_script_commands) consuming one 4-float entry: the leading word is
 * not read here and point is the new target point. Stores point into the
 * script queue state's startPoint triple (+0x2F0), also into targetPoint
 * (+0x308) when flag388 is set, and copies it to D_8007C888 (this
 * command's point copy, like the 308/314 handlers have theirs). Unlike
 * those handlers it computes no velocity/duration. Returns the next
 * script entry (entry + 1).
 */
Ent *script_set_target_point_2F0(Ent *entry) {
    Ent *p = entry;
    gScriptQueueState.startPoint.x = entry->point.x;
    gScriptQueueState.startPoint.y = entry->point.y;
    gScriptQueueState.startPoint.z = entry->point.z;
    if (gScriptQueueState.flag388 != 0) {
        gScriptQueueState.targetPoint.x = entry->point.x;
        gScriptQueueState.targetPoint.y = entry->point.y;
        gScriptQueueState.targetPoint.z = entry->point.z;
    }
    D_8007C888.x = p->point.x;
    D_8007C888.y = p->point.y;
    D_8007C888.z = p->point.z;
    return p + 1;
}
