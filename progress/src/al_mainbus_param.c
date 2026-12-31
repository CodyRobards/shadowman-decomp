/* Libultra main-bus filter (ALMainBus): the shared AudioFilter header
 * occupies the first 0x14 bytes; the bus then keeps a list of source
 * filters, its current count and its capacity. */
typedef struct {
    char pad00[0x14];
    s32 sourceCount;
    s32 maxSources;
    void **sources;
} AudioMainBus;

/**
 * Libultra main-bus setParam handler. Param 2 (add source) appends the
 * given filter to the bus's source list and bumps the count; every other
 * param is ignored. Always returns 0. Callers such as init_aux_bus_fx use
 * it to hang an FX bus off the synth's main bus.
 */
int al_mainbus_param(AudioMainBus *bus, int param, void *source) {
    void **sources = bus->sources;

    switch (param) {
    case 2:
        sources[bus->sourceCount++] = source;
        break;
    default:
        break;
    }
    return 0;
}
