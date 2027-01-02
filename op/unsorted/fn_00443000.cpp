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
#include "unsorted/tShieldSystem.h"
#include "unsorted/tShieldGroup.h"
#include "unsorted/tShipSystemManager.h"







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
	~fn_004433a9_Object();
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

// FUNCTION: STARFLEETOP 0x00443409
fn_004433a9_Object::~fn_004433a9_Object()
{
	for( int i = 0; i < field_0x4; i++ )
		delete field_0x0[i];
	delete [] field_0x0;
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

// HYPOTHESIS: applies param_2 points of damage. param_1 is a system's index, or a group: -2 the
// systems 0x31 to 0x49, -3 the six shields, -4 the systems 0x13 to 0x17, -5 any system, -1 none.
// 0x00443270 is declared to return the base class; the source type of the casts here is
// tRepairableShipSystem, as their target is.
// HYPOTHESIS: every instruction agrees but the frame: the original gives the two order objects one
// stack slot (ebp-0x18) and `this` its own; here the second object shares the slot of `this`, so
// the frame is 4 bytes larger. Tried, same score: another name for the second object, a block of its
// own for the first, a for loop in case -2, counters local to the two fill loops, one more header;
// in case -4 a for loop, i in place of index, one system variable, a block of its own for the
// object; values[25] declared at the top of the function; every loop with its own i; index, damage
// and system shared at the top; return in place of break at the end of cases -2 and -4.
// FUNCTION: STARFLEETOP 0x004434c3
void tShipSystemManager::fn_004434c3( int param_1, int param_2 )
{
	int i;
	switch( param_1 )
	{
	case -1:
		break;
	default:
		if( param_1 > 0x1c && param_1 <= 0x22 )
		{
			tShieldGroup *shields = (tShieldGroup *)m08->field_ad4->vfunction93();
			if( shields )
			{
				tShieldSystem *shield = shields->fn_00441226( param_1 - 0x1d );
				if( shield )
					shield->vfunction53( param_2 );
				else
					((fn_00443299_Object *)this)->fn_00443299( param_2 );
			}
			else
				((fn_00443299_Object *)this)->fn_00443299( param_2 );
		}
		else
		{
			tRepairableShipSystem *system = dynamic_cast<tRepairableShipSystem *>( (tRepairableShipSystem *)((fn_004432c7_Object *)this)->fn_00443270( param_1 ) );
			if( system )
				system->vfunction53( param_2 );
			else
				((fn_00443299_Object *)this)->fn_00443299( param_2 );
		}
		break;
	case -2:
		{
			int values[25];
			for( i = 0x31; i <= 0x49; i++ )
				values[i - 0x31] = i;
			fn_004433a9_Object order( 25, values );
			int index = order.fn_00443430();
			while( index != -1 )
			{
				tRepairableShipSystem *system = dynamic_cast<tRepairableShipSystem *>( (tRepairableShipSystem *)((fn_004432c7_Object *)this)->fn_00443270( index ) );
				int damage = param_2 ? rand() % param_2 + 1 : 0;
				param_2 -= damage;
				if( system )
					system->vfunction53( damage );
				else
					((fn_00443299_Object *)this)->fn_00443299( damage );
				index = order.fn_00443430();
			}
			index = order.fn_0044347d();
			if( index != -1 )
			{
				tRepairableShipSystem *system = dynamic_cast<tRepairableShipSystem *>( (tRepairableShipSystem *)((fn_004432c7_Object *)this)->fn_00443270( index ) );
				if( system )
					system->vfunction53( param_2 );
				else
					((fn_00443299_Object *)this)->fn_00443299( param_2 );
			}
		}
		break;
	case -3:
		{
			tShieldGroup *shields = (tShieldGroup *)m08->field_ad4->vfunction93();
			if( shields )
			{
				tShieldSystem *systems[6];
				for( i = 0; i < 6; i++ )
				{
					systems[i] = shields->fn_00441226( i );
					if( systems[i] )
						systems[i]->vfunction53( param_2 );
					else
						((fn_00443299_Object *)this)->fn_00443299( param_2 );
				}
			}
			else
				((fn_00443299_Object *)this)->fn_00443299( param_2 );
		}
		break;
	case -4:
		{
			int values[5];
			for( i = 0x13; i <= 0x17; i++ )
				values[i - 0x13] = i;
			// The original passes 25 here too, so the constructor reads past the five values.
			fn_004433a9_Object order( 25, values );
			int index = order.fn_00443430();
			while( index != -1 )
			{
				tRepairableShipSystem *system = dynamic_cast<tRepairableShipSystem *>( (tRepairableShipSystem *)((fn_004432c7_Object *)this)->fn_00443270( index ) );
				int damage = param_2 ? rand() % param_2 + 1 : 0;
				param_2 -= damage;
				if( system )
					system->vfunction53( damage );
				else
					((fn_00443299_Object *)this)->fn_00443299( damage );
				index = order.fn_00443430();
			}
			index = order.fn_0044347d();
			if( index != -1 )
			{
				tRepairableShipSystem *system = dynamic_cast<tRepairableShipSystem *>( (tRepairableShipSystem *)((fn_004432c7_Object *)this)->fn_00443270( index ) );
				if( system )
					system->vfunction53( param_2 );
				else
					((fn_00443299_Object *)this)->fn_00443299( param_2 );
			}
		}
		break;
	case -5:
		{
			int count = 0;
			for( i = 0; i < 0x4a; i++ )
				if( i != 0xc && ((fn_004432c7_Object *)this)->fn_00443270( i ) )
					count++;
			if( count )
			{
				int done = 0;
				while( done < param_2 )
				{
					int index = rand() % 0x4a;
					if( index != 0xc )
					{
						tIndividualShipSystem *system = ((fn_004432c7_Object *)this)->fn_00443270( index );
						if( system )
						{
							int level = system->vfunction56() - 0x80;
							if( level < 1 )
								level = 0;
							system->vfunction55( level );
							done++;
						}
					}
				}
			}
		}
		break;
	}
}

#include "unsorted/tNetMsg_kDamageORHealSystem.h"

// HYPOTHESIS: the healing twin of 0x004434c3, with the same groups of systems; `this` is the
// tShipSystemManager whose m08 is field_0x8 here, though the table names the message class.
// FUNCTION: STARFLEETOP 0x004437f8
void tNetMsg_kDamageORHealSystem::fn_004437f8( int a, int b )
{
	int i;
	switch( a )
	{
	case -1:
		break;
	default:
		if( a > 0x1c && a <= 0x22 )
		{
			tShieldGroup *shields = (tShieldGroup *)((tShipSystemManager *)this)->m08->field_ad4->vfunction93();
			if( shields )
			{
				tShieldSystem *shield = shields->fn_00441226( a - 0x1d );
				if( shield )
					shield->vfunction54( b );
			}
		}
		else
		{
			tRepairableShipSystem *system = dynamic_cast<tRepairableShipSystem *>( (tRepairableShipSystem *)((fn_004432c7_Object *)this)->fn_00443270( a ) );
			if( system )
				system->vfunction54( b );
		}
		break;
	case -2:
		for( i = 0x31; i <= 0x49; i++ )
		{
			tRepairableShipSystem *system = dynamic_cast<tRepairableShipSystem *>( (tRepairableShipSystem *)((fn_004432c7_Object *)this)->fn_00443270( i ) );
			if( system )
				system->vfunction54( b );
		}
		break;
	case -3:
		{
			tShieldGroup *shields = (tShieldGroup *)((tShipSystemManager *)this)->m08->field_ad4->vfunction93();
			if( shields )
			{
				tShieldSystem *systems[6];
				for( i = 0; i < 6; i++ )
				{
					systems[i] = shields->fn_00441226( i );
					if( systems[i] )
						systems[i]->vfunction54( b );
				}
			}
		}
		break;
	case -4:
		for( i = 0x13; i <= 0x17; i++ )
		{
			tRepairableShipSystem *system = dynamic_cast<tRepairableShipSystem *>( (tRepairableShipSystem *)((fn_004432c7_Object *)this)->fn_00443270( i ) );
			if( system )
				system->vfunction54( b );
		}
		break;
	case -5:
		break;
	}
}

#include "unsorted/tEngineGroupSystem.h"
#include "unsorted/tNetMsg_kSetPercentage.h"

// HYPOTHESIS: sets the health of the same groups of systems as 0x004434c3 to the fraction b of its
// maximum; without c only a system above that is changed. `this` is the tShipSystemManager whose
// m08 is field_0x8 here, though the table names the message class.
// FUNCTION: STARFLEETOP 0x0044394c
void tNetMsg_kSetPercentage::fn_0044394c( int a, float b, unsigned char c )
{
	int i;
	switch( a )
	{
	case 0x1d:
	case 0x1e:
	case 0x1f:
	case 0x20:
	case 0x21:
	case 0x22:
		{
			tShieldGroup *shields = (tShieldGroup *)((tShipSystemManager *)this)->m08->field_ad4->vfunction93();
			if( shields )
			{
				tShieldSystem *shield = shields->fn_00441226( a - 0x1d );
				if( shield )
				{
					int level = (int)(shield->vfunction58() * b + 0.5f);
					if( c )
						shield->vfunction55( level );
					else if( level < shield->vfunction56() )
						shield->vfunction55( level );
				}
			}
		}
		break;
	case -1:
		((fn_004432c7_Object *)this)->fn_004432c7( b );
		// The original has no break here.
	default:
		{
			tRepairableShipSystem *system = dynamic_cast<tRepairableShipSystem *>( (tRepairableShipSystem *)((fn_004432c7_Object *)this)->fn_00443270( a ) );
			if( system )
			{
				int level = (int)(system->vfunction58() * b + 0.5f);
				if( c )
					system->vfunction55( level );
				else if( level < system->vfunction56() )
					system->vfunction55( level );
			}
		}
		break;
	case -2:
		for( i = 0x31; i <= 0x49; i++ )
		{
			tRepairableShipSystem *system = dynamic_cast<tRepairableShipSystem *>( (tRepairableShipSystem *)((fn_004432c7_Object *)this)->fn_00443270( i ) );
			if( system )
			{
				int level = (int)(system->vfunction58() * b + 0.5f);
				if( c )
					system->vfunction55( level );
				else if( level < system->vfunction56() )
					system->vfunction55( level );
			}
		}
		break;
	case -3:
		{
			tShieldGroup *shields = (tShieldGroup *)((tShipSystemManager *)this)->m08->field_ad4->vfunction93();
			if( shields )
			{
				tShieldSystem *systems[6];
				for( i = 0; i < 6; i++ )
				{
					systems[i] = shields->fn_00441226( i );
					if( systems[i] )
					{
						int level = (int)(systems[i]->vfunction58() * b + 0.5f);
						if( c )
							systems[i]->vfunction55( level );
						else if( level < systems[i]->vfunction56() )
							systems[i]->vfunction55( level );
					}
				}
			}
		}
		break;
	case -4:
		{
			tEngineGroupSystem *engines = ((tShipSystemManager *)this)->m08->field_ad4->vfunction89();
			if( engines )
			{
				tRepairableShipSystem *systems[5];
				for( i = 0; i < 5; i++ )
				{
					systems[i] = engines->fn_00439555( i );
					if( systems[i] )
					{
						int level = (int)(systems[i]->vfunction58() * b + 0.5f);
						if( c )
							systems[i]->vfunction55( level );
						else if( level < systems[i]->vfunction56() )
							systems[i]->vfunction55( level );
					}
				}
			}
		}
		break;
	case -5:
		{
			int count = 0;
			for( i = 0; i < 0x4a; i++ )
			{
				if( i != 0xc )
				{
					tIndividualShipSystem *system = ((fn_004432c7_Object *)this)->fn_00443270( i );
					if( system && system->vfunction56() > 0 )
						count++;
				}
			}
			if( count )
			{
				int done = 0;
				float limit = count * b;
				while( done < limit )
				{
					int index = rand() % 0x4a;
					if( index != 0xc )
					{
						tIndividualShipSystem *system = ((fn_004432c7_Object *)this)->fn_00443270( index );
						if( system && system->vfunction56() > 0 )
						{
							int level = system->vfunction56() - 0x80;
							if( level < 1 )
								level = 0;
							system->vfunction55( level );
							done++;
						}
					}
				}
			}
		}
		break;
	}
}

// HYPOTHESIS: scales the health of the same groups of systems by b, rounding when c is set. `this`
// is the tShipSystemManager whose m08 is field_0x8 here, though the table names the message class.
// FUNCTION: STARFLEETOP 0x00443c73
void tNetMsg_kSetPercentage::fn_00443c73( int a, float b, unsigned char c )
{
	int i;
	switch( a )
	{
	case -1:
		break;
	default:
		if( a > 0x1c && a <= 0x22 )
		{
			tShieldGroup *shields = (tShieldGroup *)((tShipSystemManager *)this)->m08->field_ad4->vfunction93();
			if( shields )
			{
				tShieldSystem *shield = shields->fn_00441226( a - 0x1d );
				if( shield )
				{
					int level = shield->vfunction56();
					if( c )
						level = (int)(level * b + 0.5f);
					else
						level = (int)(level * b);
					shield->vfunction55( level );
				}
			}
		}
		else
		{
			tRepairableShipSystem *system = dynamic_cast<tRepairableShipSystem *>( (tRepairableShipSystem *)((fn_004432c7_Object *)this)->fn_00443270( a ) );
			if( system )
			{
				int level = system->vfunction56();
				if( c )
					level = (int)(level * b + 0.5f);
				else
					level = (int)(level * b);
				system->vfunction55( level );
			}
		}
		break;
	case -2:
		for( i = 0x31; i <= 0x49; i++ )
		{
			tRepairableShipSystem *system = dynamic_cast<tRepairableShipSystem *>( (tRepairableShipSystem *)((fn_004432c7_Object *)this)->fn_00443270( i ) );
			if( system )
			{
				int level = system->vfunction56();
				if( c )
					level = (int)(level * b + 0.5f);
				else
					level = (int)(level * b);
				system->vfunction55( level );
			}
		}
		break;
	case -3:
		{
			tShieldGroup *shields = (tShieldGroup *)((tShipSystemManager *)this)->m08->field_ad4->vfunction93();
			if( shields )
			{
				tShieldSystem *systems[6];
				for( i = 0; i < 6; i++ )
				{
					systems[i] = shields->fn_00441226( i );
					if( systems[i] )
					{
						int level = systems[i]->vfunction56();
						if( c )
							level = (int)(level * b + 0.5f);
						else
							level = (int)(level * b);
						systems[i]->vfunction55( level );
					}
				}
			}
		}
		break;
	case -4:
		for( i = 0x13; i <= 0x17; i++ )
		{
			tRepairableShipSystem *system = dynamic_cast<tRepairableShipSystem *>( (tRepairableShipSystem *)((fn_004432c7_Object *)this)->fn_00443270( i ) );
			if( system )
			{
				int level = system->vfunction56();
				if( c )
					level = (int)(level * b + 0.5f);
				else
					level = (int)(level * b);
				system->vfunction55( level );
			}
		}
		break;
	case -5:
		break;
	}
}
