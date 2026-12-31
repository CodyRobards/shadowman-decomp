void stop_sound_voice(s8);
void move_node_to_list_tail(s32, s32);
extern s32 gObjectListHeads;

void stop_positional_sound(s32 arg0) {
    s32 *p = (s32 *)(arg0 + 8);
    s32 v;

    if (p[1] & 0x800000) {
        stop_sound_voice(((s8 *)p)[4]);
        v = p[1] & 0xFF7FFFFF;
        p[1] = v;
        if ((v & 0x7F0000) != 0x7F0000) {
            move_node_to_list_tail(arg0, *(s32 *)(gObjectListHeads + (((s32)(v << 9) >> 25) * 4)));
        }
    }
}
