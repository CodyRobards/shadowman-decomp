extern s32 gEffectState;
void reset_node_graph_state(void);

void reset_effect_and_node_state(void) {
    s8 *p = (s8 *)&gEffectState;
    f32 f = *(f32 *)0x202138;
    p[2] = 0;
    p[3] = 0;
    p[5] = 0;
    p[6] = 0;
    p[0x20] = 0;
    p[0x21] = 0;
    p[0x23] = 0;
    p[0xB] = 0;
    *(s32 *)(p + 0x24) = 0;
    *(s32 *)(p + 0x28) = 0;
    *(s32 *)(p + 0x30) = -1;
    *(s32 *)(p + 0x38) = 0;
    *(s32 *)(p + 0x3C) = 0;
    *(f32 *)(p + 0x18) = f;
    reset_node_graph_state();
}
