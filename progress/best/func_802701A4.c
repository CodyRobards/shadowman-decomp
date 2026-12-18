f32 func_802701A4(f32 x, f32 y, f32 z, f32 ox, f32 oy, f32 oz, f32 radius)
{
    f32 r = radius * radius;
    f32 dx = x - ox;
    f32 dy = y - oy;
    f32 dz = z - oz;
    f32 d = dz * dz + (dx * dx + dy * dy);
    if (!(d < r)) d = *(f32 *)0x213F44;
    return d;
}
