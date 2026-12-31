//	tState_Namespace_Academy__tState_Academy.cpp: tState_Namespace_Academy::tState_Academy.
// Evidence:  class (RTTI; original file unknown)

#include "unsorted/tGameState.h"
#include "unsorted/fn_004D3143.h"
#include "unsorted/c_0046aa10_msg.h"
#include "unsorted/tIndividualShipSystem.h"	// g_0084b47c
#include "unsorted/tObject_0092deb4.h"
#include "Tiger/tstring.h"

void fn_0045d54c();
// HYPOTHESIS: a free function; the bytes of its caller would be the same for a member.
void fn_0045d5d6();
long fn_004d33a8( long arg1, long arg2 );
// HYPOTHESIS: answers whether the academy offers an entry of a kind (2 or 3) for a race.
int fn_0060dfab( int kind, int race, int index );
// HYPOTHESIS: the control table fn_004d31ed is given: 8-byte entries, a control id first, ended by
// the id 0x7fffffff; the second word is not known.
struct fn_0045d652_entry
{
	int m_00;
	int m_04;
};
extern fn_0045d652_entry g_00843980[];
extern const char *g_00843a78[6];

// MATCH-ONLY: the object at 0x0084b47c as 0x0045d7c4 calls it. Only the slot's place is used; the
// shared class declares the slot without its argument, which 0x004dae0e needs to match.
// HYPOTHESIS: slot 25 (offset 0x64) takes one argument, 0x65 plus the academy entry's index.
class fn_0045d7c4_object
{
public:
	virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
	virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
	virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
	virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
	virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
	virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
	virtual void v24();
	virtual void v25( int a );
};

namespace tState_Namespace_Academy
{

class tState_Academy : public tGameState
{
public:
	tState_Academy();
	virtual bool vfunction2();
	virtual void vfunction3();
	virtual bool vfunction4();
	virtual char *vfunction13();
	virtual void vfunction15(c_0046aa10_message *param_1);
	// HYPOTHESIS: a member, as the call passes this in ecx.
	void fn_0045d652();
};

// FUNCTION: STARFLEETOP 0x0045d618
char *tState_Academy::vfunction13()
{
	return "Academy";
}

// FUNCTION: STARFLEETOP 0x0045d61e
bool tState_Academy::vfunction2()
{
	fn_0045d54c();
	fn_004d31ed( vfunction13(), 1, g_00843980, 640, 480 );
	fn_0045d652();
	return true;
}

// FUNCTION: STARFLEETOP 0x0045d652
void tState_Academy::fn_0045d652()
{
	int race = gObject_0092deb4->vfunction39();
	for ( int i = 0; g_00843980[i].m_00 != 0x7fffffff; i++ )
	{
		int id = g_00843980[i].m_00;
		int kind, column, index;
		if ( id >= 0x10000 && id <= 0x10005 )
		{
			kind = 2;
			column = 0;
			index = id - 0x10000;
		}
		else if ( id >= 0x10006 && id <= 0x1000b )
		{
			kind = 3;
			column = 1;
			index = id - 0x10006;
		}
		else
			continue;
		if ( index == -1 )
			continue;
		if ( fn_0060dfab( kind, race, index ) )
		{
			int count = gObject_0092deb4->vfunction77( column, index );
			if ( count < 0 )
				count = 0;
			if ( count != 0 )
				fn_004d33a8( id + 0xc, 1 );
			if ( kind == 3 )
			{
				fn_004d33a8( index + 0x10018, count < 5 ? count : 5 );
				tString text;
				if ( count >= 99 )
					count = 99;
				text.mAppendInt32s( count, 1 );
				fn_004d3179( g_00843a78[index], text );
			}
		}
		else
			fn_004d34c5( id, true );
	}
}

// FUNCTION: STARFLEETOP 0x0045d7aa
bool tState_Academy::vfunction4()
{
	fn_0045d5d6();
	fn_004d32c4( vfunction13() );
	return true;
}

// FUNCTION: STARFLEETOP 0x0045d7c4
void tState_Academy::vfunction3()
{
	c_0046aa10_message msg;
	while ( fn_0046aa10( &msg ) )
	{
		switch ( msg.id )
		{
		case 0x10000:
		case 0x10001:
		case 0x10002:
		case 0x10003:
		case 0x10004:
		case 0x10005:
			( (fn_0045d7c4_object*)g_0084b47c )->v25( msg.id - 0x10000 + 0x65 );
			fn_0060dfab( 2, gObject_0092deb4->vfunction39(), msg.id - 0x10000 );
			fn_00469e0c( "RunAcademyMission" );
			return;
		case 0x10006:
		case 0x10007:
		case 0x10008:
		case 0x10009:
		case 0x1000a:
		case 0x1000b:
			fn_0060dfab( 3, gObject_0092deb4->vfunction39(), msg.id - 0x10006 );
			fn_00469e0c( "RunAcademyMission" );
			return;
		case 0x104:
			fn_00469e0c( "SpaceStation" );
			return;
		}
	}
}

// FUNCTION: STARFLEETOP 0x0045d870
void tState_Academy::vfunction15( c_0046aa10_message *param_1 )
{
	switch ( param_1->m_04 )
	{
	case 0x102:
	case 0x103:
		param_1->id = 0x104;
		break;
	}
}

// HYPOTHESIS: a global at 0x0090bf80; its name is not known.
// FUNCTION: STARFLEETOP 0x0045d8ae
// FUNCTION: STARFLEETOP 0x0045d8a2
// FUNCTION: STARFLEETOP 0x0045d898
tState_Academy g_0090bf80;
// FUNCTION: STARFLEETOP 0x0045d8b8
tState_Academy::tState_Academy() : tGameState()
{
}

}	// namespace tState_Namespace_Academy
