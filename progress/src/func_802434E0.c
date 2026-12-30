extern int tick_countdown_timer(void *);
extern void complete_state_transition(void *);
extern void register_actor_spawn(void *, int);
extern void send_audio_sound_request(int, int, int, int);
extern void playSound(int, void *, int);
extern void advance_object_animation(void *);

int func_802434E0(void *arg0) {
    char *obj;
    int *p;
    switch ((u32)(*(int *)((char *)arg0 + 8))) {
    case 1:
        if (tick_countdown_timer(arg0) != 0) {
            obj = *(char **)((char *)arg0 + 0xC);
            p = *(int **)(obj + 0x68);
            if (p != 0) {
                p[3] = 2;
                register_actor_spawn(obj, 0x7F);
            }
            switch (*(short *)(*(char **)(obj + 0x88) + 0x14)) {
            case 0x174:
                playSound(-1, obj + 0x24, 0);
                break;
            case 0x1AB:
                send_audio_sound_request(0, 0xB, 1, 0x7F);
                playSound(0x15A, obj + 0x24, 0);
                break;
            case 428:
                break;
            }
            advance_object_animation(obj);
            *(int *)((char *)arg0 + 8) = 3;
        }
        break;
    case 0:
    case 2:
        break;
    case 3:
        complete_state_transition(arg0);
        break;
    }
    return 1;
}

