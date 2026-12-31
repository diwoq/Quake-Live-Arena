/*
===========================================================================
Copyright (C) 2026 Quake Zero contributors

This file is part of Quake Zero, a modified version of the Quake III Arena
source code.

Quake Zero is free software; you can redistribute it and/or modify it under
the terms of the GNU General Public License as published by the Free
Software Foundation; either version 2 of the License, or (at your option)
any later version.
===========================================================================
*/
#ifndef TR_IMAGE_ICON_H
#define TR_IMAGE_ICON_H

#include "tr_simd.h"

#define ICON_SIDE		256
#define ICON_ROUNDS		7
#define ICON_SMOOTHING	3
#define ICON_SPEED		0.22f
#define ICON_CONTRAST	1.5f
#define ICON_SOLID		24
#define ICON_VERSION	2

#define RING_ANGLES		360
#define RING_TURNS		4
#define RING_REACH		3
#define RING_SLACK		0.05f
#define RING_INNER		16
#define RING_FADE		4

typedef struct {
	int		width, height;
	int		factor;
	int		stride;
	float	rest[ICON_SIDE * ICON_SIDE / 4];
	float	line[ICON_SIDE / 2 + 3];
	float	wide[( ICON_SIDE / 2 + 3 ) * ICON_SIDE];
	float	soft[4][4], sharp[4][4];
	float	*big, *other, *low, *high, *middle, *gain;
} iconWork_t;

static qboolean R_IsIcon( const char *name ) {
	static const char *starts[] = {
		"icons/", "menu/medals/medal_", "menu/icons/", "gfx/2d/powerup/", "gfx/2d/flag_status/", "gfx/2d/dom_point/",
		"gfx/2d/har/", "gfx/2d/race/", "gfx/2d/quad_hog/", "gfx/2d/numbers/", "sprites/friend", "sprites/foe",
		"sprites/flagcarrier", "sprites/frozen", "sprites/balloon"
	};
	int i;

	for ( i = 0; i < (int)ARRAY_LEN( starts ); i++ ) {
		if ( !Q_stricmpn( name, starts[i], (int)strlen( starts[i] ) ) ) {
			return qtrue;
		}
	}
	return qfalse;
}

static float R_IconCurve( float t, float b, float c ) {
	t = fabsf( t );
	if ( t < 1.0f ) {
		return ( ( 12 - 9 * b - 6 * c ) * t * t * t + ( -18 + 12 * b + 6 * c ) * t * t + ( 6 - 2 * b ) ) / 6;
	}
	if ( t < 2.0f ) {
		return ( ( -b - 6 * c ) * t * t * t + ( 6 * b + 30 * c ) * t * t + ( -12 * b - 48 * c ) * t + ( 8 * b + 24 * c ) ) / 6;
	}
	return 0.0f;
}

static void R_IconEnlarge( iconWork_t *w, const float *from, float weights[4][4], float *to, qboolean add ) {
	const int	bigWidth = w->width * w->factor;
	int			x, y, p, k;

	for ( y = 0; y < w->height; y++ ) {
		float *row = w->wide + y * bigWidth;
		float *line = w->line + 2;

		Com_Memcpy( line, from + y * w->width, w->width * sizeof( float ) );
		line[-2] = line[-1] = line[0];
		line[w->width] = line[w->width - 1];
		for ( p = 0; p < w->factor; p++ ) {
			int first = p * 2 + 1 < w->factor ? -2 : -1;

			for ( x = 0; x < w->width; x++ ) {
				const float *at = line + x + first;
				float next = x + first + 3 > w->width ? line[w->width] : at[3];

				row[x * w->factor + p] = at[0] * weights[p][0] + at[1] * weights[p][1] + at[2] * weights[p][2] + next * weights[p][3];
			}
		}
	}
	for ( y = 0; y < w->height * w->factor; y++ ) {
		const float	*rows[4];
		float		*out = to + ( y + 1 ) * w->stride + 1;
		const float	*weight = weights[y % w->factor];
		int			first = y / w->factor + ( ( y % w->factor ) * 2 + 1 < w->factor ? -2 : -1 );

		for ( k = 0; k < 4; k++ ) {
			int at = first + k;

			at = at < 0 ? 0 : at >= w->height ? w->height - 1 : at;
			rows[k] = w->wide + at * bigWidth;
		}
		x = 0;
#ifdef USE_SIMD
		for ( ; x + 4 <= bigWidth; x += 4 ) {
			simd4f_t v = add ? S4_Load( out + x ) : S4_Set1( 0.0f );

			for ( k = 0; k < 4; k++ ) {
				v = S4_Add( v, S4_Mul( S4_Load( rows[k] + x ), S4_Set1( weight[k] ) ) );
			}
			S4_Store( out + x, v );
		}
#endif
		for ( ; x < bigWidth; x++ ) {
			float v = rows[0][x] * weight[0] + rows[1][x] * weight[1] + rows[2][x] * weight[2] + rows[3][x] * weight[3];

			out[x] = add ? out[x] + v : v;
		}
	}
}

