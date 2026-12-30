/* identical to func_80237570 (matched), with its names changed by decompdecomp */
extern void *gFrameCount;
void deactivate_light_pool_entry(void *);
void func_80236DB8(void *);
int is_light_sphere_visible(void *);
void accumulate_light_shades(void *);
void func_802375D4(char *a) {
    if (*(void **)(a + 0x30) != gFrameCount) {
        deactivate_light_pool_entry(a);
    } else {
        func_80236DB8(a);
        if (is_light_sphere_visible(a)) {
            accumulate_light_shades(a);
        }
    }
}

