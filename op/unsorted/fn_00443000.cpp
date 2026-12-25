#include "unsorted/tNetMsg_kGetPercentAtMark_Trigger.h"
#include "unsorted/tNetMsg_kClearPreviousTrigger.h"
#include "unsorted/tNetControl.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tEntityShip.h"
#include "unsorted/fn_004432c7_Object.h"
extern tEntityMgr g_008e1060;
#include <stdlib.h>
#include <vector>

// HYPOTHESIS: the symbol table gives 0x00443299 no class; it reads an entity ID at 0x4 as the
// message classes around it do.
class fn_00443299_Object
{
public:
	void fn_00443299( int a );

	char field_0x0[0x4];
	int field_0x4;
};

// FUNCTION: STARFLEETOP 0x00443169
void tNetMsg_kGetPercentAtMark_Trigger::fn_00443169( int a, int b, unsigned char c )
{
	if( g_008e1060.fn_004235fa( field_0x4 ) )
		fn_0044337b( a );
	else
	{
		tNetMsg_kGetPercentAtMark_Trigger msg;
		msg.field_0x4 = a;
		msg.field_0x8 = b;
		msg.field_0xc = c;
		gNetControl.mQueueMsg( &msg, 0x59, g_008e1060.fn_0042370f( field_0x4 ), field_0x4, -1.0 );
	}
}

// FUNCTION: STARFLEETOP 0x004431d9
void tNetMsg_kClearPreviousTrigger::fn_004431d9( int a )
{
	if( g_008e1060.fn_004235fa( field_0x4 ) )
		fn_0044323c( a );
	else
	{
		tNetMsg_kClearPreviousTrigger msg;
		msg.field_0x4 = a;
		gNetControl.mQueueMsg( &msg, 0x5b, g_008e1060.fn_0042370f( field_0x4 ), field_0x4, -1.0 );
	}
}

// FUNCTION: STARFLEETOP 0x0044323c
void tNetMsg_kClearPreviousTrigger::fn_0044323c( int a )
{
	// HYPOTHESIS: the object reached here holds a vector of pointers at +0xc, past the message's
	// own 8 bytes; each element's first word is compared with a.
	// MATCH-ONLY: the cast is repeated at each use; bound to a local, this leaves its register.
	for( std::vector<void*>::iterator it = ((std::vector<void*> *)((char *)this + 0xc))->begin(); it != ((std::vector<void*> *)((char *)this + 0xc))->end(); )
	{
		if( *(int *)*it == a )
		{
			delete (int *)*it;
			it = ((std::vector<void*> *)((char *)this + 0xc))->erase( it );
		}
		else
			++it;
	}
}

// HYPOTHESIS: the symbol table gives 0x00443270 no class; it reads an entity ID at 0x4 and
// returns an entry of the ship's system table, as 0x00443333 reads one.
// FUNCTION: STARFLEETOP 0x00443270
tIndividualShipSystem *fn_004432c7_Object::fn_00443270( int a )
{
	tEntityShip *ship = (tEntityShip *)g_008e1060.fn_0042496f( field_0x4 );
	// The original has no return for a missing ship; eax still holds the null.
	if( ship )
		return ship->field_ad4->vfunction56()[a];
}

// FUNCTION: STARFLEETOP 0x00443299
void fn_00443299_Object::fn_00443299( int a )
{
	// HYPOTHESIS: the entity found is a ship, as the member at 0xad4 is.
	tEntityShip *ship = (tEntityShip *)g_008e1060.fn_0042496f( field_0x4 );
	if( ship )
		ship->field_ad4->vfunction144( 0, a, 0, 7, -1 );
}

#include "unsorted/fn_004432c7_Object.h"
// fn_004432c7_Object is in that header; empty lines keep the line numbers.










// FUNCTION: STARFLEETOP 0x004432c7
void fn_004432c7_Object::fn_004432c7( float a )
{
	tEntityShip *ship = (tEntityShip *)g_008e1060.fn_0042496f( field_0x4 );
	if( ship )
	{
		if( a < 1.0f )
			ship->vfunction5();
		else
		{
			// The original reads the value once, so the loop never ends if it is entered.
			float value = ship->vfunction24();
			while( value > a )
				ship->field_ad4->vfunction144( 0, 10, 0, 7, -1 );
			ship->field_ad4->vfunction149( a );
		}
	}
}

// FUNCTION: STARFLEETOP 0x00443333
int fn_004432c7_Object::fn_00443333( int a, bool b )
{
	tEntityShip *ship = (tEntityShip *)g_008e1060.fn_0042496f( field_0x4 );
	if( ship && a >= 0 )
	{
		tIndividualShipSystem *system = ship->field_ad4->vfunction56()[a];
		if( system )
		{
			if( b )
				return system->vfunction10();
			else
				return system->vfunction9();
		}
	}
	return 0;
}

// FUNCTION: STARFLEETOP 0x0044337b
int tNetMsg_kGetPercentAtMark_Trigger::fn_0044337b( int a )
{
	tEntityShip *ship = (tEntityShip *)g_008e1060.fn_0042496f( field_0x4 );
	// The original has no return for a missing ship; eax still holds the null.
	if( ship )
	{
		tIndividualShipSystem **systems = ship->field_ad4->vfunction56();
		return systems[a]->vfunction11();
	}
}

// HYPOTHESIS: an element of the table below: a value and whether it has been handed out.
struct fn_004433a9_entry
{
	int field_0x0;
	int field_0x4;
};

// HYPOTHESIS: the symbol table gives 0x004433a9, 0x00443430 and 0x0044347d no class; all three
// use an array of entry pointers at 0x0 and its count at 0x4, and 0x004433a9 returns this.
class fn_004433a9_Object
{
public:
	fn_004433a9_Object( int count, int *values );
	int fn_00443430();
	int fn_0044347d();

	fn_004433a9_entry **field_0x0;
	int field_0x4;
};

// FUNCTION: STARFLEETOP 0x004433a9
fn_004433a9_Object::fn_004433a9_Object( int count, int *values )
{
	field_0x0 = new fn_004433a9_entry *[count];
	int i;
	for( i = 0; i < count; i++ )
		field_0x0[i] = new fn_004433a9_entry;
	if( values )
	{
		for( i = 0; i < count; i++ )
		{
			field_0x0[i]->field_0x0 = values[i];
			field_0x0[i]->field_0x4 = 0;
		}
	}
	field_0x4 = count;
}

// FUNCTION: STARFLEETOP 0x00443430
int fn_004433a9_Object::fn_00443430()
{
	int i;
	for( i = 0; i < field_0x4; i++ )
		if( field_0x0[i]->field_0x4 == 0 )
			break;
	if( i == field_0x4 )
		return -1;
	do
		i = rand() % field_0x4;
	while( field_0x0[i]->field_0x4 != 0 );
	int value = field_0x0[i]->field_0x0;
	field_0x0[i]->field_0x4 = 1;
	return value;
}

// FUNCTION: STARFLEETOP 0x0044347d
int fn_004433a9_Object::fn_0044347d()
{
	int i;
	for( i = 0; i < field_0x4; i++ )
		if( field_0x0[i]->field_0x4 != 0 )
			break;
	if( i == field_0x4 )
		return -1;
	do
		i = rand() % field_0x4;
	while( field_0x0[i]->field_0x4 == 0 );
	return field_0x0[i]->field_0x0;
}
