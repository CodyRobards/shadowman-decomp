extern void *gFrameCount;
void func_80237470(void *);
void func_80236D44(void *);
int func_80236B20(void *);
void accumulate_light_shades(void *);
void func_80237570(char *a) {
    if (*(void **)(a + 0x30) != gFrameCount) {
        func_80237470(a);
    } else {
        func_80236D44(a);
        if (func_80236B20(a)) {
            accumulate_light_shades(a);
        }
    }
}