static void R_IconSmooth( iconWork_t *w ) {
	const int	bigWidth = w->width * w->factor, bigHeight = w->height * w->factor, stride = w->stride;
	float		*swap;
	int			x, y;

	for ( y = 1; y <= bigHeight; y++ ) {
		w->big[y * stride] = w->big[y * stride + 1];
		w->big[y * stride + bigWidth + 1] = w->big[y * stride + bigWidth];
	}
	Com_Memcpy( w->big, w->big + stride, stride * sizeof( float ) );
	Com_Memcpy( w->big + ( bigHeight + 1 ) * stride, w->big + bigHeight * stride, stride * sizeof( float ) );

	for ( y = 1; y <= bigHeight; y++ ) {
		const float	*row = w->big + y * stride + 1, *above = row - stride, *below = row + stride;
		float		*out = w->other + y * stride + 1;

		x = 0;
#ifdef USE_SIMD
		for ( ; x + 4 <= bigWidth; x += 4 ) {
			simd4f_t	half = S4_Set1( 0.5f ), middle = S4_Load( row + x ), twice = S4_Add( middle, middle );
			simd4f_t	left = S4_Load( row + x - 1 ), right = S4_Load( row + x + 1 );
			simd4f_t	up = S4_Load( above + x ), down = S4_Load( below + x );
			simd4f_t	dx = S4_Mul( S4_Sub( right, left ), half );
			simd4f_t	dy = S4_Mul( S4_Sub( down, up ), half );
			simd4f_t	dxx = S4_Sub( S4_Add( right, left ), twice );
			simd4f_t	dyy = S4_Sub( S4_Add( down, up ), twice );
			simd4f_t	dxy = S4_Mul( S4_Add( S4_Sub( S4_Load( below + x + 1 ), S4_Load( below + x - 1 ) ),
							S4_Sub( S4_Load( above + x - 1 ), S4_Load( above + x + 1 ) ) ), half );
			simd4f_t	bend = S4_Add( S4_Mul( S4_Mul( dxx, dy ), dy ), S4_Mul( S4_Mul( dyy, dx ), dx ) );
			simd4f_t	slope = S4_Add( S4_Add( S4_Mul( dx, dx ), S4_Mul( dy, dy ) ), S4_Set1( 0.00001f ) );

			bend = S4_Sub( bend, S4_Mul( S4_Mul( dxy, dx ), dy ) );
			slope = S4_InverseSqrt( slope );
			S4_Store( out + x, S4_Add( middle, S4_Mul( S4_Mul( bend, S4_Set1( ICON_SPEED ) ), S4_Mul( slope, slope ) ) ) );
		}
#endif
		for ( ; x < bigWidth; x++ ) {
			float dx = ( row[x + 1] - row[x - 1] ) * 0.5f;
			float dy = ( below[x] - above[x] ) * 0.5f;
			float dxx = row[x + 1] - 2.0f * row[x] + row[x - 1];
			float dyy = below[x] - 2.0f * row[x] + above[x];
			float dxy = ( below[x + 1] - below[x - 1] - above[x + 1] + above[x - 1] ) * 0.25f;

			out[x] = row[x] + ICON_SPEED * ( dxx * dy * dy - 2.0f * dxy * dx * dy + dyy * dx * dx ) / ( dx * dx + dy * dy + 0.00001f );
		}
	}
	swap = w->big;
	w->big = w->other;
	w->other = swap;
}

