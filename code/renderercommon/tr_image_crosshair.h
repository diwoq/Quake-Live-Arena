#ifndef TR_IMAGE_CROSSHAIR_H
#define TR_IMAGE_CROSSHAIR_H

#include "../qcommon/q_shared.h"

#define ROUND_CROSSHAIR_SIZE 256
#define ROUND_CROSSHAIR_RADIUS 28.0f
#define ROUND_CROSSHAIR_CENTER 9.6f
#define ROUND_CROSSHAIR_ALPHA 160

static qboolean R_IsStockCrosshair11( const char *name, const byte *pic, int width, int height ) {
	uint32_t	hash = 2166136261u;
	int			i;

	if ( width != 64 || height != 64 || Q_stricmpn( name, "gfx/2d/crosshair11", 18 ) ) {
		return qfalse;
	}
	for ( i = 0; i < width * height * 4; i++ ) {
		hash = ( hash ^ pic[i] ) * 16777619u;
	}
	return hash == 0x1c892b9eu ? qtrue : qfalse;
}

static qboolean R_RoundCrosshair( const char *name, byte **pic, int *width, int *height ) {
	const float	middle = ROUND_CROSSHAIR_SIZE * 0.5f;
	byte		*out;
	int			x, y;

	if ( !R_IsStockCrosshair11( name, *pic, *width, *height ) ) {
		return qfalse;
	}

	out = ri.Malloc( ROUND_CROSSHAIR_SIZE * ROUND_CROSSHAIR_SIZE * 4 );
	for ( y = 0; y < ROUND_CROSSHAIR_SIZE; y++ ) {
		for ( x = 0; x < ROUND_CROSSHAIR_SIZE; x++ ) {
			const float	dx = x + 0.5f - middle;
			const float	dy = y + 0.5f - middle;
			const float	dist = sqrtf( dx * dx + dy * dy );
			const float	edge = Com_Clamp( 0.0f, 1.0f, ROUND_CROSSHAIR_RADIUS + 0.5f - dist );
			const float	center = Com_Clamp( 0.0f, 1.0f, ROUND_CROSSHAIR_CENTER + 0.5f - dist );
			byte		*texel = out + ( y * ROUND_CROSSHAIR_SIZE + x ) * 4;

			texel[0] = texel[1] = texel[2] = (byte)( 255.0f * center + 0.5f );
			texel[3] = (byte)( ROUND_CROSSHAIR_ALPHA * edge + 0.5f );
		}
	}

	ri.Free( *pic );
	*pic = out;
	*width = *height = ROUND_CROSSHAIR_SIZE;
	return qtrue;
}

#endif
