extern int gCurrentModelColor;
typedef struct { char pad[0x28]; int *p; char pad2[0xE]; unsigned short n; } S;
/**
 * Writes the current model color word (gCurrentModelColor) into the second word of each of the model's n
 * vertex/color pairs, starting at the pair pointer at +0x28 and advancing two words per entry.
 */
void apply_model_color(S *model) {
    unsigned index;
    int *entry = model->p;
    for (index = 0; index < model->n; index++) {
        entry[1] = gCurrentModelColor;
        entry += 2;
    }
}

