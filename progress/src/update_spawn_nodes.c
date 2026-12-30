/* machine draft (m2c) for gcc-2.7.2-kmc -G0 -mips3 -mgp32 -mfp32 -O2, tried by autopilot */

s32 is_sphere_visible(void *, s32, s32);        /* extern */
extern void *gActiveSpawnNodes;
extern s32 gEffectState;

/**
 * Walks the active spawn-node list each frame and runs each node's callbacks: the first
 * unconditionally (while effect-state byte 0x0B is clear), and the second only when the node has a
 * nonzero field at +0x30 and is either an always-scheduled type (0x1E/0x20/0x23) or sphere-visible,
 * while effect-state byte 0x20 is clear.
 */
void update_spawn_nodes(void) {
    s32 *__base_D_8007DB78;
    s32 (*temp_v1)(void *);
    s16 nodeType;
    void *def;
    void *nextNode;
    void *node;

    node = gActiveSpawnNodes;
    if (node != NULL) {
        do {
            def = (*(void **)((char *)(node) + 8));
            temp_v1 = (*(s32 (**)(void *))((char *)(def) + 0x10));
            nextNode = (*(void **)((char *)(node) + 0));
            __base_D_8007DB78 = &gEffectState;
            if ((temp_v1 != NULL) && ((*(const u8 *)((char *)(__base_D_8007DB78) + 0xB)) == 0)) {
                temp_v1(node);
            }
            if (((*(s32 (**)(void *))((char *)(def) + 0x14)) != NULL) && ((*(const f32 *)((char *)(node) + 0x30)) != 0.0f) && ((nodeType = (*(const s16 *)((char *)(node) + 0x52)), (nodeType == 0x1E)) || (nodeType == 0x20) || ((s32)nodeType == 0x23) || (is_sphere_visible(node + 0x54, 0x42C80000, 7) != 0)) && ((*(const u8 *)((char *)(__base_D_8007DB78) + 0x20)) == 0)) {
                (*(s32 (**)(void *))((char *)(def) + 0x14))(node);
            }
            node = nextNode;
        } while (node != NULL);
    }
}

