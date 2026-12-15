#include "unsorted/tVisObject.h"
#include "Tiger/tstring.h"
#include "unsorted/tSurface.h"

class tQuickTipMgr_SFC;

// HYPOTHESIS: layout from the constructor (0x004c765f): a string at +0x64, a word at +0x8c
// and the owning manager at +0x90.
class tQuickTipText : public tVisObject
{
public:
	tQuickTipText( tQuickTipMgr_SFC *owner );
	virtual void vfunction8( const tRect *area );
	tString field_64;
	int field_8c;
	tQuickTipMgr_SFC *field_90;
};

// HYPOTHESIS: 0x004c7943 follows vfunction8 in this unit and draws on the surface; its caller
// pops its four arguments.
void fn_004c7943( tSurface *surface, tRect *rect, int a, const tRect *area );
// HYPOTHESIS: 0x006927e0 draws a text at a position, clipped to the area. The original loads
// +0x14 into ecx and the callee pops its arguments, so it is a member of the surface's class;
// declared free here until that header has it.
void fn_006927e0( int x, int y, int a, int b, int text, const tRect *area );
extern int g_00854750;
extern int g_0085474c;
extern int g_00854754;

// FUNCTION: STARFLEETOP 0x004c765f
tQuickTipText::tQuickTipText( tQuickTipMgr_SFC *owner )
{
	field_8c = 0;
	field_90 = owner;
}

// FUNCTION: STARFLEETOP 0x004c788f
void tQuickTipText::vfunction8( const tRect *area )
{
	if ( field_14 && field_8c )
	{
		tRect clip = field_34;
		clip.mClip( area );
		if ( !clip.mIsEmpty() )
		{
			field_14->fn_00675470( 0x7fff, &clip, 0, 1, 0 );
			fn_004c7943( field_14, &field_34, 0, area );
			fn_006927e0( field_34.left + g_00854750, field_34.top + g_0085474c, 0, g_00854754, field_8c, area );
		}
	}
}
