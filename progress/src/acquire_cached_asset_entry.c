s32 *memBlockAllocZeroed(s32, s32, s32);
extern s32 gAssetCacheEndNode;
extern s32 *gAssetCacheLastEntry;
extern s32 gAssetCacheStartNode;

typedef struct Node Node;
struct Node { Node *next; Node *prev; s32 pad8; s32 callback; s32 arg0; s16 arg1; u16 refs; };
s32 *acquire_cached_asset_entry(s32 arg0, s32 arg1, void (*arg2)(s32 *)) {
    s32 *temp_v0;
    Node *var_s0;
    s32 *var_v0;
    s32 var_v1;

    var_s0 = (Node *)gAssetCacheLastEntry;
    var_v1 = 0;
    if (var_s0 != (Node *)&gAssetCacheStartNode) {
        for (;;) {
            if (var_s0->callback == (s32)arg2 && var_s0->arg0 == arg0 && var_s0->arg1 == arg1) var_v1 = 1;
            else {
              var_s0 = var_s0->prev;
              if (var_s0 != (Node *)&gAssetCacheStartNode) continue;
            }
            break;
        }
    }
    if (var_v1 == 0) {
        var_s0 = (Node *)&gAssetCacheEndNode;
    }
    if (var_v1 == 1) {
        var_s0->refs = var_s0->refs + 1;
        return (s32 *)var_s0;
    }
    do { temp_v0 = memBlockAllocZeroed(0x18, 2, 0); } while (0);
    var_v0 = NULL;
    if (temp_v0 != NULL) {
        ((Node *)temp_v0)->prev = var_s0->prev;
        ((Node *)temp_v0)->next = var_s0;
        var_s0->prev->next = (Node *)temp_v0;
        var_s0->prev = (Node *)temp_v0;
        ((Node *)temp_v0)->arg0 = arg0;
        ((Node *)temp_v0)->arg1 = arg1;
        ((Node *)temp_v0)->callback = (s32)arg2;
        ((Node *)temp_v0)->refs = 1;
        if (arg2 != NULL) {
            arg2(temp_v0);
        }
        var_v0 = temp_v0;
    }
    return var_v0;
}
