#include "unsorted/kNetMsg_CreatePhysicalEntity.h"
#include "Tiger/tstring.h"
#include "unsorted/C_0060e11e.h"
#include "unsorted/c_0043127f_node.h"
#include "unsorted/fn_004309ad_Object.h"
#include "unsorted/fn_004587a5_Object.h"
#include "unsorted/fn_00462b0d_elem.h"
#include "unsorted/fn_005ee1f6_owner.h"
#include "unsorted/fn_0060ceba_Object.h"
#include "unsorted/nStoredProcedureArguments__tGetCharactersRequest.h"
#include "unsorted/tNetControl.h"
#include "unsorted/tNetMsg_kSelectMap.h"
#include "unsorted/tNetMsg_kSetPlayerReady.h"
#include "unsorted/tObject_0090b730.h"
#include "unsorted/tObject_0092deb4.h"
#include "unsorted/tObject_0096ed60.h"

class tMatchedMission;
C_0060e11e *fn_0060e11e();
int fn_0060e124();
tMatchedMission *fn_005edc3b();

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

// MATCH-ONLY: 0x0060cf28 is declared to take an int and return nothing; here it is given the
// script's name and its result is kept.
typedef int (fn_0060ceba_Object::*fn_0060cf28_call)( const char *aName );

// Loads the script with the name and keeps what the loader returns beside it.
// FUNCTION: STARFLEETOP 0x0045b7ad
void fn_004587a5_Object::fn_0045b7ad( const char *aName )
{
	gObject_0090b730.fn_0060ca20();
	gObject_0090b730.m_00 = reinterpret_cast<C_0060cf03 *>(new fn_0060ceba_Object);
	if (gObject_0090b730.m_00)
	{
		if (gNetControl.fn_004317c3())
			reinterpret_cast<fn_0060ceba_Object *>(gObject_0090b730.m_00)->fn_0060cef7();
		gObject_0090b730.m_04 = (reinterpret_cast<fn_0060ceba_Object *>(gObject_0090b730.m_00)->*reinterpret_cast<fn_0060cf28_call>(&fn_0060ceba_Object::fn_0060cf28))(aName);
	}
	m10[0] = 0;
}

// Passes two values of each player whose field_6C is set to the mission, then sends the players
// the map and the script to play.
// FUNCTION: STARFLEETOP 0x0045b82f
void fn_004587a5_Object::fn_0045b82f( const char *aName )
{
	C_0060e11e *script = fn_0060e11e();
	fn_004309ad_Object settings;
	gNetControl.fn_00433ca0(&settings, 0);
	for (c_0043127f_node *node = gNetControl.fn_00431551(); node; node = node->next)
	{
		if (node->field_6C)
		{
			int32 value7C = node->field_7C;
			int32 value70 = node->field_70;
			gObject_0096ed60.fn_0052c670(value70, value7C);
			if (!node->field_94)
				gNetControl.fn_00433fca(node->field_68);
		}
	}
	tNetMsg_kSelectMap msg;
	int index = settings.m_2;
	if (fn_0060e124() == 0 || fn_0060e124() == 1)
		index = reinterpret_cast<fn_005ee1f6_owner *>(fn_005edc3b())->fn_005ee289();
	// MATCH-ONLY: the exe shares the getter 0x0055e877 between classes; here it returns a
	// std::string of the script's element.
	{
		tString text((const std::string &)((const nStoredProcedureArguments::tGetCharactersRequest *)&(*(std::vector<fn_00462b0d_elem> *)script->m_8c)[index])->fn_0055e877());
		msg.field_10 = text;
	}
	msg.field_38 = aName;
	gNetControl.mQueueMsg(&msg, 0x3c, -1, 0.0);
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
