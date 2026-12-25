// Unit:      unsorted/fn_00437000.cpp
// Functions: 0x00437804 to 0x00437db7, 8 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#define fn_00437000_cpp	// MATCH-ONLY: see vfunction73 in unsorted/tObject_0092deb4.h
#include "unsorted/fn_004a9803_Object.h"
#include "unsorted/fn_00437d8d_Object.h"
#include "unsorted/tNetControl.h"
#include "unsorted/tNetMsg_kCaptureShip.h"
#include "unsorted/tBridgeGroupSystem.h"
#include "unsorted/tBridgeSystem.h"
#include "unsorted/tFlagBridgeSystem.h"
#include "unsorted/tEmergencyBridgeSystem.h"
#include "unsorted/tAuxilliaryControlSystem.h"
#include "unsorted/tObject_0090be60.h"
#include "unsorted/tAuctionItem.h"
#include "unsorted/fn_0090be9c_type.h"
#include "Tiger/tcrandsequence.h"
#include "unsorted/tEntity.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tEntityShip.h"
#include "unsorted/tAICaptain.h"
#include "unsorted/tAIHelmOfficer.h"
#include "unsorted/tCommunicationsOfficerSystem.h"
#include "unsorted/fn_0090bed4_Object.h"
#include "unsorted/tObject_0092deb4.h"
#include "unsorted/tObject_0096ed60.h"
#include "unsorted/tScrollText_Base.h"

extern tNetControl g_008f5b98;

// HYPOTHESIS: the object slot 107 (+0x1ac) of field_2c returns; only the int at +0x60 is seen.
class fn_00437d8d_Item
{
public:
	char	pad00[0x60];
	int	field_60;
};

class fn_00437d8d_Source
{
public:
	virtual void vfunction1();
	virtual void vfunction2();
	virtual void vfunction3();
	virtual void vfunction4();
	virtual void vfunction5();
	virtual void vfunction6();
	virtual void vfunction7();
	virtual void vfunction8();
	virtual void vfunction9();
	virtual void vfunction10();
	virtual void vfunction11();
	virtual void vfunction12();
	virtual void vfunction13();
	virtual void vfunction14();
	virtual void vfunction15();
	virtual void vfunction16();
	virtual void vfunction17();
	virtual void vfunction18();
	virtual void vfunction19();
	virtual void vfunction20();
	virtual void vfunction21();
	virtual void vfunction22();
	virtual void vfunction23();
	virtual void vfunction24();
	virtual void vfunction25();
	virtual void vfunction26();
	virtual void vfunction27();
	virtual void vfunction28();
	virtual void vfunction29();
	virtual void vfunction30();
	virtual void vfunction31();
	virtual void vfunction32();
	virtual void vfunction33();
	virtual void vfunction34();
	virtual void vfunction35();
	virtual void vfunction36();
	virtual void vfunction37();
	virtual void vfunction38();
	virtual void vfunction39();
	virtual void vfunction40();
	virtual void vfunction41();
	virtual void vfunction42();
	virtual void vfunction43();
	virtual void vfunction44();
	virtual void vfunction45();
	virtual void vfunction46();
	virtual void vfunction47();
	virtual void vfunction48();
	virtual void vfunction49();
	virtual void vfunction50();
	virtual void vfunction51();
	virtual void vfunction52();
	virtual void vfunction53();
	virtual void vfunction54();
	virtual void vfunction55();
	virtual void vfunction56();
	virtual void vfunction57();
	virtual void vfunction58();
	virtual void vfunction59();
	virtual void vfunction60();
	virtual void vfunction61();
	virtual void vfunction62();
	virtual void vfunction63();
	virtual void vfunction64();
	virtual void vfunction65();
	virtual void vfunction66();
	virtual void vfunction67();
	virtual void vfunction68();
	virtual void vfunction69();
	virtual void vfunction70();
	virtual void vfunction71();
	virtual void vfunction72();
	virtual void vfunction73();
	virtual void vfunction74();
	virtual void vfunction75();
	virtual void vfunction76();
	virtual void vfunction77();
	virtual void vfunction78();
	virtual void vfunction79();
	virtual void vfunction80();
	virtual void vfunction81();
	virtual void vfunction82();
	virtual void vfunction83();
	virtual void vfunction84();
	virtual void vfunction85();
	virtual void vfunction86();
	virtual void vfunction87();
	virtual void vfunction88();
	virtual void vfunction89();
	virtual void vfunction90();
	virtual void vfunction91();
	virtual void vfunction92();
	virtual void vfunction93();
	virtual void vfunction94();
	virtual void vfunction95();
	virtual void vfunction96();
	virtual void vfunction97();
	virtual void vfunction98();
	virtual void vfunction99();
	virtual void vfunction100();
	virtual void vfunction101();
	virtual void vfunction102();
	virtual void vfunction103();
	virtual void vfunction104();
	virtual void vfunction105();
	virtual void vfunction106();
	virtual void vfunction107();
	virtual fn_00437d8d_Item *vfunction108();
};

