extern int flag_is_set(int);
extern unsigned char try_spawn_actor_object(void *);

void update_pending_actor_spawn_state(void *arg0) {
    char *s1 = *(char **)((char *)arg0 + 8);
    int *s0 = *(int **)(s1 + 0x6C);
    if (*s0 == 0) {
        if (flag_is_set(0xA2) == 0) {
            *s0 = 1;
        } else if (try_spawn_actor_object(s1) != 0) {
            *s0 = 2;
        }
    }
}

