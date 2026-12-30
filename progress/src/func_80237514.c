extern int gFrameCount;
void deactivate_light_pool_entry(void *);
int is_light_sphere_visible(void *);
void accumulate_light_shades(void *);
void func_80237514(void *arg0) {
    if (*(int *)((char *)arg0 + 0x30) != gFrameCount) {
        deactivate_light_pool_entry(arg0);
    } else if (is_light_sphere_visible(arg0)) {
        accumulate_light_shades(arg0);
    }
}

