/**
 * Tests whether two 3D points (camera position and a zone trigger's centre) lie within radius of each
 * other. Returns the squared distance between the points when it is less than radius squared (truthy:
 * inside), and 0.0f otherwise; update_object_zone_triggers uses it for sphere zone triggers.
 */
f32 point_within_radius(void *pointA, void *pointB, f32 radius) {
 f32 x = *(f32*)((char*)pointA+0)-*(f32*)((char*)pointB+0);
 f32 y = *(f32*)((char*)pointA+4)-*(f32*)((char*)pointB+4);
 f32 z = *(f32*)((char*)pointA+8)-*(f32*)((char*)pointB+8);
 f32 squaredDistance = x*x + y*y + z*z;
 if (squaredDistance < radius*radius) return squaredDistance;
 return 0.0f;
}
