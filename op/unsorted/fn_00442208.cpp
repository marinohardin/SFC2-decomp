#include "unsorted/tNetMsg_kGetItemAmountFromStoresAtMark.h"
#include "unsorted/tNetMsg_kGetItemAmountFromStores.h"
#include "unsorted/tNetMsg_kClearPreviousStoresTrigger.h"
#include "unsorted/tNetMsg_kSetItemInStores.h"
#include "unsorted/tNetMsg_kQUERRYREQUEST_ITEM_AMOUNT.h"
#include "unsorted/tNetControl.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tBattles.h"
#include "unsorted/tTransporterSystem.h"
#include "unsorted/fn_0043d2e8_owner.h"
#include "Common/Object.h"
#include "unsorted/tEngineeringOfficerSystem.h"
#include "unsorted/fn_004a9803_Object.h"
#include "unsorted/tShipSystems.h"
#include <vector>
extern tEntityMgr g_008e1060;
extern long g_0083bb28;
template<> inline std::vector< tObject* >::iterator std::vector< tObject* >::erase( iterator _F, iterator _L );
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

// HYPOTHESIS: the member at +0xd8 of what slot 78 returns; only its count at +0x18 is read
// (fn_0040a5f5_Object's field_0xf0).
struct fn_004426b5_Member
{
	char m_pad0[0x18];
	int field_0x18;
};

// HYPOTHESIS: the symbol table gives 0x00442588, 0x004426ff and the other handlers no class;
// they read an entity ID at +4. The parameters of the unwritten ones follow their callers.
class fn_00442588_Object
{
public:
	void fn_004423e1( int *value, bool direct );
	void fn_0044249d( int *value, bool direct );
	void fn_004425c1( int *value );
	void fn_00442588( int *value );
	void fn_00442612( int *value, bool direct );
	void fn_00442663( int *value, bool direct );
	void fn_004426b5( int *value, bool direct );
	void fn_004426ff( int *value, bool direct );
	void fn_0044273d( int *value, bool direct );
	void fn_00442794( long b, int *value, bool direct );
	void fn_004427e4( int *value, bool direct );

	char m_pad0[0x4];
	int field_0x4;
};

// HYPOTHESIS: the symbol table gives 0x00442325 no class and no caller is known; only the members
// it uses are declared. The erase it calls is that of a vector of void pointers.
class fn_00442325_Object
{
public:
	// HYPOTHESIS: an element of the vector: two IDs, an amount to compare with, and the direction.
	struct Data
	{
		int field_0x0;
		int field_0x4;
		int field_0x8;
		bool field_0xc;
	};
	void fn_00442325();

	char m_pad0[0x4];
	int field_0x4;
	int field_0x8;
	std::vector<void*> field_0xc;
};

#include "unsorted/fn_0040a5f5_Object.h"
// fn_0040a5f5_Object is in that header; empty lines keep the line numbers.
#include "unsorted/tDroneRack.h"
#include "unsorted/tNetMsg_kRemoveItemFromStores.h"
#include "unsorted/tNetMsg_kAddItemToStores.h"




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

