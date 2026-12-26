// Unit:      unsorted/fn_00673000.cpp
// Functions: 0x00673020 to 0x00673850, 10 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/tListBox_Base.h"
#include "unsorted/tTigerQ3Glue.h"
#include "unsorted/tTigerQ3BltPart.h"
#include "unsorted/tGLRectI.h"
#include "unsorted/tGLPixFmt.h"
#include "unsorted/tGLSurface.h"
#include "unsorted/fn_006868b0.h"
#include <string.h>

// HYPOTHESIS: the types of the arguments and of the global byte.
void fn_00673020( void *arg1, int arg2 );
extern unsigned char g_00c6982c;
extern tTigerQ3BltPart g_00c68c68;

// HYPOTHESIS: the arguments' names. The first copies a rectangle of 16-bit pixels to a surface,
// the second a block whose pixels it turns from 555 to 565.
void fn_006731d0( tGLSurface *surface, const tGLRectI *rect, char *bits, int pitch );
void fn_006732d0( char *source, int sourcePitch, char *dest, int destPitch, int width, int height );

// MATCH-ONLY: tGLRectI's mWidth and mHeight, inlined by the original in the functions below; their
// bodies are claimed in unsorted/tGLSurface.cpp.
static inline int fn_RectWidth( const tGLRectI &r )
{
	int width = r.right - r.left;
	return width >= 0 ? width : 0;
}

static inline int fn_RectHeight( const tGLRectI &r )
{
	int height = r.bottom - r.top;
	return height >= 0 ? height : 0;
}

// HYPOTHESIS: a rectangle as the list below holds it: tRect, whose copy (0x006868b0) the original
// calls out of line here. tRect's own is inline in tVisObject.h.
struct fn_00673020_Area
{
	short left;
	short top;
	short right;
	short bottom;

	fn_00673020_Area &operator=( const fn_00673020_Area &other )
	{
		( (fn_006868b0 *)this )->fn_006868b0::fn_006868b0( (const tRect *)&other );
		return *this;
	}
};

// Copies the areas the visual objects report from the blit part's bits to the surface.
// FUNCTION: STARFLEETOP 0x00673020
void fn_00673020( void *arg1, int arg2 )
{
	tGLSurface *surface = (tGLSurface *)arg1;
	if ( !surface || surface->mGetPixFmt().field_0038 != 16 || !surface->mLock() )
		return;

	tGLRectI bounds;
	bounds.left = 0;
	bounds.top = 0;
	bounds.right = fn_RectWidth( surface->mGetBounds() );
	bounds.bottom = fn_RectHeight( surface->mGetBounds() );

	// HYPOTHESIS: slot 32 takes this list; tVisObject.h declares its argument as a rectangle.
	std::vector< fn_00673020_Area > areas;
	for ( tVisObject *child = ( (tObjBase *)arg2 )->field_24; child; child = child->field_04 )
		child->vfunction33( (tRect *)&areas );

	char *bits = g_00c68c68.field_10;
	int pitch = g_00c68c68.field_14;
	for ( std::vector< fn_00673020_Area >::iterator i = areas.begin(); i != areas.end(); ++i )
	{
		tGLRectI r = { i->left, i->top, i->right, i->bottom };
		if ( r.left < bounds.left )		r.left = bounds.left;
		if ( r.top < bounds.top )		r.top = bounds.top;
		if ( r.right > bounds.right )	r.right = bounds.right;
		if ( r.bottom > bounds.bottom )	r.bottom = bounds.bottom;
		if ( r.left < r.right && r.top < r.bottom )
			fn_006731d0( surface, &r, bits, pitch );
	}
	areas.clear();
	surface->mUnlock();
}

// HYPOTHESIS: not exact: the original keeps the source in ebx and the destination in ebp; here VC6
// gives them the other way round. All else is equal.
// FUNCTION: STARFLEETOP 0x006731d0
void fn_006731d0( tGLSurface *surface, const tGLRectI *rect, char *bits, int pitch )
{
	char *dest = (char *)surface->mGetBitsPtr();
	int destPitch = surface->mGetPitch();
	bits += rect->top * pitch + rect->left * 2;
	dest += rect->top * destPitch + rect->left * 2;

	switch ( surface->mGetPixFmt().field_0034 )
	{
		case 3:
			fn_006732d0( bits, pitch, dest, destPitch, fn_RectWidth( *rect ), fn_RectHeight( *rect ) );
			break;
		case 2:
		case 6:
		{
			int width = fn_RectWidth( *rect ) * 2;
			int height = fn_RectHeight( *rect );
			while ( height-- > 0 )
			{
				memcpy( dest, bits, width );
				bits += pitch;
				dest += destPitch;
			}
			break;
		}
	}
}

// MATCH-ONLY: the original's row is hand-written assembly (it saves esi and edi itself), so it is
// inline assembly here. Adding the red and green bits to a pixel moves them up by one.
// HYPOTHESIS: not exact: the original loads the height into eax, tests it there and copies it to
// the row counter with lea ebx, [eax]; here VC6 loads it straight into ebx. All else is equal.
// FUNCTION: STARFLEETOP 0x006732d0
void fn_006732d0( char *source, int sourcePitch, char *dest, int destPitch, int width, int height )
{
	width *= 2;	// in bytes from here on
	if ( width <= 0 )
		return;

	unsigned int lead = ( -( (int)dest & 3 ) ) & 3;
	unsigned int pairs;
	if ( lead > (unsigned int)width )
	{
		lead = width;
		pairs = 0;
		width = 0;
	}
	else
	{
		width -= lead;
		pairs = (unsigned int)width >> 2;
		width -= pairs * 4;	// what is left at the end of a row
	}

	for ( int y = 0; y < height; y++ )
	{
		__asm
		{
			push esi
			push edi
			mov esi, source
			mov edi, dest
			mov eax, lead
			test eax, eax
			je aligned
			mov ax, [esi]
			add esi, 2
			mov edx, eax
			and eax, 0x7fe0
			add eax, edx
			mov [edi], ax
			add edi, 2
		aligned:
			mov ecx, pairs
			test ecx, ecx
			je last
		next:
			mov eax, [esi]
			add esi, 4
			mov edx, eax
			and eax, 0x7fe07fe0
			add eax, edx
			mov [edi], eax
			add edi, 4
			dec ecx
			jne next
		last:
			mov eax, width
			test eax, eax
			je done
			mov ax, [esi]
			mov edx, eax
			and eax, 0x7fe0
			add eax, edx
			mov [edi], ax
		done:
			pop edi
			pop esi
		}
		source += sourcePitch;
		dest += destPitch;
	}
}

// FUNCTION: STARFLEETOP 0x006734b0
void tTigerQ3Glue::fn_006734b0( void *arg1 )
{
	if ( arg1 && field_04[4] && g_00c6982c && field_04[0] )
		fn_00673020( arg1, field_04[0] );
}

// HYPOTHESIS: the type of this global is unknown.
extern char g_00c68ba8;

// HYPOTHESIS: the function answers the address of the global g_00c68ba8.
// FUNCTION: STARFLEETOP 0x00673840
int c_00c68c24_Object::fn_00673840()
{
	return (int)&g_00c68ba8;
}