// HYPOTHESIS: one of the four objects 0x00437cdd asks; only the byte at +0x80 is seen.
class fn_00437cdd_part
{
public:
	char	pad00[0x80];
	bool	field_80;
};

class fn_00437cdd_owner
{
public:
	bool fn_00437cdd();

	char	pad00[0xb0];
	fn_00437cdd_part	*field_b0;
	fn_00437cdd_part	*field_b4;
	fn_00437cdd_part	*field_b8;
	fn_00437cdd_part	*field_bc;
};

// HYPOTHESIS: the class that sends the capture message; only slot 36 (+0x90) and the int at
// +0xa0 are seen.
class fn_00437d56_owner
{
public:
	virtual void vfunction1();
	virtual void vfunction2();
	virtual void vfunction3();
	virtual void vfunction4();
	virtual void vfunction5();
	virtual void vfunction6();
	virtual void vfunction7();
	virtual void vfunction8();
	virtual void vfunction9();
	virtual void vfunction10();
	virtual void vfunction11();
	virtual void vfunction12();
	virtual void vfunction13();
	virtual void vfunction14();
	virtual void vfunction15();
	virtual void vfunction16();
	virtual void vfunction17();
	virtual void vfunction18();
	virtual void vfunction19();
	virtual void vfunction20();
	virtual void vfunction21();
	virtual void vfunction22();
	virtual void vfunction23();
	virtual void vfunction24();
	virtual void vfunction25();
	virtual void vfunction26();
	virtual void vfunction27();
	virtual void vfunction28();
	virtual void vfunction29();
	virtual void vfunction30();
	virtual void vfunction31();
	virtual void vfunction32();
	virtual void vfunction33();
	virtual void vfunction34();
	virtual void vfunction35();
	virtual void vfunction36();
	virtual int vfunction37();

	void fn_00437d56();

	char	pad04[0x9c];
	int	field_a0;
};

// HYPOTHESIS: the losses a number of boarding parties causes, in 32nds: a row for each number from
// one to ten, a column for each roll of a die.
extern int g_0083fac0[ 10 ][ 6 ];

// HYPOTHESIS: a round of fighting between the boarding parties: each side rolls once for every ten
// parties and once for the rest, and the losses come off the other side.
// FUNCTION: STARFLEETOP 0x00437804
void tBridgeGroupSystem::fn_00437804()
{
	if( fUnFriendlyBParties > 0.0f )
	{
		short friendly = (short)( fFriendlyBParties * 0.03125f );
		short unfriendly = (short)( fUnFriendlyBParties * 0.03125f );
		if( friendly >= 10 )
		{
			unsigned int tens = friendly / 10u;
			friendly -= tens * 10;
			do
			{
				fUnFriendlyBParties -= g_0083fac0[ 9 ][ ( (tCRandomSequence *)g_0090be9c )->mGetRandomInteger( 6 ) ];
			}
			while( --tens );
		}
		if( unfriendly >= 10 )
		{
			unsigned int tens = unfriendly / 10u;
			unfriendly -= tens * 10;
			do
			{
				fFriendlyBParties -= g_0083fac0[ 9 ][ ( (tCRandomSequence *)g_0090be9c )->mGetRandomInteger( 6 ) ];
			}
			while( --tens );
		}
		if( friendly > 0 )
		{
			fUnFriendlyBParties -= g_0083fac0[ friendly - 1 ][ ( (tCRandomSequence *)g_0090be9c )->mGetRandomInteger( 6 ) ];
		}
		if( unfriendly > 0 )
		{
			fFriendlyBParties -= g_0083fac0[ unfriendly - 1 ][ ( (tCRandomSequence *)g_0090be9c )->mGetRandomInteger( 6 ) ];
			if( fFriendlyBParties <= 0.0f )
				fFriendlyBParties -= 1.0f;
		}
		if( fFriendlyBParties <= 0.0f && fUnFriendlyBParties > 0.0f )
		{
			if( fn_00437b32( 2 ) )
				reinterpret_cast< fn_00437d56_owner * >( this )->fn_00437d56();
			else
				fFriendlyBParties = 0.0f;
		}
		if( fUnFriendlyBParties < 0.0f )
			fUnFriendlyBParties = 0.0f;
	}
}

