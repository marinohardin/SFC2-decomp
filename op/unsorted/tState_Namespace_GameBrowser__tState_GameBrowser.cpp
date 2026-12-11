//	tState_Namespace_GameBrowser__tState_GameBrowser.cpp: tState_Namespace_GameBrowser::tState_GameBrowser.
// Evidence:  class (RTTI; original file unknown)

#include "Tiger/tstring.h"
#include "unsorted/tGameState.h"
#include "unsorted/tState_Skirmish.h"
#include "unsorted/c_0046aa10_msg.h"
#include "unsorted/fn_004D3143.h"

#include "Tiger/tstringtag.h"

namespace tState_Namespace_GameBrowser
{

class tState_GameBrowser : public tGameState
{
public:
	tState_GameBrowser();
	virtual ~tState_GameBrowser();
	virtual void vfunction6( int param_1 );
	virtual char *vfunction13();
	virtual void vfunction15(c_0046aa10_message *msg);

	// HYPOTHESIS: members not named here are not recovered; the object is of the class whose
	// method 0x0046b995 tState_Skirmish also calls from this slot.
	char				fUnknown_000c[0xcc];
	fn_0046b650_Object	field_0x0d8;
};

// FUNCTION: STARFLEETOP 0x00464d49
char *tState_GameBrowser::vfunction13()
{
	return "GameBrowser";
}

// FUNCTION: STARFLEETOP 0x004658e3
void tState_GameBrowser::vfunction6( int param_1 )
{
	field_0x0d8.fn_0046b995();
}

// FUNCTION: STARFLEETOP 0x004658f1
void tState_GameBrowser::vfunction15(c_0046aa10_message *msg)
{
	switch (msg->m_04)
	{
	case 0x102:
		fn_004d3774(0x1000f);
		break;
	case 0x103:
		msg->id = 0x102;
		break;
	}
}

}	// namespace tState_Namespace_GameBrowser

// HYPOTHESIS: the class has no RTTI and no recovered name; its place among this unit's
// functions and the control name it fills suggest the browser's game details. Only the two
// members 0x004661d4 reads are declared.
// HYPOTHESIS: 0x004661eb, the next function, clears the same byte, so it is a member too.
class fn_004661d4_Object
{
public:
	void fn_00466177( char *name, long index );
	void fn_004661d4();
	void fn_004661eb();

	char				fUnknown_00[0x50];
	tString				field_0x50;
	bool				field_0x78;
};

// HYPOTHESIS: the same receiver, by the string and flag the call to 0x004661d4 reads.
// FUNCTION: STARFLEETOP 0x00466177
void fn_004661d4_Object::fn_00466177( char *name, long index )
{
	tStringGroupTag *tag = new tStringGroupTag( name );
	field_0x50 = tag->mGetString( index );
	field_0x78 = true;
	fn_004661d4();
}

// FUNCTION: STARFLEETOP 0x004661d4
void fn_004661d4_Object::fn_004661d4()
{
	if (field_0x78)
	{
		fn_004d3179("GameDetails", field_0x50);
	}
}

// FUNCTION: STARFLEETOP 0x004661eb
void fn_004661d4_Object::fn_004661eb()
{
	field_0x78 = false;
}

// FUNCTION: STARFLEETOP 0x00466227
tState_Namespace_GameBrowser::tState_GameBrowser g_0090d600;
