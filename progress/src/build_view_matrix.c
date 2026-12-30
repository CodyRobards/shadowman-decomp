extern void *gView;

typedef struct { f32 v; } Field_f32;
typedef struct { s32 v; } Field_s32;
/**
 * Builds the view matrix in outputMatrix from inputMatrix, scaling the translation terms by the
 * current view object's scale field and filling padding terms with zero and one. Returns 1 when the
 * resulting translation components pass the range checks, otherwise 0.
 */
s32 build_view_matrix(void *inputMatrix, void *outputMatrix) {
    void *viewData;
    f32 savedCoordinate;
    f32 translationX;
    f32 lowerBound;
    f32 upperBound;
    void **viewDataAddress;

    viewDataAddress = &gView;

    {
        ((((Field_f32 *) ((char *)(outputMatrix) + 0))->v)) = (f32) ((((Field_f32 *) ((char *)(inputMatrix) + 0))->v));
        do { viewData = (*viewDataAddress); ((((Field_f32 *) ((char *)(outputMatrix) + 4))->v)) = (f32) (((((Field_f32 *) ((char *)(inputMatrix) + 0xC))->v)) * ((((Field_f32 *) ((char *)(viewData) + 0x104))->v))); } while (0);
    }
    savedCoordinate = (f32) ((((Field_f32 *) ((char *)(inputMatrix) + 0x18))->v));
    ((((Field_s32 *) ((char *)(outputMatrix) + 0xC))->v)) = 0;
    ((((Field_f32 *) ((char *)(outputMatrix) + 8))->v)) = savedCoordinate;
    ((((Field_f32 *) ((char *)(outputMatrix) + 0x10))->v)) = (f32) ((((Field_f32 *) ((char *)(inputMatrix) + 4))->v));
    viewData = (*viewDataAddress);
    ((((Field_f32 *) ((char *)(outputMatrix) + 0x14))->v)) = (f32) (((((Field_f32 *) ((char *)(inputMatrix) + 0x10))->v)) * ((((Field_f32 *) ((char *)(viewData) + 0x104))->v)));
    ((((Field_f32 *) ((char *)(outputMatrix) + 0x18))->v)) = (f32) ((((Field_f32 *) ((char *)(inputMatrix) + 0x1C))->v));
    ((((Field_s32 *) ((char *)(outputMatrix) + 0x1C))->v)) = 0;
    ((((Field_f32 *) ((char *)(outputMatrix) + 0x20))->v)) = (f32) ((((Field_f32 *) ((char *)(inputMatrix) + 8))->v));
    viewData = (*viewDataAddress);
    ((((Field_f32 *) ((char *)(outputMatrix) + 0x24))->v)) = (f32) (((((Field_f32 *) ((char *)(inputMatrix) + 0x14))->v)) * ((((Field_f32 *) ((char *)(viewData) + 0x104))->v)));
    ((((Field_f32 *) ((char *)(outputMatrix) + 0x28))->v)) = (f32) ((((Field_f32 *) ((char *)(inputMatrix) + 0x20))->v));
    ((((Field_s32 *) ((char *)(outputMatrix) + 0x2C))->v)) = 0;
    ((((Field_f32 *) ((char *)(outputMatrix) + 0x30))->v)) = (f32) ((((Field_f32 *) ((char *)(inputMatrix) + 0x24))->v));
    lowerBound = *(f32 *)0x200184;
    translationX = *(volatile f32 *)((char *)outputMatrix + 0x30);
    viewData = (*viewDataAddress);
    ((((Field_f32 *) ((char *)(outputMatrix) + 0x34))->v)) = (f32) (((((Field_f32 *) ((char *)(inputMatrix) + 0x28))->v)) * ((((Field_f32 *) ((char *)(viewData) + 0x104))->v)));
    ((((Field_f32 *) ((char *)(outputMatrix) + 0x38))->v)) = (f32) ((((Field_f32 *) ((char *)(inputMatrix) + 0x2C))->v));
    ((((Field_f32 *) ((char *)(outputMatrix) + 0x3C))->v)) = (f32) *(f32 *)0x200188;
    do {
        if (translationX > lowerBound) break;
        upperBound = *(f32 *)0x20018C;
        if (!(translationX < upperBound)) goto remaining;
    } while (0);
    __shared_return_0: return 0;
    remaining:
    savedCoordinate = ((((Field_f32 *) ((char *)(outputMatrix) + 0x34))->v));
    if (!(lowerBound < savedCoordinate) && !(savedCoordinate < upperBound)) {
        savedCoordinate = ((((Field_f32 *) ((char *)(outputMatrix) + 0x38))->v));
        if (!(lowerBound < savedCoordinate) && !(savedCoordinate < upperBound)) {
            return 1;
        }
    }
    goto __shared_return_0;
}