// FUNCTION: STARFLEETOP 0x00437a2f
void fn_004a9803_Object::fn_00437a2f( short param_1, bool param_2 )
{
	short count = (short)(param_1 * 32.0f);
	if( param_2 )
		field_94 = count;
	else
		field_9c = count;
}

// MATCH-ONLY: the scale 32.0f at 0x007961b0, read as a global that a call could change, as
// 0x00438070 needs it; a literal was not tried here.
extern float g_007961b0;

// HYPOTHESIS: adds boarding parties of a team to the owner's side or to the attackers' side.
// FUNCTION: STARFLEETOP 0x00437a72
bool fn_004a9803_Object::fn_00437a72( short param_1, int param_2, int param_3 )
{
	short count = (short)(param_1 * g_007961b0);
	vfunction33_result *ship = field_2c->vfunction108();
	if( ship )
	{
		int team = ship->field_60;
		int relation = gObject_0090be60->fn_00427581( team, param_2 );
		bool friendly = relation == 1 || relation == 2 || relation == 3;
		int total;
		if( friendly )
		{
			total = (int)(field_94 + count);
		}
		else
		{
			// The callee is a one-line setter of the dword at +0xa0 that the linker shares.
			if( field_9c == 0.0f && count > 0 )
				reinterpret_cast< tAuctionItem * >( this )->fn_00420f3c( param_3 );
			total = (int)(field_9c + count);
		}
		if( friendly )
			field_94 = total;
		else
			field_9c = total;
		return true;
	}
	return false;
}

// HYPOTHESIS: takes damage off the four bridges, the emergency bridge first; returns whether all
// of them are marked at +0x80.
// FUNCTION: STARFLEETOP 0x00437b32
int tBridgeGroupSystem::fn_00437b32( int param_1 )
{
	int first = field_b0 ? field_b0->vfunction10() : 0;
	int second = field_b4 ? field_b4->vfunction10() : 0;
	int third = field_b8 ? field_b8->vfunction10() : 0;
	int fourth = field_bc ? field_bc->vfunction10() : 0;
	if( param_1 > 0 && first + second + third + fourth > 0 )
	{
		if( third > 0 && !static_cast< tEmergencyBridgeSystem * >( field_b8 )->field_80 )
		{
			if( param_1 >= third )
			{
				static_cast< tEmergencyBridgeSystem * >( field_b8 )->field_80 = true;
				param_1 -= third;
			}
			else
			{
				field_b8->vfunction53( param_1 );
				param_1 = 0;
			}
		}
		if( fourth > 0 && param_1 > 0 && !static_cast< tAuxilliaryControlSystem * >( field_bc )->field_80 )
		{
			if( param_1 >= fourth )
			{
				static_cast< tAuxilliaryControlSystem * >( field_bc )->field_80 = true;
				param_1 -= fourth;
			}
			else
			{
				field_bc->vfunction53( param_1 );
				param_1 = 0;
			}
		}
		if( first > 0 && param_1 > 0 && !static_cast< tBridgeSystem * >( field_b0 )->field_80 )
		{
			if( param_1 >= first )
			{
				static_cast< tBridgeSystem * >( field_b0 )->field_80 = true;
				param_1 -= first;
			}
			else
			{
				field_b0->vfunction53( param_1 );
				param_1 = 0;
			}
		}
		if( second > 0 && param_1 > 0 && !static_cast< tFlagBridgeSystem * >( field_b4 )->field_80 )
		{
			// The original damages field_b0 here, not field_b4.
			if( param_1 >= second )
				static_cast< tFlagBridgeSystem * >( field_b4 )->field_80 = true;
			else
				field_b0->vfunction53( param_1 );
		}
	}
	else if( first + second + third + fourth <= 0 )
	{
		if( field_b4 )
			static_cast< tFlagBridgeSystem * >( field_b4 )->field_80 = true;
		if( field_b0 )
			static_cast< tBridgeSystem * >( field_b0 )->field_80 = true;
		if( field_b8 )
			static_cast< tEmergencyBridgeSystem * >( field_b8 )->field_80 = true;
		if( field_bc )
			static_cast< tAuxilliaryControlSystem * >( field_bc )->field_80 = true;
	}
	return reinterpret_cast< fn_00437cdd_owner * >( this )->fn_00437cdd();
}

// FUNCTION: STARFLEETOP 0x00437cdd
bool fn_00437cdd_owner::fn_00437cdd()
{
	bool result = true;
	if( field_b0 && !field_b0->field_80 )
		result = false;
	if( field_b4 && result && !field_b4->field_80 )
		result = false;
	if( field_b8 && result && !field_b8->field_80 )
		result = false;
	if( field_bc && result && !field_bc->field_80 )
		result = false;
	if( !field_bc && !field_b8 && !field_b4 && !field_b0 )
		result = true;
	return result;
}

