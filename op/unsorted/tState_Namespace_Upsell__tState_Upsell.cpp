// Unit:      unsorted/tState_Namespace_Upsell__tState_Upsell.cpp
// Functions: 0x00489395 to 0x004895bd, 10 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Tiger/tstring.h"
#include "unsorted/tGameState.h"
#include "unsorted/c_0046aa10_msg.h"
#include "unsorted/fn_00c7c120_Object.h"
#include "unsorted/fn_004D3143.h"
#include "unsorted/tApplication.h"

void fn_004d3e88();
void fn_0060d757();
void *fn_0046a755();
void fn_0046aa58();
int fn_0046abb9();
void fn_004d3306( long arg1 );

// HYPOTHESIS: the endings of the screen's name, for a display 640 wide and for any other.
extern const char g_0084c368[];
extern const char g_0084c360[];
// HYPOTHESIS: the state's name, which slot 12 returns.
extern char g_00844438[];

namespace tState_Namespace_Upsell
{

// HYPOTHESIS: derives from tGameState, as the other states do, with the tick and the countdown
// tState_Startup also has and a string at +0x1c; only the members the claimed functions need are
// declared. The destructor is implicit.
class tState_Upsell : public tGameState
{
public:
	tState_Upsell();
	virtual bool vfunction2();	// slot 1
	virtual void vfunction3();	// slot 2
	virtual bool vfunction4();	// slot 3
	virtual char *vfunction13();
	virtual void vfunction15(c_0046aa10_message *param_1);
	// HYPOTHESIS: a member of this state (it takes this in ecx and lies among its functions);
	// it shows the next screen, and when it returns false the state quits.
	bool fn_004894ad();

	int field_0c;	// the number of the screen shown
	double field_10;	// the tick of the last count
	int field_18;	// the count, taken down once a second
	tString field_1c;
};

// FUNCTION: STARFLEETOP 0x00489395
char *tState_Upsell::vfunction13()
{
	return g_00844438;
}

// FUNCTION: STARFLEETOP 0x0048939b
bool tState_Upsell::vfunction2()
{
	fn_0060d757();
	if (g_p008cc580->vfunction5("UI", "SkipUpsell", 1))
	{
		fn_0046aa58();
		fn_004d3e88();
	}
	else
	{
		field_0c = 0;
		field_1c = "";
		if (!fn_004894ad())
			fn_0046aa58();
	}
	return true;
}

// FUNCTION: STARFLEETOP 0x004893ef
bool tState_Upsell::vfunction4()
{
	fn_004d3306((long)field_1c.mCharStr());
	fn_004d3e88();
	return true;
}

// FUNCTION: STARFLEETOP 0x00489408
void tState_Upsell::vfunction3()
{
	c_0046aa10_message msg;

	// 0x0046a755 returns the frame timer at 0x00c7c120.
	double now = static_cast<tFrameTimer *>(fn_0046a755())->mGetTick();
	if (now - field_10 > 1000000.0)
	{
		field_10 = now;
		if (field_18 > 0)
			field_18--;
		if (field_18 == 0)
		{
			msg.id = 0x10000;
			fn_0046aa2b(&msg);
		}
	}

	while (fn_0046aa10(&msg))
	{
		switch (msg.id)
		{
		case 2:
		case 0x10000:
			if (fn_004894ad())
				break;
			// fall through
		case 0x10001:
			fn_004d3306((long)field_1c.mCharStr());
			fn_0046aa58();
			return;
		}
	}
}

// FUNCTION: STARFLEETOP 0x004894ad
bool tState_Upsell::fn_004894ad()
{
	field_10 = static_cast<tFrameTimer *>(fn_0046a755())->mGetTick();
	field_18 = 120;
	if (field_1c.mStrLen() > 0)
		fn_004d3306((long)field_1c.mCharStr());

	field_0c++;
	field_1c = "Upsell";
	field_1c.mAppendInt32s(field_0c, 1);
	if (fn_0046abb9() == 640)
		field_1c += g_0084c368;
	else
		field_1c += g_0084c360;
	return fn_004d31ed(field_1c.mCharStr(), 1, 0, 640, 480);
}

// FUNCTION: STARFLEETOP 0x00489540
void tState_Upsell::vfunction15( c_0046aa10_message *param_1 )
{
	switch ( param_1->m_04 )
	{
	case 0x102:
	case 0x103:
	case 0x104:
		param_1->id = 0x10000;
		break;
	}
}

}

// FUNCTION: STARFLEETOP 0x0048957e
// FUNCTION: STARFLEETOP 0x00489572
// FUNCTION: STARFLEETOP 0x00489568
tState_Namespace_Upsell::tState_Upsell g_00915c48;

// The constructor's definition below makes this unit emit the implicit destructor with the
// vftable.
// FUNCTION: STARFLEETOP 0x00489588 ??1tState_Upsell@tState_Namespace_Upsell@@UAE@XZ

namespace tState_Namespace_Upsell
{

// FUNCTION: STARFLEETOP 0x004895bd
tState_Upsell::tState_Upsell()
{
}

}

// The deleting destructor is emitted with the vftable.
// FUNCTION: STARFLEETOP 0x004895f4 ??_GtState_Upsell@tState_Namespace_Upsell@@UAEPAXI@Z
