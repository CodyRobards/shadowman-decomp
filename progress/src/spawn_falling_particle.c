f32 random_scaled ( f32 ) ;
void * spawn_particle ( s32 , s32 , char * ) ;
extern char gFallingParticleTag [ ] ;
/* Falling-particle object (same layout update_falling_particle steps):
 * rotation triple at +0x24, scale at +0x4C, life/timer at +0x50/+0x54,
 * type at +0x6C and state at +0x73. */
typedef struct {
unsigned char pad_0 [ 36 ] ;
f32 rotationX ;
f32 rotationY ;
f32 rotationZ ;
unsigned char pad_30 [ 28 ] ;
f32 scale ;
f32 life ;
f32 timer ;
s32 f58 ;
unsigned char pad_5c [ 16 ] ;
s32 type ;
unsigned char pad_70 [ 3 ] ;
s8 state ;
}
FallingParticle ;

/**
 * Spawn one particle from the falling-particle pool at the given position
 * and velocity. If a particle is available, zero its rotation and type,
 * start it in state 0 with life and timer set to a constant, and give it a
 * scale of a random value (scaled by a constant) plus a constant base.
 * Returns the particle, or NULL when the pool is empty.
 */
void * spawn_falling_particle ( void *position , void *velocity ) {
void * particle ;
f32 initialLife ;
f32 scaleRandomRange ;
f32 randomScale ;
f32 particleScale ;
f32 zeroRotation ;
particle = spawn_particle ( (s32) position , (s32) velocity , gFallingParticleTag ) ;
if ( particle ) {
do {
initialLife = * ( ( f32 * ) 0x215C64 ) ;
scaleRandomRange = * ( ( f32 * ) 0x215C68 ) ;
( ( FallingParticle * ) particle ) -> f58 = 0 ;
( ( FallingParticle * ) particle ) -> state = 0 ;
( ( FallingParticle * ) particle ) -> life = initialLife ;
( ( FallingParticle * ) particle ) -> timer = initialLife ;
randomScale = random_scaled ( scaleRandomRange ) ;
particleScale = randomScale + ( * ( ( f32 * ) 0x215C6C ) ) ;
zeroRotation = 0.0f ;
( ( FallingParticle * ) particle ) -> type = 0 ;
( ( FallingParticle * ) particle ) -> rotationZ = 0.0f ;
( ( FallingParticle * ) particle ) -> rotationY = 0.0f ;
}
while ( 0 ) ;
do {
( ( FallingParticle * ) particle ) -> rotationX = zeroRotation ;
( ( FallingParticle * ) particle ) -> scale = particleScale ;
}
while ( 0 ) ;
}
return particle ;
}