// FUNCTION: STARFLEETOP 0x00437d56
void fn_00437d56_owner::fn_00437d56()
{
	tNetMsg_kCaptureShip msg;
	msg.field_4 = field_a0;
	g_008f5b98.mQueueMsg( &msg, 5, vfunction37(), 0.0 );
}

// FUNCTION: STARFLEETOP 0x00437d8d
bool fn_00437d8d_Object::fn_00437d8d()
{
	fn_00437d8d_Item *item = field_2c->vfunction108();
	if( item && (field_c4 == item->field_60 || field_c4 == -1) )
		return false;
	return true;
}

extern tEntityMgr g_008e1060;
extern tScrollText_Base *g_0096908c;
// HYPOTHESIS: data the scrolling text takes by address as its third argument.
extern const char g_00799738[];
extern float g_00795bf0;

bool __stdcall fn_004274b8( tID aID, int aValue );

// HYPOTHESIS: the ship changes hands: the two sides' boarding parties change places, the scripts,
// the officers and the players are told, and the ship goes to the team of the ship with the ID.
// FUNCTION: STARFLEETOP 0x00437db7
void tBridgeGroupSystem::fn_00437db7( long param_1 )
{
	int count = (int)fFriendlyBParties;
	fFriendlyBParties = fUnFriendlyBParties;
	fUnFriendlyBParties = count;

	tEntityShip *ship = (tEntityShip *)field_2c->vfunction108();
	if( ship )
	{
		tEntityShip *captor = (tEntityShip *)g_008e1060.fn_0042496f( param_1 );
		if( captor )
		{
			ship->fn_004102d9( 2, captor->fTeam, 0, 0, 0 );
			for( unsigned int i = 0; i < gObject_0092deb4->vfunction9(); i++ )
			{
				tObject_0042496f *player = (tObject_0042496f *)g_008e1060.fn_0042496f( gObject_0092deb4->vfunction13( i ) );
				if( player )
				{
					tCommunicationsOfficerSystem *officer = (tCommunicationsOfficerSystem *)player->field_0xad4->vfunction81();
					if( officer )
					{
						officer->fn_0043b17f( 1, param_1, -1 );
						officer->fn_0043b17f( 2, param_1, -1 );
					}
				}
			}
			( (vfunction33_result *)ship )->fn_00410243( captor->fTeam, 1 );
			if( field_c4 == captor->fTeam )
			{
				tAICaptain *captain = (tAICaptain *)g_p0090bed4->fn_005235c8( (fn_004e2b02_ship_type *)ship );
				if( captain )
				{
					captain->fn_0051f0e1( 0 );
					int team = ship->fTeam;
					if( team == gObject_0092deb4->vfunction33() )
					{
						g_0096908c->vfunction5( "CaptureWarning", 1, (long)g_00799738, g_00795bf0 );
						g_0084b47c->vfunction7( 0x2f, -1 );
						gObject_0090be60->fn_004276bf( field_c4, -ship->field_1c0.m_5dc, 0 );
					}
				}
			}
			else
			{
				tAICaptain *captain = (tAICaptain *)g_p0090bed4->fn_005235c8( (fn_004e2b02_ship_type *)ship );
				if( captain )
				{
					captain->fn_0051f0e1( 1 );
					int team = ship->fTeam;
					if( team == gObject_0092deb4->vfunction33() )
					{
						g_0084b47c->vfunction7( 0x2f, ship->fID );
						g_0096908c->vfunction5( "CaptureWarning", 0, (long)g_00799738, g_00795bf0 );
						gObject_0090be60->fn_004276bf( field_c4, ship->field_1c0.m_5dc, 0 );
					}
				}
			}
			captor->fn_00419e4a( 0x27 );
		}
		if( gObject_0092deb4->vfunction7() == 0 || gObject_0092deb4->vfunction7() == 1 )
		{
			// MATCH-ONLY: 0x004274b8 ignores the object the original loads into ecx for it, and is
			// claimed as a plain function.
			union
			{
				bool ( __stdcall *plain )( tID, int );
				bool ( tObject_0090be60::*member )( tID, int );
			} test;
			test.plain = ::fn_004274b8;
			if( ( gObject_0090be60->*test.member )( param_1, ( (tObject_00525081 *)&g_008e1060 )->fn_00525081() ) )
				gObject_0092deb4->vfunction73( 1, gObject_0096ed60.fn_0052ca48( ship->field_87d ), 1 );
		}
	}
}
