typedef struct { char b[28]; short s; } S;
extern S gActionButtonPresets[];
extern S gActionButtonMap;
f32 func_802DB218(f32 arg0) {
    gActionButtonMap = gActionButtonPresets[(s32)arg0];
    return arg0;
}

