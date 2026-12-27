//	fn_004CA16B.cpp: free-standing page unit; its first function is a member of tFlashButton.
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)

#include "unsorted/tFlashButton.h"
#include "unsorted/tTallyButton.h"
#include "unsorted/tSpriteCntl.h"
#include "Tiger/tclock.h"
#include "unsorted/tObject_0096ed60.h"

// FUNCTION: STARFLEETOP 0x004ca16b
void tFlashButton::vfunction43( tPoint pt )
{
	// MATCH-ONLY: the original calls through the tFlasher part at +0x180 without the base
	// conversion's null check; vfunction2 by name is ambiguous here, so the part is reached
	// from its first member.
	tFlasher *flasher = (tFlasher *)((char *)&this->tFlasher::field_8 - 8);
	flasher->vfunction2( false );
	tPushBtnBase::vfunction43( pt );
}

// FUNCTION: STARFLEETOP 0x004ca19e
void tFlashButton::vfunction30()
{
	int image = 0;
	// MATCH-ONLY: tControl::vfunction30's body written out; the original calls its two callees here.
	field_74.fn_0067f400( (tVisGroup *)this );
	tObjBase::vfunction30();
	if ( fn_004ca1e5( &field_140, &image, field_70, true ) )
		fn_006849d0( image );
}

// HYPOTHESIS: picks the image to show: while flashing, every 100000 microseconds the other one of
// the first image and the last; after flashing stopped, once, the image of the state.
// FUNCTION: STARFLEETOP 0x004ca1e5
bool tFlasher::fn_004ca1e5( tSpriteCntl *sprites, int *image, int state, bool flag )
{
	if ( field_8 == true )
	{
		double now = aClockPart->mGetMicroseconds();
		if ( now > field_10 )
		{
			field_9 = field_9 != 1;
			field_10 = now + 100000.0;
			// HYPOTHESIS: the vectors hold the images as words, the type the callers' local has.
			int picked;
			if ( field_9 )
			{
				int count = ((std::vector<int> *)&sprites->field_08)->size();
				int otherCount = ((std::vector<int> *)&sprites->field_28)->size();
				if ( otherCount > 0 )
					picked = (*(std::vector<int> *)&sprites->field_28)[otherCount - 1];
				else
					picked = (*(std::vector<int> *)&sprites->field_08)[count - 1];
			}
			else
				picked = (*(std::vector<int> *)&sprites->field_08)[0];
			bool found = picked != 0;
			*image = picked;
			return found;
		}
	}
	else if ( field_a )
	{
		*image = (*(std::vector<int> *)&sprites->field_08)[state];
		field_a = false;
		return true;
	}
	return false;
}

// FUNCTION: STARFLEETOP 0x004ca293
void tFlasher::vfunction2( bool on )
{
	if ( field_8 && !on )
		gObject_0096ed60.fn_0052c7cc( 0x8000, 0, 0, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f );
	if ( on != field_8 )
	{
		field_8 = on;
		if ( on )
			field_10 = aClockPart->mGetMicroseconds() + 100000.0;
		else
			field_a = 1;
	}
}

// HYPOTHESIS: a factory for tTallyButton; the symbol table gives it no name.
// FUNCTION: STARFLEETOP 0x004ca305
tTallyButton *fn_004ca305()
{
	return new tTallyButton;
}

// The adjustor thunk of the deleting destructor, in the second base's vftable.
// HYPOTHESIS: 0x004cacd0 is in tQuickChargeBtn's vftable; taken to be the same body as
// tTallyButton's, as the deleting destructor it jumps to (0x004ca357) is shared.
// FUNCTION: STARFLEETOP 0x004cacd0 ??_EtTallyButton@@WBBA@AEPAXI@Z
