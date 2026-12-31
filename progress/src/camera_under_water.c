extern float gWaterSurfaceHeightFromCamera;
/**
 * Returns 1 when the camera is under water: the float at absolute address 0x20DEBC (a ROM constant in
 * an unsplit segment) is below gWaterSurfaceHeightFromCamera, the water surface height measured from
 * the camera. Called every frame by the underwater camera-motion/control updates and
 * update_water_effects to switch to underwater behaviour.
 */
int camera_under_water(void) { float waterSurfaceHeightFromCamera = gWaterSurfaceHeightFromCamera; return *(float*)0x20DEBC < waterSurfaceHeightFromCamera; }

