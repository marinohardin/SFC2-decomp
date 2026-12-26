#define tScrollText_Base_INLINE_DTOR	// MATCH-ONLY: see unsorted/tScrollText_Base.h
#include "unsorted/tState_Namespace_ScrollText__tScrollText_SFC.h"
#include "unsorted/tHUDText_SFC.h"
#include "unsorted/tGLPixFmt.h"
#include "unsorted/tGLSurface.h"

// FUNCTION: STARFLEETOP 0x0050b3dc
void tState_Namespace_ScrollText::tScrollText_SFC::vfunction11( float param_1 )
{
	field_2c = param_1 * 0.04;
	vfunction12();
}

extern float g_008586d4;

// FUNCTION: STARFLEETOP 0x0050b3f1
void tState_Namespace_ScrollText::tScrollText_SFC::vfunction12()
{
	field_28 = ( 50.0 - g_008586d4 ) * field_2c;
}

// FUNCTION: STARFLEETOP 0x0050b404
// FUNCTION: STARFLEETOP 0x0050b420
tState_Namespace_ScrollText::tScrollText_SFC::~tScrollText_SFC()
{
	if( field_40 )
		field_40->vfunction11();
	while( field_04 )
		// HYPOTHESIS: the linker folded this class's copy with tHUDText_SFC's (both use the
		// list at +0x4 and +0x8); the call names the one the symbol table has.
		( (tState_Namespace_HUDText::tHUDText_SFC*) this )->fn_0050b4d9();
}

// HYPOTHESIS: 0x005380e3 finds or makes the font of this name.
tBitmapFontEx* fn_005380e3( const char* name );
tBitmapFontEx* fn_005380dd();

// FUNCTION: STARFLEETOP 0x0050b48d
bool tState_Namespace_ScrollText::tScrollText_SFC::fn_0050b48d()
{
	if( !field_3c )
	{
		if( field_40 )
		{
			return true;
		}
		else
		{
			field_40 = fn_005380e3( "Arial8" );
			if( !field_40 )
			{
				field_40 = fn_005380dd();
				if( field_40 )
					field_40->vfunction10();
			}
			if( field_40 )
			{
				field_3c = false;
				return true;
			}
			else
			{
				field_3c = true;
				return false;
			}
		}
	}
	else
	{
		return false;
	}
}

extern double g_00c7c150;	// HYPOTHESIS: the game clock
extern bool g_00968fa8;

// HYPOTHESIS: a line of the list at +0x04, with the members slot 8 reads.
struct fn_0050b505_Line
{
	fn_0050b505_Line*	field_00;	// the next line
	long	field_04;
	long	field_08;
	long	field_0c;	// the height
	long	field_10;
	long	field_14;
	double	field_18;
	double	field_20;
	float	field_28;
};

// Removes the first line of the list and frees its text. HUD text and scrolling text share this
// copy; the list is at +0x4 and +0x8 in both.
namespace tState_Namespace_HUDText
{
// FUNCTION: STARFLEETOP 0x0050b4d9
void tHUDText_SFC::fn_0050b4d9()
{
	fn_0050b505_Line* line = (fn_0050b505_Line*) field_4;
	if( line )
	{
		fn_0050b505_Line* next = line->field_00;
		field_4 = (long) next;
		if( field_8 == (long) line )
			field_8 = (long) next;
		if( line->field_08 )
			delete (void*) line->field_08;
		delete line;
	}
}
}

// MATCH-ONLY: the double 'time' sets ecx for 0x0050b4d9 after delta's store (0x0050b5c3), and the
// first loop's own variable 'moved' makes the sum at 0x0050b622 load the line's height before it
// adds the spacing; with 'line' in both loops the compiler does the reverse.
// FUNCTION: STARFLEETOP 0x0050b505
void tState_Namespace_ScrollText::tScrollText_SFC::vfunction9( tGLSurface* surface )
{
	if( fn_0050b48d() && field_04 )
	{
		if( surface->mLock() )
		{
			field_30 = surface->mGetPixFmt().field_0038;
			field_34 = surface->mGetPitch();
			field_38 = (long) surface->mGetBitsPtr();
			long spacing = field_40->vfunction5() / 3;

			if( field_20 == 0.0 )
			{
				// MATCH-ONLY: the volatile read keeps the load of field_04 after the clock's; without
				// it the compiler moves that load above the branch.
				float elapsed = g_00968fa8 ? ( (fn_0050b505_Line*) field_04 )->field_28
					: (volatile double&) g_00c7c150 - ( (fn_0050b505_Line*) field_04 )->field_20;
				if( elapsed > field_28 )
					field_20 = g_00c7c150;
			}

			fn_0050b505_Line* line;
			if( field_20 != 0.0 )
			{
				double time = g_00c7c150 - field_20;
				float delta = time;
				field_20 = 0.0;
				// HYPOTHESIS: the linker folded this class's copy with tHUDText_SFC's, as in the
				// destructor.
				( (tState_Namespace_HUDText::tHUDText_SFC*) this )->fn_0050b4d9();
				if( field_04 )
					( (fn_0050b505_Line*) field_04 )->field_20 = g_00c7c150;
				for( fn_0050b505_Line* moved = (fn_0050b505_Line*) field_04; moved; moved = moved->field_00 )
					moved->field_18 -= delta;
			}

			long x = field_0c;
			long y = field_10;
			for( line = (fn_0050b505_Line*) field_04; line; line = line->field_00 )
			{
				if( line->field_0c + y >= field_18 )
				{
					if( field_20 == 0.0 )
						field_20 = g_00c7c150;
					break;
				}
				if( line->field_0c + y >= field_10 )
					fn_0050b678( surface, x, y, line );
				y += line->field_0c + spacing;
				if( y >= field_18 )
				{
					if( field_20 == 0.0 )
						field_20 = g_00c7c150;
					break;
				}
			}
			surface->mUnlock();
		}
	}
}
