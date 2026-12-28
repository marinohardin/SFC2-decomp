// Unit:      unsorted/fn_004C7732.cpp
// Functions: 0x004c7732 to 0x004c7732, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#define TOBJBASE_INT_AREA	// MATCH-ONLY: tObjBase::vfunction9 with int parameters, see tVisObject.h
#include "unsorted/tQuickTipMgr_SFC.h"
#include "unsorted/fn_004c59f9_Owner.h"

extern fn_004c59f9_Owner *g_00c690d0;
extern int g_0085474c;
extern int g_00854750;
extern int g_00854754;

int fn_00692d40( const unsigned short *text, int font );
int fn_00692dc0( const unsigned short *text, int font );

// HYPOTHESIS: places the tip above or below the point and keeps it inside the area of the object
// at +0x60, as tHelpWinMgr_SFC::tFrame's 0x004c59f9 does; a tip too far right widens there too.
// FUNCTION: STARFLEETOP 0x004c7732
void tQuickTipMgr_SFC::tQuickTipText::fn_004c7732( tString *text, int x, int y )
{
	field_64 = *text;
	const unsigned short *wide = field_64.mWideStr();
	field_8c = wide;
	tRect rect;
	if ( *wide == 0 )
		rect.mSet( 0, 0, 0, 0 );
	else
	{
		const tRect *bounds = &g_00c690d0->field_60->field_34;
		rect.right = fn_00692d40( wide, g_00854754 );
		if ( y > bounds->bottom / 2 )
		{
			rect.bottom = y - g_0085474c * 4;
			rect.top = rect.bottom - fn_00692dc0( wide, g_00854754 );
		}
		else
		{
			rect.top = y + 20;
			rect.bottom = rect.top + fn_00692dc0( wide, g_00854754 );
		}
		rect.bottom += g_0085474c * 2;
		rect.right += g_00854750 * 2;
		rect.left = x;
		rect.right += x;
		if ( rect.left < bounds->left )
		{
			int d = bounds->left - rect.left;
			rect.left += d;
			rect.right += d;
		}
		else if ( rect.right > bounds->right )
		{
			int d = rect.right - bounds->right;
			rect.left -= d;
			rect.right += d;
		}
		if ( rect.top < bounds->top )
		{
			int d = bounds->top - rect.top;
			rect.top += d;
			rect.bottom += d;
		}
		else if ( rect.bottom > bounds->bottom )
		{
			int d = rect.bottom - bounds->bottom;
			rect.top -= d;
			rect.bottom -= d;
		}
	}
	vfunction9( rect.left, rect.top, rect.right, rect.bottom );
}
