/* Vertex whose colour this light pass bakes into: shadeSaved marks that its
 * original (pre-light) colour word has been stored in gSavedShades. */
typedef struct {
    u8 pad00[3];
    u8 shadeSaved;
    union {
        s32 word;
        u8 c[4];
    } color;
} ShadedVertex;

/* One vertex this light affects, with how strongly (weight). */
typedef struct {
    f32 weight;
    ShadedVertex *vertex;
} LightVertexEntry;

/* Dynamic light: its entry list, overall scale, and colour. */
typedef struct {
    u16 pad00;
    u16 entryCount;
    u8 pad04[0x14];
    f32 scale;
    u8 r, g, b;
    u8 pad1F[0x15];
    LightVertexEntry *entries;
} DynamicLight;

/* Original colour of a vertex before the first light touched it. */
typedef struct {
    ShadedVertex *vertex;
    s32 color;
} SavedShade;

extern SavedShade gSavedShades[];
extern u32 gSavedShadeCount;

/**
 * Adds this light's contribution to each of its vertices' colours. For every
 * entry the contribution per channel is entry weight * light scale * light
 * colour, added to the vertex's current colour bytes and clamped to 0..255.
 * The first time a vertex is shaded, its original colour word is saved in
 * gSavedShades (capped at 4000 entries) so it can be restored afterwards;
 * once the save table is full the remaining entries are skipped.
 */
void apply_light_to_vertices(DynamicLight *light) {
    LightVertexEntry *entry;
    s32 remaining;
    f32 weightScale;
    s32 r, g, b;

    entry = light->entries;
    remaining = light->entryCount;
    if (entry != 0 && remaining != 0) {
        for (remaining--; remaining != -1; remaining--) {
            weightScale = entry->weight * light->scale;
            r = weightScale * light->r;
            g = weightScale * light->g;
            b = weightScale * light->b;
            if (gSavedShadeCount >= 4000) {
                break;
            }
            if (entry->vertex->shadeSaved == 0) {
                gSavedShades[gSavedShadeCount].vertex = entry->vertex;
                gSavedShades[gSavedShadeCount].color = entry->vertex->color.word;
                gSavedShadeCount++;
                entry->vertex->shadeSaved = 1;
            }
            r += entry->vertex->color.c[0];
            g += entry->vertex->color.c[1];
            b += entry->vertex->color.c[2];
            if (r < 0) {
                r = 0;
            } else if (r > 0xFF) {
                r = 0xFF;
            }
            if (g < 0) {
                g = 0;
            } else if (g > 0xFF) {
                g = 0xFF;
            }
            if (b < 0) {
                b = 0;
            } else if (b > 0xFF) {
                b = 0xFF;
            }
            entry->vertex->color.c[0] = r;
            entry->vertex->color.c[1] = g;
            entry->vertex->color.c[2] = b;
            entry++;
        }
    }
}
