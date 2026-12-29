extern int gFrameCount;
void func_80237470(void *);
int func_80236B20(void *);
void accumulate_light_shades(void *);
void func_80237514(void *arg0) {
    if (*(int *)((char *)arg0 + 0x30) != gFrameCount) {
        func_80237470(arg0);
    } else if (func_80236B20(arg0)) {
        accumulate_light_shades(arg0);
    }
}