static void R_IconMatch( iconWork_t *w, const float *wanted ) {
	const float	scale = 1.0f / ( w->factor * w->factor );
	int			x, y, i, j;

	for ( y = 0; y < w->height; y++ ) {
		for ( x = 0; x < w->width; x++ ) {
			float sum = 0.0f;

			for ( j = 0; j < w->factor; j++ ) {
				const float *row = w->big + ( y * w->factor + j + 1 ) * w->stride + x * w->factor + 1;

				for ( i = 0; i < w->factor; i++ ) {
					sum += row[i];
				}
			}
			w->rest[y * w->width + x] = wanted[y * w->width + x] - sum * scale;
		}
	}
	R_IconEnlarge( w, w->rest, w->soft, w->big, qtrue );
}

static void R_IconLimits( iconWork_t *w, const float *from, float *scratch ) {
	const int	size = w->width * w->height;
	float		*low = scratch, *high = scratch + size, *softLow = scratch + size * 2, *softHigh = scratch + size * 3;
	const int	total = w->stride * ( w->height * w->factor + 2 );
	int			x, y, i, j, pass, n;

	for ( pass = 0; pass < 2; pass++ ) {
		for ( y = 0; y < w->height; y++ ) {
			for ( x = 0; x < w->width; x++ ) {
				float a = pass ? 0.0f : 2.0f, b = pass ? 0.0f : -1.0f;

				for ( j = -1; j <= 1; j++ ) {
					for ( i = -1; i <= 1; i++ ) {
						int atX = x + i < 0 ? 0 : x + i >= w->width ? w->width - 1 : x + i;
						int atY = y + j < 0 ? 0 : y + j >= w->height ? w->height - 1 : y + j;
						int at = atY * w->width + atX;

						if ( pass ) {
							a += low[at] * ( 1.0f / 9.0f );
							b += high[at] * ( 1.0f / 9.0f );
						} else {
							a = MIN( a, from[at] );
							b = MAX( b, from[at] );
						}
					}
				}
				( pass ? softLow : low )[y * w->width + x] = a;
				( pass ? softHigh : high )[y * w->width + x] = b;
			}
		}
	}
	R_IconEnlarge( w, low, w->soft, w->low, qfalse );
	R_IconEnlarge( w, high, w->soft, w->high, qfalse );
	R_IconEnlarge( w, softLow, w->soft, w->middle, qfalse );
	R_IconEnlarge( w, softHigh, w->soft, w->gain, qfalse );
	for ( n = 0; n < total; n++ ) {
		float reach = ( w->gain[n] - w->middle[n] - 0.08f ) * ( 1.0f / 0.3f );

		reach = reach < 0.0f ? 0.0f : reach > 1.0f ? 1.0f : reach;
		w->middle[n] = ( w->gain[n] + w->middle[n] ) * 0.5f;
		w->gain[n] = 1.0f + ( ICON_CONTRAST - 1.0f ) * reach * reach * ( 3.0f - 2.0f * reach );
	}
}

static void R_IconContrast( iconWork_t *w, qboolean stretch ) {
	const int	bigWidth = w->width * w->factor;
	int			x, y;

	for ( y = 1; y <= w->height * w->factor; y++ ) {
		const int	at = y * w->stride + 1;
		float		*big = w->big + at;
		const float	*low = w->low + at, *high = w->high + at, *middle = w->middle + at, *gain = w->gain + at;

		x = 0;
#ifdef USE_SIMD
		for ( ; x + 4 <= bigWidth; x += 4 ) {
			simd4f_t v = S4_Load( big + x );

			if ( stretch ) {
				simd4f_t center = S4_Load( middle + x );

				v = S4_Add( center, S4_Mul( S4_Sub( v, center ), S4_Load( gain + x ) ) );
			}
			S4_Store( big + x, S4_Min( S4_Max( v, S4_Load( low + x ) ), S4_Load( high + x ) ) );
		}
#endif
		for ( ; x < bigWidth; x++ ) {
			float v = stretch ? middle[x] + ( big[x] - middle[x] ) * gain[x] : big[x];

			v = v < low[x] ? low[x] : v;
			big[x] = v > high[x] ? high[x] : v;
		}
	}
}

