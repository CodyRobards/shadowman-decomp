extern void *gFrameCount;
void deactivate_light_pool_entry(void *);
void animate_two_phase_pool_light(void *);
int is_light_sphere_visible(void *);
void accumulate_light_shades(void *);
void func_80237570(char *a) {
    if (*(void **)(a + 0x30) != gFrameCount) {
        deactivate_light_pool_entry(a);
    } else {
        animate_two_phase_pool_light(a);
        if (is_light_sphere_visible(a)) {
            accumulate_light_shades(a);
        }
    }
}

