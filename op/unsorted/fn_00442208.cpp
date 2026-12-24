#include "unsorted/tNetMsg_kGetItemAmountFromStoresAtMark.h"
#include "unsorted/tNetMsg_kClearPreviousStoresTrigger.h"
#include "unsorted/tNetMsg_kSetItemInStores.h"
#include "unsorted/tNetControl.h"
#include "unsorted/tEntityMgr.h"
#include "Common/Object.h"
#include "unsorted/tEngineeringOfficerSystem.h"
#include "unsorted/fn_004a9803_Object.h"
#include "unsorted/tShipSystems.h"
#include <vector>
extern tEntityMgr g_008e1060;
extern long g_0083bb28;

// HYPOTHESIS: the symbol table gives 0x0044255f no class; only the three members it uses are declared.
class fn_0044255f_Object
{
public:
	void fn_0044255f( long a );

	char m_pad0[0x474];
	long field_0x474;
	char m_pad478[0x47c - 0x478];
	long field_0x47c;
	long field_0x480;
};

// HYPOTHESIS: the symbol table gives 0x004425c1 to 0x004426ff no class; each reads an entity ID at +4.
class fn_00442588_Object
{
public:
	void fn_00442588( int *value );
	void fn_004425c1( int *value );
	void fn_00442612( int *value, bool direct );
	void fn_00442663( int *value, bool direct );
	void fn_004426ff( int *value, bool direct );

	char m_pad0[0x4];
	int field_0x4;
};

#include "unsorted/fn_0040a5f5_Object.h"
// fn_0040a5f5_Object is in that header; empty lines keep the line numbers.







// FUNCTION: STARFLEETOP 0x00442208
void tNetMsg_kGetItemAmountFromStoresAtMark::fn_00442208( int a, int b, float c, int d )
{
	if( field_0x4 == -1 && field_0x8 )
		// HYPOTHESIS: field_0x8 points at an object whose ID sits at +0x1c.
		field_0x4 = ((int *)field_0x8)[7];
	if( g_008e1060.fn_004235fa( field_0x4 ) )
		fn_00442b3b( a, b, (int)c, d );
	else
	{
		tNetMsg_kGetItemAmountFromStoresAtMark msg;
		msg.field_0x4 = a;
		msg.field_0x8 = b;
		msg.field_0xc = (unsigned char)c;
		msg.field_0xd = (unsigned char)d;
		gNetControl.mQueueMsg( &msg, 0x65, g_008e1060.fn_0042370f( field_0x4 ), field_0x4, -1.0 );
	}
}

// FUNCTION: STARFLEETOP 0x004422a5
void tNetMsg_kClearPreviousStoresTrigger::fn_004422a5( int a, int b )
{
	if( field_0x4 == -1 && field_0x8 )
		// HYPOTHESIS: field_0x8 points at an object whose ID sits at +0x1c.
		field_0x4 = ((int *)field_0x8)[7];
	if( g_008e1060.fn_004235fa( field_0x4 ) )
		fn_004423ac( a, b );
	else
	{
		tNetMsg_kClearPreviousStoresTrigger msg;
		msg.field_0x4 = a;
		msg.field_0x8 = b;
		gNetControl.mQueueMsg( &msg, 0x66, g_008e1060.fn_0042370f( field_0x4 ), field_0x4, -1.0 );
	}
}

// FUNCTION: STARFLEETOP 0x004423ac
void tNetMsg_kClearPreviousStoresTrigger::fn_004423ac( int a, int b )
{
	// HYPOTHESIS: the object reached here holds a vector of tObject pointers at +0xc, past the
	// message's own 0xc bytes; each element's first word is compared with a.
	// MATCH-ONLY: the cast is repeated at each use; bound to a local, this leaves its register.
	for( std::vector<tObject *>::iterator it = ((std::vector<tObject *> *)((char *)this + 0xc))->begin(); it != ((std::vector<tObject *> *)((char *)this + 0xc))->end(); ++it )
		if( *(int *)*it == a )
			delete (int *)*it;
	((std::vector<tObject *> *)((char *)this + 0xc))->clear();
}

// FUNCTION: STARFLEETOP 0x0044255f
void fn_0044255f_Object::fn_0044255f( long a )
{
	// HYPOTHESIS: the first statement reads the delay through a reference, the second reads the member.
	long &delay = field_0x474;
	field_0x480 = g_0083bb28 - delay + a;
	field_0x47c = g_0083bb28 + field_0x474;
}

// FUNCTION: STARFLEETOP 0x00442588
void fn_00442588_Object::fn_00442588( int *value )
{
	tObject_0042496f *ship = (tObject_0042496f *)g_008e1060.fn_0042496f( field_0x4 );
	int *system = (int *)ship->field_0xad4->vfunction77();
	value[1] = 0;
	value[0] = 2;
	if( system )
		value[2] = system[0xb0 / 4];
}

// FUNCTION: STARFLEETOP 0x004425c1
void fn_00442588_Object::fn_004425c1( int *value )
{
	tObject_0042496f *ship = (tObject_0042496f *)g_008e1060.fn_0042496f( field_0x4 );
	tEngineeringOfficerSystem *system = (tEngineeringOfficerSystem *)ship->field_0xad4->vfunction77();
	value[1] = 0;
	value[0] = 2;
	if( system )
	{
		int count = value[2];
		system->field_b0 = count;
		system->field_b4.vfunction3( (float)count );
	}
}

// FUNCTION: STARFLEETOP 0x00442612
void fn_00442588_Object::fn_00442612( int *value, bool direct )
{
	tObject_0042496f *ship = (tObject_0042496f *)g_008e1060.fn_0042496f( field_0x4 );
	fn_004a9803_Object *system = (fn_004a9803_Object *)((tShipSystems *)ship->field_0xad4)->vfunction84();
	value[1] = 0;
	value[0] = 3;
	if( system )
	{
		if( direct )
			value[2] = system->field_98;
		else
			value[2] = system->fn_004380e2( 1 );
	}
}

// FUNCTION: STARFLEETOP 0x00442663
void fn_00442588_Object::fn_00442663( int *value, bool direct )
{
	tObject_0042496f *ship = (tObject_0042496f *)g_008e1060.fn_0042496f( field_0x4 );
	fn_004a9803_Object *system = (fn_004a9803_Object *)((tShipSystems *)ship->field_0xad4)->vfunction84();
	value[1] = 0;
	value[0] = 3;
	if( system )
	{
		if( direct )
			system->field_98 = value[2];
		else
			system->fn_00437a2f( value[2], 1 );
	}
}

// FUNCTION: STARFLEETOP 0x004426ff
void fn_00442588_Object::fn_004426ff( int *value, bool direct )
{
	tObject_0042496f *ship = (tObject_0042496f *)g_008e1060.fn_0042496f( field_0x4 );
	fn_0040a5f5_Object *system = (fn_0040a5f5_Object *)ship->field_0xad4->vfunction79();
	if( direct )
		system->field_0xfc = value[2];
	else
		system->fn_0040a5f5( value[2] );
}

// FUNCTION: STARFLEETOP 0x00442a2d
void tNetMsg_kSetItemInStores::fn_00442a2d( long a, long b, long c )
{
	Data data;
	fn_0044282e( a, b, &data, 0 );
	data.field_0x8 = c;
	fn_004428a8( &data, 0 );
}