static void R_IconFillColors( const byte *pic, int width, int height, float *colors, byte *known ) {
	const int	size = width * height;
	int			i, c, x, y, pass, left = 0;

	for ( i = 0; i < size; i++ ) {
		known[i] = pic[i * 4 + 3] >= ICON_SOLID;
		left += !known[i];
		for ( c = 0; c < 3; c++ ) {
			colors[size * c + i] = pic[i * 4 + c] / 255.0f;
		}
	}
	for ( pass = 1; left && left < size && pass < 250; pass++ ) {
		for ( y = 0; y < height; y++ ) {
			for ( x = 0; x < width; x++ ) {
				const int	at = y * width + x;
				const int	from[4] = { x ? at - 1 : -1, x < width - 1 ? at + 1 : -1, y ? at - width : -1, y < height - 1 ? at + width : -1 };
				float		sum[3] = { 0.0f, 0.0f, 0.0f };
				int			count = 0;

				if ( known[at] ) {
					continue;
				}
				for ( i = 0; i < 4; i++ ) {
					if ( from[i] >= 0 && known[from[i]] && known[from[i]] <= pass ) {
						for ( c = 0; c < 3; c++ ) {
							sum[c] += colors[size * c + from[i]];
						}
						count++;
					}
				}
				if ( count ) {
					for ( c = 0; c < 3; c++ ) {
						colors[size * c + at] = sum[c] / count;
					}
					known[at] = (byte)( pass + 1 );
					left--;
				}
			}
		}
	}
}

typedef struct {
	float	raw[ICON_SIDE][4][RING_ANGLES];
	float	even[ICON_SIDE][4][RING_ANGLES];
	float	turns[ICON_SIDE][4][RING_TURNS][2];
	float	wave[RING_TURNS][RING_ANGLES][2];
	float	keep[ICON_SIDE], weight[ICON_SIDE];
} iconRings_t;

static qboolean R_IconRingIsEven( const iconRings_t *g, int count, int r ) {
	int c, a, k;

	for ( c = 0; c < 4; c++ ) {
		for ( a = 0; a < RING_ANGLES; a++ ) {
			float low = g->even[r][c][a], high = low;

			for ( k = MAX( r - RING_REACH, 0 ); k <= MIN( r + RING_REACH, count - 1 ); k++ ) {
				low = MIN( low, g->even[k][c][a] );
				high = MAX( high, g->even[k][c][a] );
			}
			if ( g->raw[r][c][a] < low - RING_SLACK || g->raw[r][c][a] > high + RING_SLACK ) {
				return qfalse;
			}
		}
	}
	return qtrue;
}

