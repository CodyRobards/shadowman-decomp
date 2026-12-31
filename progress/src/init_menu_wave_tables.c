f32 random_offset(f32);
f32 random_scaled(f32);
extern s32 gMenuWaveHeights[];
extern s32 gMenuWavePhases[];
extern f32 gMenuWaveSpeeds[];
typedef struct { f32 v; } Field_f32;
typedef struct { s32 v; } Field_s32;

/**
 * Initialises the menu backdrop's animated wave tables (4 rows x 32):
 * zeroes gMenuWaveHeights, fills gMenuWavePhases with random phases, and
 * fills gMenuWaveSpeeds with random speeds whose magnitude is boosted by
 * row (row*speedPerRow, or a fixed boost past rowLimit) keeping the random
 * sign. The backdrop drawer derives wave heights from the phases and
 * advances them by speed*delta. Called from init_game_mode.
 */
void init_menu_wave_tables(void) {
 u32 waveRow,waveCol; s32 byteOffset; f32 speed,adjustedSpeed,rowLimit,speedBoost,speedPerRow; f64 two32,d;
 f32 *speedPtr;
 for(waveRow=0;waveRow<4;waveRow++) {
  two32=*(f64*)0x2D7D60;
  rowLimit=*(f32*)0x2D7D68;
  speedBoost=*(f32*)0x2D7D6C;
  speedPerRow=*(f32*)0x2D7D70;
  for(waveCol=0;waveCol<32;waveCol++) {
   byteOffset = (waveCol<<2); byteOffset += (waveRow<<7);
   (((Field_s32 *) ((u8*)gMenuWaveHeights+byteOffset))->v)=0;
   (((Field_f32 *) ((u8*)gMenuWavePhases+byteOffset))->v)=random_scaled(*(f32*)0x2D7D74);
   speed=random_offset(*(f32*)0x2D7D78);
   speedPtr = (f32 *)((u8*)gMenuWaveSpeeds+byteOffset);
   *speedPtr = speed;
   if(speed<0) {
    d=(f64)(s32)waveRow;if((s32)waveRow<0)d+=two32;
    if(rowLimit<(f32)d) {
     d=(f64)(s32)waveRow;if((s32)waveRow<0)d+=two32;adjustedSpeed=speed-speedBoost;
    } else {
     d=(f64)(s32)waveRow;if((s32)waveRow<0)d+=two32;adjustedSpeed=speed-((f32)d*speedPerRow);
    }
   } else {
    d=(f64)(s32)waveRow;if((s32)waveRow<0)d+=two32;
    if(rowLimit<(f32)d) {
     d=(f64)(s32)waveRow;if((s32)waveRow<0)d+=two32;adjustedSpeed=speed+speedBoost;
    } else {
     d=(f64)(s32)waveRow;if((s32)waveRow<0)d+=two32;adjustedSpeed=speed+((f32)d*speedPerRow);
    }
   }
   *speedPtr = adjustedSpeed;
  }
 }
}
