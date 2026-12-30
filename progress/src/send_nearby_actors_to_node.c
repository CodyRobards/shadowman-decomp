f32 distance_sq_between_points();
s32 send_actor_to_node();
extern s32 gTeamListHeads;

s32 send_nearby_actors_to_node(void *arg0, f32 arg1) {
    void *temp_s2;
    s32 var_s3;
    void *var_s0;
    void *temp_s1;

    var_s0 = *(s32 *)*(s32 *)(((*(s8 *)((char *)(arg0) + 0x71)) * 4) + gTeamListHeads);
    var_s3 = 0;
    if (var_s0 != NULL) {
        temp_s2 = (void *)((char *)arg0 + 0x24);
loop_2:
        if ((*(void **)((char *)var_s0 + 0)) != NULL) {
            temp_s1 = (*(void **)((char *)var_s0 + 8));
            if (distance_sq_between_points(temp_s1 + 0x24, temp_s2) < arg1) {
                send_actor_to_node(temp_s1, temp_s2, (*(s16 *)((char *)arg0 + 0x7C)));
                var_s3 = 1;
            }
            var_s0 = (*(void **)((char *)var_s0 + 0));
            if (var_s0 != NULL) {
                goto loop_2;
            }
        }
    }
    return var_s3;
}