static void R_IconRoundRings( byte *pic, int width, int height ) {
	const float	centerX = ( width - 1 ) * 0.5f, centerY = ( height - 1 ) * 0.5f;
	const int	count = MIN( width, height ) - 1;
	iconRings_t	*g;
	float		most = 0.0f;
	int			x, y, r, c, a, k;

	if ( count > ICON_SIDE || count <= RING_INNER ) {
		return;
	}
	g = (iconRings_t *)ri.Malloc( sizeof( *g ) );
	for ( k = 0; k < RING_TURNS; k++ ) {
		for ( a = 0; a < RING_ANGLES; a++ ) {
			g->wave[k][a][0] = (float)cos( k * a * 2.0 * M_PI / RING_ANGLES );
			g->wave[k][a][1] = (float)sin( k * a * 2.0 * M_PI / RING_ANGLES );
		}
	}
	for ( r = 0; r < count; r++ ) {
		for ( a = 0; a < RING_ANGLES; a++ ) {
			const float	atX = centerX + r * 0.5f * g->wave[1][a][0], atY = centerY + r * 0.5f * g->wave[1][a][1];
			const int	left = MIN( MAX( (int)atX, 0 ), width - 2 ), top = MIN( MAX( (int)atY, 0 ), height - 2 );
			const float	u = atX - left, v = atY - top;
			const float	part[4] = { ( 1.0f - u ) * ( 1.0f - v ), u * ( 1.0f - v ), ( 1.0f - u ) * v, u * v };
			float		sum[4] = { 0.0f, 0.0f, 0.0f, 0.0f };

			for ( k = 0; k < 4; k++ ) {
				const byte	*from = pic + ( ( top + ( k >> 1 ) ) * width + left + ( k & 1 ) ) * 4;
				const float	alpha = part[k] * from[3] * ( 1.0f / 255.0f );

				for ( c = 0; c < 3; c++ ) {
					sum[c] += alpha * from[c] * ( 1.0f / 255.0f );
				}
				sum[3] += alpha;
			}
			for ( c = 0; c < 4; c++ ) {
				g->raw[r][c][a] = sum[c];
			}
		}
		for ( c = 0; c < 4; c++ ) {
			for ( k = 0; k < RING_TURNS; k++ ) {
				float re = 0.0f, im = 0.0f;

				for ( a = 0; a < RING_ANGLES; a++ ) {
					re += g->raw[r][c][a] * g->wave[k][a][0];
					im += g->raw[r][c][a] * g->wave[k][a][1];
				}
				g->turns[r][c][k][0] = re * ( k ? 2.0f : 1.0f ) / RING_ANGLES;
				g->turns[r][c][k][1] = im * ( k ? 2.0f : 1.0f ) / RING_ANGLES;
			}
			for ( a = 0; a < RING_ANGLES; a++ ) {
				float sum = 0.0f;

				for ( k = 0; k < RING_TURNS; k++ ) {
					sum += g->turns[r][c][k][0] * g->wave[k][a][0] + g->turns[r][c][k][1] * g->wave[k][a][1];
				}
				g->even[r][c][a] = sum;
			}
		}
	}
	for ( r = 0; r < count; r++ ) {
		g->weight[r] = r >= RING_INNER && R_IconRingIsEven( g, count, r ) ? 1.0f : 0.0f;
	}
	for ( r = 0; r < count; r++ ) {
		g->keep[r] = 1.0f;
		for ( k = MAX( r - RING_FADE, 0 ); k <= MIN( r + RING_FADE, count - 1 ); k++ ) {
			g->keep[r] = MIN( g->keep[r], g->weight[k] );
		}
	}
	for ( r = 0; r < count; r++ ) {
		g->weight[r] = 0.0f;
		for ( k = r - RING_FADE; k <= r + RING_FADE; k++ ) {
			g->weight[r] += g->keep[MIN( MAX( k, 0 ), count - 1 )] / ( RING_FADE * 2 + 1 );
		}
		most = MAX( most, g->weight[r] );
	}
	for ( y = 0; y < height && most > 0.0f; y++ ) {
		for ( x = 0; x < width; x++ ) {
			const float	dx = x - centerX, dy = y - centerY;
			const float	away = sqrtf( dx * dx + dy * dy ), at = away * 2.0f;
			const float	part = at - (int)at;
			byte		*to = pic + ( y * width + x ) * 4;
			float		mix, turn[RING_TURNS][2], color[4];

			r = (int)at;
			if ( r < 1 || r >= count - 1 ) {
				continue;
			}
			mix = g->weight[r] + ( g->weight[r + 1] - g->weight[r] ) * part;
			if ( mix <= 0.0f ) {
				continue;
			}
			turn[0][0] = 1.0f;
			turn[0][1] = 0.0f;
			for ( k = 1; k < RING_TURNS; k++ ) {
				turn[k][0] = ( turn[k - 1][0] * dx - turn[k - 1][1] * dy ) / away;
				turn[k][1] = ( turn[k - 1][1] * dx + turn[k - 1][0] * dy ) / away;
			}
			for ( c = 3; c >= 0; c-- ) {
				const float	was = to[c] * ( 1.0f / 255.0f ) * ( c < 3 ? to[3] * ( 1.0f / 255.0f ) : 1.0f );
				float		sum = 0.0f;

				for ( k = 0; k < RING_TURNS; k++ ) {
					const float *in = g->turns[r][c][k], *out = g->turns[r + 1][c][k];

					sum += ( in[0] + ( out[0] - in[0] ) * part ) * turn[k][0] + ( in[1] + ( out[1] - in[1] ) * part ) * turn[k][1];
				}
				color[c] = was + ( sum - was ) * mix;
			}
			color[3] = MIN( MAX( color[3], 0.0f ), 1.0f );
			if ( color[3] > 1.0f / 255.0f ) {
				for ( c = 0; c < 3; c++ ) {
					to[c] = (byte)( MIN( MAX( color[c] / color[3], 0.0f ), 1.0f ) * 255.0f + 0.5f );
				}
			}
			to[3] = (byte)( color[3] * 255.0f + 0.5f );
		}
	}
	ri.Free( g );
}