// FUNCTION: STARFLEETOP 0x00442325
void fn_00442325_Object::fn_00442325()
{
	if( field_0x4 == -1 && field_0x8 )
		// HYPOTHESIS: field_0x8 points at an object whose ID sits at +0x1c.
		field_0x4 = ((int *)field_0x8)[7];
	bool done = false;
	for( std::vector<void*>::iterator it = field_0xc.begin(); !done && it != field_0xc.end(); ++it )
	{
		Data *request = (Data *)*it;
		tNetMsg_kSetItemInStores::Data data;
		// HYPOTHESIS: the two callees are claimed on message classes, but run on this object.
		((tNetMsg_kSetItemInStores *)this)->fn_0044282e( request->field_0x0, request->field_0x4, &data, 0 );
		if( request->field_0xc )
		{
			if( request->field_0x8 > data.field_0x8 )
				continue;
		}
		else if( request->field_0x8 < data.field_0x8 )
			continue;
		((tNetMsg_kQUERRYREQUEST_ITEM_AMOUNT *)this)->fn_00442acd( request->field_0x0, request->field_0x4, request->field_0x8, 0, false );
		delete (Data *)*it;
		field_0xc.erase( it );
		done = true;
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

// HYPOTHESIS: totals the drones aboard the ship's racks; value is (type, kind, amount), and the
// first rack counted gives the type and the kind.
// FUNCTION: STARFLEETOP 0x004423e1
void fn_00442588_Object::fn_004423e1( int *value, bool direct )
{
	tObject_0042496f *ship = (tObject_0042496f *)g_008e1060.fn_0042496f( field_0x4 );
	tDroneRack **weapons = (tDroneRack **)ship->field_0xad4->vfunction58();
	for( int i = 0; i < 25; i++ )
	{
		// HYPOTHESIS: slot 28 says that the weapon is a drone rack.
		if( weapons[i] && weapons[i]->vfunction29() )
		{
			int amount = value[2];
			tDroneRack *rack = weapons[i];
			if( amount == 0 )
			{
				unsigned char kind = rack->field_471;
				value[0] = rack->field_470 != 0;
				switch( kind )
				{
				case 0:
					value[1] = 0;
					break;
				case 1:
					value[1] = 2;
					break;
				case 2:
					value[1] = 4;
					break;
				}
			}
			if( direct )
				value[2] = rack->field_4b8 + amount;
			else
				value[2] = rack->field_480 - g_0083bb28 + rack->field_47c - g_0083bb28 + amount;
		}
	}
}

// HYPOTHESIS: shares an amount of drones out among the ship's racks.
// FUNCTION: STARFLEETOP 0x0044249d
void fn_00442588_Object::fn_0044249d( int *value, bool direct )
{
	tObject_0042496f *ship = (tObject_0042496f *)g_008e1060.fn_0042496f( field_0x4 );
	tDroneRack **weapons = (tDroneRack **)ship->field_0xad4->vfunction58();
	int count = 0;
	int i;
	for( i = 0; i < 25; i++ )
		if( weapons[i] && weapons[i]->vfunction29() )
			count++;
	if( count )
	{
		int share = value[2] / count;
		for( i = 0; i < 25; i++ )
		{
			if( weapons[i] && weapons[i]->vfunction29() )
			{
				tDroneRack *rack = weapons[i];
				if( direct )
				{
					rack->field_4b8 = share;
					rack->fn_004db152();
				}
				else if( rack->field_470 == value[0] && rack->field_471 == value[1] )
				{
					long amount = value[2] * rack->field_4b8;
					if( amount > rack->field_4b8 * 5 )
						amount = rack->field_4b8 * 5;
					// HYPOTHESIS: 0x0044255f is claimed on a class of its own, but runs on the rack.
					((fn_0044255f_Object *)rack)->fn_0044255f( amount );
				}
			}
		}
	}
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

// FUNCTION: STARFLEETOP 0x004426b5
void fn_00442588_Object::fn_004426b5( int *value, bool direct )
{
	tObject_0042496f *ship = (tObject_0042496f *)g_008e1060.fn_0042496f( field_0x4 );
	fn_0040a5f5_Object *system = (fn_0040a5f5_Object *)ship->field_0xad4->vfunction79();
	if( direct )
		value[2] = system->field_0xfc;
	else
	{
		fn_004426b5_Member *member = (fn_004426b5_Member *)((char *)system + 0xd8);
		if( member )
			value[2] = member->field_0x18;
	}
	value[1] = 0;
	value[0] = 4;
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

// HYPOTHESIS: all but the conversion of the flag 0x0043d2e8 returns matches: the original moves
// it to cl and widens it there, the build widens it in al's register and then moves it.
// FUNCTION: STARFLEETOP 0x0044273d
void fn_00442588_Object::fn_0044273d( int *value, bool direct )
{
	tObject_0042496f *ship = (tObject_0042496f *)g_008e1060.fn_0042496f( field_0x4 );
	fn_0043d2e8_owner *system = (fn_0043d2e8_owner *)ship->field_0xad4->vfunction79();
	int on = direct ? ship->field_0x86c == 2 : system->fn_0043d2e8() != 0;
	value[1] = 0;
	value[2] = on;
	value[0] = 5;
}

// FUNCTION: STARFLEETOP 0x00442794
void fn_00442588_Object::fn_00442794( long b, int *value, bool direct )
{
	tObject_0042496f *ship = (tObject_0042496f *)g_008e1060.fn_0042496f( field_0x4 );
	tTransporterSystem *system = ship->field_0xad4->vfunction88();
	if( direct )
		value[2] = 0xff;
	else
		value[2] = system->fn_00456a73( b );
	value[1] = b;
	value[0] = 6;
}

// FUNCTION: STARFLEETOP 0x004427e4
void fn_00442588_Object::fn_004427e4( int *value, bool direct )
{
	tObject_0042496f *ship = (tObject_0042496f *)g_008e1060.fn_0042496f( field_0x4 );
	tTransporterSystem *system = ship->field_0xad4->vfunction88();
	if( !direct )
	{
		if( value[2] > 0 )
			system->fn_00456d81( value[1], value[2] );
		else
			system->fn_00456e0d( value[1], -value[2] );
	}
}

// FUNCTION: STARFLEETOP 0x0044282e
void tNetMsg_kSetItemInStores::fn_0044282e( long a, long b, Data *data, bool c )
{
	data->field_0x8 = 0;
	data->field_0x0 = -1;
	data->field_0x4 = 0;
	// HYPOTHESIS: the object is the one fn_00442588_Object describes, not a message.
	fn_00442588_Object *self = (fn_00442588_Object *)this;
	// MATCH-ONLY: the tests are nested and negated; an else-if chain in rising order puts each
	// call beside its test, and the original puts them in falling order after the last one.
	if( a >= 0 )
	{
		if( a > 1 )
		{
			if( a != 2 )
			{
				if( a != 3 )
				{
					if( a != 4 )
					{
						if( a != 5 )
						{
							if( a == 6 )
								self->fn_00442794( b, (int *)data, c );
						}
						else
							self->fn_0044273d( (int *)data, c );
					}
					else
						self->fn_004426b5( (int *)data, c );
				}
				else
					self->fn_00442612( (int *)data, c );
			}
			else
				self->fn_00442588( (int *)data );
		}
		else
			self->fn_004423e1( (int *)data, c );
	}
}

// FUNCTION: STARFLEETOP 0x004428a8
void tNetMsg_kSetItemInStores::fn_004428a8( Data *data, bool b )
{
	fn_00442588_Object *self = (fn_00442588_Object *)this;
	long type = data->field_0x0;
	// MATCH-ONLY: nested and negated, as in fn_0044282e.
	if( type >= 0 )
	{
		if( type > 1 )
		{
			if( type != 2 )
			{
				if( type != 3 )
				{
					if( type != 4 )
					{
						if( type != 5 )
						{
							if( type == 6 )
								self->fn_004427e4( (int *)data, b );
						}
						else
							// HYPOTHESIS: the empty body the linker shares, under its claimed name.
							((tBattles *)this)->tBattles::SQLFillUpdateStream( (std::stringstream *)data, b );
					}
					else
						self->fn_004426ff( (int *)data, b );
				}
				else
					self->fn_00442663( (int *)data, b );
			}
			else
				self->fn_004425c1( (int *)data );
		}
		else
			self->fn_0044249d( (int *)data, b );
	}
}

// FUNCTION: STARFLEETOP 0x00442913
void tNetMsg_kRemoveItemFromStores::fn_00442913( int a, int b, int c )
{
	tNetMsg_kSetItemInStores::Data data;
	// HYPOTHESIS: the two callees are claimed on another message class, but run on this object.
	((tNetMsg_kSetItemInStores *)this)->fn_0044282e( a, b, &data, 0 );
	if( b != 2 && a != 2 )
	{
		data.field_0x8 -= c;
		if( data.field_0x8 < 0 )
			data.field_0x8 = 0;
		((tNetMsg_kSetItemInStores *)this)->fn_004428a8( &data, 0 );
	}
	else
	{
		tObject_0042496f *ship = (tObject_0042496f *)g_008e1060.fn_0042496f( field_0x4 );
		tEngineeringOfficerSystem *system = (tEngineeringOfficerSystem *)ship->field_0xad4->vfunction77();
		int count = system->field_b0 - c;
		if( count < 0 )
			count = 0;
		system->field_b0 = count;
		system->field_b4.vfunction3( (float)count );
	}
}

// FUNCTION: STARFLEETOP 0x004429a1
void tNetMsg_kAddItemToStores::fn_004429a1( int a, int b, int c )
{
	tNetMsg_kSetItemInStores::Data data;
	((tNetMsg_kSetItemInStores *)this)->fn_0044282e( a, b, &data, 0 );
	data.field_0x8 += c;
	if( b != 2 && a != 2 )
	{
		data.field_0x8 = c;
		((tNetMsg_kSetItemInStores *)this)->fn_004428a8( &data, 0 );
	}
	else
	{
		tObject_0042496f *ship = (tObject_0042496f *)g_008e1060.fn_0042496f( field_0x4 );
		tEngineeringOfficerSystem *system = (tEngineeringOfficerSystem *)ship->field_0xad4->vfunction77();
		int count = system->field_b0 + c;
		if( count < 0 )
			count = 0;
		system->field_b0 = count;
		system->field_b4.vfunction3( (float)count );
	}
}

// FUNCTION: STARFLEETOP 0x00442a2d
void tNetMsg_kSetItemInStores::fn_00442a2d( long a, long b, long c )
{
	Data data;
	fn_0044282e( a, b, &data, 0 );
	data.field_0x8 = c;
	fn_004428a8( &data, 0 );
}

// FUNCTION: STARFLEETOP 0x00442a5f
int tNetMsg_kGetItemAmountFromStores::fn_00442a5f( int a, int b, int c )
{
	tNetMsg_kSetItemInStores::Data data;
	// HYPOTHESIS: the two callees are claimed on other message classes, but run on this object.
	((tNetMsg_kSetItemInStores *)this)->fn_0044282e( a, b, &data, 0 );
	((tNetMsg_kQUERRYREQUEST_ITEM_AMOUNT *)this)->fn_00442acd( data.field_0x0, data.field_0x4, data.field_0x8, c, 0 );
	return data.field_0x8;
}

// FUNCTION: STARFLEETOP 0x00442a96
int tNetMsg_kGetItemAmountFromStores::fn_00442a96( int a, int b, int c )
{
	tNetMsg_kSetItemInStores::Data data;
	((tNetMsg_kSetItemInStores *)this)->fn_0044282e( a, b, &data, 1 );
	((tNetMsg_kQUERRYREQUEST_ITEM_AMOUNT *)this)->fn_00442acd( data.field_0x0, data.field_0x4, data.field_0x8, c, 1 );
	return data.field_0x8;
}
