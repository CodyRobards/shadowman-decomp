extern s16 D_80075F5A;
extern s32 gActorSlots[];
extern s16 D_80075F58[];
s32 set_slot_actor();
s32 entity_is_available();
s32 request_actor_scene();

void restore_second_slot_actor(s32 arg0, s32 arg1) {
    s32 *a;
    s16 *b;
    s32 t2, t3;
    if (arg1 != 1 || D_80075F5A != 0) {
        a = gActorSlots;
        t2 = a[5];
        if (t2 == -1) {
            b = D_80075F58;
            if (entity_is_available(b[5]) != 0) {
                set_slot_actor(b[5], 1);
                request_actor_scene(b[5], 1, 0x50);
            }
            t3 = a[5];
            if (t3 == t2 && arg0 != 0 && a[1] != 7 && b[4] != 7) {
                set_slot_actor(7, 1);
                request_actor_scene(7, 1, 0x50);
                if (b[4] == 7) {
                    b[4] = t3;
                }
            }
        }
    }
}

