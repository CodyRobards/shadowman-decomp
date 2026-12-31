extern char gSpTaskState[];
extern void *D_8004AEC0;

void queue_sp_task_descriptor(void *arg0) {
    s32 *hdr;
    s32 type;
    void **base;

    hdr = *(s32 **)arg0;
    ((s32 *)arg0)[3] = 0;
    type = *hdr;
    if (type == 2) {
        D_8004AEC0 = arg0;
        return;
    }
    if (type == 1) {
        base = (void **)gSpTaskState;
        if (base[3] != 0) {
            ((void **)base[3])[3] = arg0;
            return;
        }
        base[3] = arg0;
    }
}

