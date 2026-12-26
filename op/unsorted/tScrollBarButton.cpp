#include "unsorted/tScrollBarButton.h"
#include "Tiger/tsay.h"
#include "Tiger/tgthread.h"

extern tSay g_00c693a0;	// HYPOTHESIS: the tSay vfunction37 (0x004c7f07) warns through
extern unsigned char g_00c69414;	// HYPOTHESIS: set, it silences that warning
// HYPOTHESIS: a debug print, empty in the release build, that the linker folded with the thread
// event log. MATCH-ONLY: the cast reaches that body (0x006c9980) under the SDK's name for it.
typedef void (*fn_006c9980_Message)( const char *message );

// FUNCTION: STARFLEETOP 0x004c7e4b
// FUNCTION: STARFLEETOP 0x004c7e67
tPushBtn::~tPushBtn()
{
}

// FUNCTION: STARFLEETOP 0x004c7eb4
void tScrollBarButton::vfunction30()
{
	// MATCH-ONLY: tControl::vfunction30's body written out; the original calls its two callees here.
	field_74.fn_0067f400( (tVisGroup *)this );
	tObjBase::vfunction30();
	if ( field_180 && ( field_68 & 0x10 ) )
	{
		unsigned long now = fn_00672870();
		// HYPOTHESIS: a held button repeats after 500 ms, then steps every 100 ms.
		if ( now - field_17C >= 500 && now - field_180 >= 100 )
		{
			field_180 = now;
			((fn_004c7b45_Object *)this)->fn_004c7b45();	// HYPOTHESIS: 0x004c7b45 is a tScrollBarButton member
		}
	}
}

// FUNCTION: STARFLEETOP 0x004c7f07
void tScrollBarButton::vfunction37( tAsset *asset )
{
	tPushBtn::vfunction37( asset );
	field_178 = 1;

	// The part of the button's name after the first '.' says which way it scrolls; the name
	// keeps the part before it.
	if ( field_e4.mStrLen() )
	{
		int dot = field_e4.find( "." );
		if ( dot >= 0 && dot < field_e4.mStrLen() )
		{
			tString type = field_e4.substr( dot + 1 );
			if ( !( type == "top" ) && !( type == "left" ) )
			{
				if ( !( type == "bottom" ) && !( type == "right" ) )
				{
					if ( !g_00c69414 )
					{
						const char *message = "tScrollBarButton::mLoad(): Can't determine what type of\nbutton to be!.\nWill default to being a top/left button.\n";
						( (fn_006c9980_Message)LogThreadEvent )( message );
						g_00c693a0.mSay( message );
					}
				}
				else
					field_178 = 0;
			}
			else
				field_178 = 1;
			field_e4 = field_e4.substr( 0, dot );
		}
	}
}

// FUNCTION: STARFLEETOP 0x004c803d
void tScrollBarButton::vfunction43( tPoint pt )
{
	tPushBtnBase::vfunction43( pt );
	field_180 = 0;
	field_17C = 0;
}

// The adjustor thunk of the deleting destructor, in the second base's vftable.
// FUNCTION: STARFLEETOP 0x004c8e76 ??_EtPushBtn@@WBBA@AEPAXI@Z
