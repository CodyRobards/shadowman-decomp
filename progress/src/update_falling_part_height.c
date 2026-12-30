extern int flag_is_set(int);
extern void start_level_entry(int);
extern int gFrameTicks;

void update_falling_part_height(void *arg0) {
    char *s2 = *(char **)((char *)arg0 + 8);
    char *s1 = *(char **)(s2 + 0x6C);
    int s0 = *(int *)s1;
    int i;
    int n;
  int key;
    float t;
    float fs0;
    float c;
    switch (s0) {
    case 0:
        if (flag_is_set(0x83) != 0) {
            *(float *)(s2 + 0x28) = *(float *)(s2 + 0x28) - *(float *)0x203928;
            *(int *)s1 = 3;
        } else {
            *(float *)(s1 + 4) = *(float *)(s2 + 0x28);
            *(int *)s1 = 1;
        }
        *(short *)(s2 + 0x7A) = 0;
        return;
    case 1:
        if (flag_is_set(0x83) != 0) {
            *(float *)(s1 + 8) = 0.0f;
            *(int *)s1 = 2;
        }
        if (*(short *)(s2 + 0x7A) == s0) {
            start_level_entry(0xA);
            *(short *)(s2 + 0x7A) = 0;
        }
        return;
    case 2:
        n = gFrameTicks;
        if (n > 0) {
            c = *(float *)0x20392C;
            i = 0;
            key = n;
            do {
                t = *(float *)(s1 + 8) - c;
                *(float *)(s1 + 8) = t;
                *(float *)(s2 + 0x28) = *(float *)(s2 + 0x28) + t;
                i++;
            } while (i < key);
        }
        fs0 = *(float *)0x203930;
        if (fs0 < *(float *)(s1 + 4) - *(float *)(s2 + 0x28)) {
            *(int *)s1 = 3;
        }
        if (flag_is_set(0xA5) != 0) {
            *(float *)(s2 + 0x28) = *(float *)(s2 + 0x28) - fs0;
            *(int *)s1 = 3;
        }
        return;
    }
}