static byte *R_EnlargeIcon( const byte *pic, int *width, int *height, int factor ) {
	iconWork_t	*w;
	float		*planes, *parts, *scratch;
	byte		*out;
	int			size, bigWidth, bigHeight, total, c, i, k, x, y;

	size = *width * *height;
	bigWidth = *width * factor;
	bigHeight = *height * factor;
	total = ( bigWidth + 2 ) * ( bigHeight + 2 );
	w = (iconWork_t *)ri.Malloc( sizeof( *w ) );
	planes = (float *)ri.Malloc( ( total * 6 + size * 8 ) * sizeof( float ) );
	out = (byte *)ri.Malloc( bigWidth * bigHeight * 4 + sizeof( int ) );
	Com_Memset( planes, 0, total * 6 * sizeof( float ) );
	w->width = *width;
	w->height = *height;
	w->factor = factor;
	w->stride = bigWidth + 2;
	w->big = planes;
	w->other = planes + total;
	w->low = planes + total * 2;
	w->high = planes + total * 3;
	w->middle = planes + total * 4;
	w->gain = planes + total * 5;
	parts = planes + total * 6;
	scratch = parts + size * 4;

	for ( i = 0; i < factor; i++ ) {
		float at = ( i + 0.5f ) / factor - 0.5f;

		at = at < 0.0f ? at + 1.0f : at;
		for ( k = 0; k < 4; k++ ) {
			w->soft[i][k] = R_IconCurve( at - ( k - 1 ), 1.0f, 0.0f );
			w->sharp[i][k] = R_IconCurve( at - ( k - 1 ), 1.0f / 3.0f, 1.0f / 3.0f );
		}
	}
	R_IconFillColors( pic, *width, *height, parts, (byte *)scratch );
	for ( i = 0; i < size; i++ ) {
		parts[size * 3 + i] = pic[i * 4 + 3] / 255.0f;
	}
	for ( c = 0; c < 4; c++ ) {
		const float	*part = parts + size * c;
		float		low = part[0], high = part[0];

		for ( i = 1; i < size; i++ ) {
			low = MIN( low, part[i] );
			high = MAX( high, part[i] );
		}
		if ( high - low < 1.0f / 128.0f ) {
			for ( i = 0; i < bigWidth * bigHeight; i++ ) {
				out[i * 4 + c] = (byte)( low * 255.0f + 0.5f );
			}
			continue;
		}
		R_IconLimits( w, part, scratch );
		R_IconEnlarge( w, part, w->sharp, w->big, qfalse );
		for ( i = 0; i < ICON_ROUNDS; i++ ) {
			for ( k = 0; k < ICON_SMOOTHING; k++ ) {
				R_IconSmooth( w );
			}
			R_IconContrast( w, qtrue );
			R_IconMatch( w, part );
			R_IconContrast( w, qfalse );
		}
		for ( y = 0; y < bigHeight; y++ ) {
			const float *row = w->big + ( y + 1 ) * w->stride + 1;

			for ( x = 0; x < bigWidth; x++ ) {
				out[( y * bigWidth + x ) * 4 + c] = (byte)( row[x] * 255.0f + 0.5f );
			}
		}
	}
	ri.Free( planes );
	ri.Free( w );
	R_IconRoundRings( out, bigWidth, bigHeight );
	*width = bigWidth;
	*height = bigHeight;
	return out;
}

static qboolean R_SharpenIcon( byte **pic, int *width, int *height ) {
	const int	side = MAX( *width, *height ), bytes = *width * *height * 4;
	const int	factor = side <= ICON_SIDE / 4 ? 4 : 2;
	const int	bigBytes = bytes * factor * factor, version = ICON_VERSION;
	unsigned	key = 2166136261u;
	char		file[MAX_QPATH];
	byte		*big, *saved = NULL;
	int			i;

	if ( side > ICON_SIDE / 2 || MIN( *width, *height ) < 8 ) {
		return qfalse;
	}
	for ( i = 0; i < bytes; i++ ) {
		key = ( key ^ ( *pic )[i] ) * 16777619u;
	}
	Com_sprintf( file, sizeof( file ), "icons/%ix%i-%08x.raw", *width, *height, key );
	if ( ri.FS_ReadCacheFile( file, (void **)&saved ) == bigBytes + (int)sizeof( version ) && saved &&
		!memcmp( saved + bigBytes, &version, sizeof( version ) ) ) {
		big = (byte *)ri.Malloc( bigBytes );
		Com_Memcpy( big, saved, bigBytes );
		*width *= factor;
		*height *= factor;
	} else {
		big = R_EnlargeIcon( *pic, width, height, factor );
		Com_Memcpy( big + bigBytes, &version, sizeof( version ) );
		ri.FS_WriteCacheFile( file, big, bigBytes + (int)sizeof( version ) );
	}
	if ( saved ) {
		ri.FS_FreeFile( saved );
	}
	ri.Free( *pic );
	*pic = big;
	return qtrue;
}

#endif
