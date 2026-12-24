#include "unsorted/kNetMsg_CreatePhysicalEntity.h"
#include "Tiger/tstring.h"
#include "unsorted/fn_004587a5_Object.h"
#include "unsorted/tNetControl.h"
#include "unsorted/tNetMsg_kSetPlayerReady.h"
#include "unsorted/tObject_0092deb4.h"

// FUNCTION: STARFLEETOP 0x0045b267
const tNetMsg::tMapItem *kNetMsg_CreatePhysicalEntity::mGetMap(void) const
{
	static tNetMsg::tMapItem map[] =
	{
		MAKE_NMMI(kNetMsg_CreatePhysicalEntity, field_0x4),
		MAKE_NMMI(kNetMsg_CreatePhysicalEntity, field_0x8),
		MAKE_NMMI(kNetMsg_CreatePhysicalEntity, field_0xc),
		{	0, 0	}	// Terminator
	};
	return(map);
}

// HYPOTHESIS: no caller is known; it never reads ecx, so it is written as a free function.
// FUNCTION: STARFLEETOP 0x0045b6ec
void __stdcall fn_0045b6ec(int aID, tString *aName, char *aShipName, int aShipID, int a, int b)
{
	int index = gObject_0092deb4->vfunction11(aID);
	if (index < 0)
	{
		index = gObject_0092deb4->vfunction9();
		if ((unsigned int)index >= 6)
			return;
		gObject_0092deb4->vfunction3(aShipName, aShipID, index, a, b);
		if (a)
			*aName = *gObject_0092deb4->vfunction21(index);
		else
			*aName = (const char *)0;
	}
	gObject_0092deb4->vfunction10(aID, index, 0);
}

inline tNetMsg_kSetPlayerReady::tNetMsg_kSetPlayerReady( unsigned char ready )
{
	fField4 = gNetControl.fn_00431c79();
	fField8 = ready;
}

// FUNCTION: STARFLEETOP 0x0045b76b
void fn_004587a5_Object::fn_0045b76b( unsigned char a )
{
	tNetMsg_kSetPlayerReady msg( a );
	gNetControl.mQueueMsg( &msg, 0x29, -1, -1.0 );
}

// FUNCTION: STARFLEETOP 0x0045b962
unsigned char fn_0045b962( int a )
{
	a >>= 8;
	if (a <= 0)
		return 6;
	unsigned char bits = 1;
	while (a != 1)
	{
		a >>= 1;
		bits++;
	}
	return bits;
}
