f32 sqrtf(f32, f32);

f32 func_802368F0(void *arg0, void *arg1) {
    f32 dx;
    f32 s;
    f32 var_fv1;

    loop_goto_1:
    {
    do { dx = ((f32 *)arg1)[0] - ((f32 *)arg0)[0]; } while (0);
    s = dx * dx + ((f32)(((f32 *)arg1)[2] - ((f32 *)arg0)[2])) * ((f32)(((f32 *)arg1)[2] - ((f32 *)arg0)[2]));
    }
    if (0)
    {
        goto loop_goto_1;
    }
    var_fv1 = -(sqrtf((((f32 *)arg1)[1] - ((f32 *)arg0)[1]), s) * *(f32 *)0x2023DC);
    if (var_fv1 < 0.0f) {
        var_fv1 += *(f32 *)0x2023E0;
    }
    return var_fv1;
}
