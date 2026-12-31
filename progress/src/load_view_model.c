typedef struct { char pad00[0x30]; f32 scale; char pad34[0x30]; void *shape; int unk68; char pad6C[0x14]; int loadedObject; } ViewModelState;
extern char gAnimationArchive[];
extern ViewModelState gViewModelState;
extern int gTextureLookupResult;
extern int gLoadedObject;
extern int gViewModelActive;
int lookup_texture_entry(void *, s16);
void *load_shape(void *, s16);

/**
 * Set up the view model for a level from its texture and shape indices
 * (the +0x10/+0x12 fields of the level entry, passed by load_level;
 * its +0xC archive argument is not used here, gAnimationArchive is).
 * If either index is -1 there is no view model: clear gViewModelActive
 * so draw_view_model skips it. Otherwise look up the texture object,
 * load the shape, and fill gViewModelState: the shape record (with flag
 * bit 3 at shape+0x3C cleared), the zeroed unk68 field, the loaded
 * object copied from gTextureLookupResult, and the model scale from a
 * ROM float constant.
 */
void load_view_model(int levelArchive, s16 textureIndex, s16 shapeIndex) {
    void *shape;
    if (textureIndex == -1 || shapeIndex == -1) {
        gViewModelActive = 0;
        return;
    }
    {
        int textureObject = lookup_texture_entry(gAnimationArchive, textureIndex);
        gTextureLookupResult = textureObject;
        gLoadedObject = textureObject;
    }
    shape = load_shape(gAnimationArchive, shapeIndex);
    gViewModelState.shape = shape;
    ((u16 *)shape)[0x1E] &= 0xFFF7;
    gViewModelState.unk68 = 0;
    gViewModelState.loadedObject = gTextureLookupResult;
    gViewModelState.scale = *(f32 *)0x20E1D0;
}
