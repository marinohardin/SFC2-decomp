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
#include "unsorted/tQBoxRectListEx.h"
#include "unsorted/tEvtMgr.h"
#include <string.h>

// HYPOTHESIS: the types of the arguments and of the global byte.
void fn_00673020( void *arg1, int arg2 );
extern unsigned char g_00c6982c;
extern tTigerQ3BltPart g_00c68c68;
extern tQBoxRectListEx g_00c68c10;

bool fn_0069ac10();
bool fn_0069ac30();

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
// gives them the other way round. All else is equal. Tried: a variable of its own for the source,
// set before or after the destination (45%, 90%); pointers of the loop's own, which give the right
// two registers but load the width in another order (83%); the loop as an inline function (80%).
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
// inline assembly here.

// X86-ASSEMBLY: a port to any other processor must replace this function.
// Does: Copies a rectangle of 16-bit pixels, row by row, and turns each from 5 bits of red,
//   green and blue (555) to 5, 6 and 5 (565): blue stays, red and green move up by one bit,
//   and the new lowest bit of green is 0.
// In: source and dest, the first pixels; sourcePitch and destPitch, the bytes from one row to
//   the next; width and height, in pixels: on the stack (the normal C convention).
// Out: nothing; the pixels at dest.
// Changes: eax, ecx, edx and the flags, as any C function may.
// Uses: x86.
// Replace with: two loops: each pixel p of the source, 16 bits without a sign, becomes (p AND
//   0x7fe0) + p, cut to 16 bits. Read and write the pixels as little-endian numbers. The
//   original does two at a time only for speed.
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

	int rows = height;
	while ( rows-- > 0 )
	{
		__asm
		{
			push esi
			push edi
			// esi = source, edi = dest. One pixel first, if dest is not at an address divisible by 4.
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
			// Two pixels at a time: 0x7fe0 has the bits of red and green; adding them again moves them up.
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
			// One more, if the number of pixels left was odd.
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

// Copies the rectangles of the list from the blit part's bits to the surface.
// FUNCTION: STARFLEETOP 0x006733a0
void fn_006733a0( void *arg1 )
{
	tGLSurface *surface = (tGLSurface *)arg1;
	if ( !surface || surface->mGetPixFmt().field_0038 != 16 || !surface->mLock() )
		return;

	tGLRectI bounds;
	bounds.left = 0;
	bounds.top = 0;
	bounds.right = fn_RectWidth( surface->mGetBounds() );
	bounds.bottom = fn_RectHeight( surface->mGetBounds() );

	char *bits = g_00c68c68.field_10;
	int pitch = g_00c68c68.field_14;
	for ( tGLRectI *i = (tGLRectI *)g_00c68c10.fn_00672a60(); i; i = (tGLRectI *)g_00c68c10.fn_00672a80() )
	{
		tGLRectI r;
		r.left = i->left < bounds.left ? bounds.left : i->left;
		r.top = i->top < bounds.top ? bounds.top : i->top;
		r.right = i->right > bounds.right ? bounds.right : i->right;
		r.bottom = i->bottom > bounds.bottom ? bounds.bottom : i->bottom;
		if ( r.left < r.right && r.top < r.bottom )
			fn_006731d0( surface, &r, bits, pitch );
	}
	surface->mUnlock();
}

// FUNCTION: STARFLEETOP 0x006734b0
void tTigerQ3Glue::fn_006734b0( void *arg1 )
{
	if ( arg1 && field_04[4] && g_00c6982c && field_04[0] )
		fn_00673020( arg1, field_04[0] );
}

// Posts a mouse message as an event: its kind, the position, and the buttons and keys held.
// FUNCTION: STARFLEETOP 0x006734e0
bool tTigerQ3Glue::fn_006734e0( int x, int y, int buttons, int message )
{
	if ( !g_00c6982c )
		return false;

	int flags = 0;
	if ( buttons & 1 )
		flags = 1;
	if ( buttons & 2 )
		flags |= 2;
	if ( buttons & 4 )
		flags |= 4;
	if ( buttons & 8 )
		flags |= 0x100000;
	if ( buttons & 0x10 )
		flags |= 0x20000;

	c_tListBox_Base_Event event;
	switch ( message )
	{
		case 2:
			event.field_00 = 1;
			flags |= 1;
			break;
		case 5:
			event.field_00 = 2;
			flags |= 2;
			break;
		case 8:
			event.field_00 = 3;
			flags |= 4;
			break;
		case 3:
			event.field_00 = 4;
			flags |= 1;
			break;
		case 6:
			event.field_00 = 5;
			flags |= 2;
			break;
		case 9:
			event.field_00 = 6;
			flags |= 4;
			break;
		case 1:
			event.field_00 = 7;
			break;
		default:
			return false;
	}
	event.field_04 = x;
	event.field_08 = y;
	event.field_0C = flags;
	g_00c69828.fn_006932f0( (fn_006932f0_Event *)&event );
	return true;
}

// Posts a key as an event, with the modifier keys held as flags in the key's high bits.
// FUNCTION: STARFLEETOP 0x006735e0
bool tTigerQ3Glue::fn_006735e0( unsigned int key )
{
	if ( !g_00c6982c )
		return false;

	switch ( key )
	{
		case 8:
			key = 8;
			break;
		case 9:
			key = 9;
			break;
		case 0xd:
			key = 0xd;
			break;
		case 0x1b:
			key = 0x1b;
			break;
		case 0x20:
			key = 0x20;
			break;
		case 0x100:
			key = 0xb;
			break;
		case 0x101:
			key = 0xc;
			break;
		case 0x102:
			key = 4;
			break;
		case 0x103:
			key = 1;
			break;
		case 0x10a:
		case 0x10b:
		case 0x10c:
		case 0x10d:
		case 0x10e:
		case 0x10f:
		case 0x110:
		case 0x111:
		case 0x112:
		case 0x113:
		case 0x114:
		case 0x115:
			return false;
		case 0x104:
			key = 0x1c;
			break;
		case 0x105:
			key = 0x1e;
			break;
		case 0x106:
			key = 0x1d;
			break;
		case 0x107:
			key = 0x1f;
			break;
		case 0x108:
			key = 5;
			break;
		case 0x109:
			key = 0x7f;
			break;
	}
	if ( fn_0069ac10() )
		key |= 0x100000;
	if ( fn_0069ac30() )
		key |= 0x20000;

	c_tListBox_Base_Event event;
	event.field_00 = 8;
	event.field_04 = key;
	g_00c69828.fn_006932f0( (fn_006932f0_Event *)&event );
	return true;
}

// HYPOTHESIS: the type of this global is unknown.
extern char g_00c68ba8;

// HYPOTHESIS: the function answers the address of the global g_00c68ba8.
// FUNCTION: STARFLEETOP 0x00673840
int c_00c68c24_Object::fn_00673840()
{
	return (int)&g_00c68ba8;
}

void fn_0069aa10( int param_1 );

// FUNCTION: STARFLEETOP 0x00673850
void fn_00673850()
{
	fn_0069aa10( -1 );
}
