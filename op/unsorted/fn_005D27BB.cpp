#include "unsorted/nSwitch__tUniqueName.h"
#include "Switch/Switch.h"
#include "Common/SmartPtr.h"
#include "unsorted/nSwitch__tAddress.h"
#include "unsorted/tAddressMgr.h"
#include "unsorted/tObject_005d27f1.h"

#include <typeinfo.h>

class tClockRelayS;
class tShipRelayS;
class tEconomyRelayS;
class tDataBaseHandler;
class tMapRelayS;
class tCharacterRelayS;
class tMissionMatcherRelayS;

// MATCH-ONLY: the original's smart pointer default constructors are inline (SmartPtr.h only
// declares them).
template< typename tnPtr >
inline tConstSmartPtr<tnPtr>::tConstSmartPtr() :
	fObject( NULL )
{
}

template< typename tnPtr >
inline tSmartPtr<tnPtr>::tSmartPtr()
{
}

// MATCH-ONLY: the copy constructor, the assignment from another smart pointer and IsValid, defined
// here because SmartPtr.h only declares them; the original inlines them.
template< typename tnPtr >
inline tSmartPtr<tnPtr>::tSmartPtr( const tSmartPtr<tnPtr>& copy ) :
	tConstSmartPtr<tnPtr>( copy )
{
}

template< typename tnPtr >
inline tSmartPtr<tnPtr>& tSmartPtr<tnPtr>::operator=( const tSmartPtr<tnPtr>& copy )
{
	operator=( copy.Get() );
	return *this;
}

template< typename tnPtr >
inline bool tConstSmartPtr<tnPtr>::IsValid() const
{
	return fObject != NULL;
}

#include "unsorted/fn_005d2a41_Object.h"
#include "unsorted/fn_005d3794_object.h"

#include <stdlib.h>

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x005d27a5
void fn_005d27a5()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: the owner of the global the function below fills is not known. Its atexit destructor
// runs once behind a guard bit, the shape VC6 gives a static data member.
class g_00c388d8_Owner
{
public:
	static fn_005d3794_object g_00c388d8;
};

// FUNCTION: STARFLEETOP 0x005d27d6
// FUNCTION: STARFLEETOP 0x005d27ca
// FUNCTION: STARFLEETOP 0x005d27bb
fn_005d3794_object g_00c388d8_Owner::g_00c388d8;

// FUNCTION: STARFLEETOP 0x005d27f1
tObject_005d27f1* fn_005d27f1()
{
	if( !g_00c388d8_Owner::g_00c388d8.m_value )
	{
		g_00c388d8_Owner::g_00c388d8 = fn_005d3794_object( (fn_005d28c1_object*)new fn_005d2a41_Object );
	}

	return (tObject_005d27f1*)g_00c388d8_Owner::g_00c388d8.m_value;
}

// FUNCTION: STARFLEETOP 0x005d285b
fn_005d2a41_Object::fn_005d2a41_Object() :
	m_00( false )
{
	fn_005d2a58();
}

// FUNCTION: STARFLEETOP 0x005d28c1
fn_005d2a41_Object::~fn_005d2a41_Object()
{
	fn_005d2b03();
}

// FUNCTION: STARFLEETOP 0x005d2a41
void fn_005d2a41_Object::fn_005d2a41()
{
	m_04 = nSwitch::tSwitch::fn_00713b20();
	fn_005d2a58();
	m_00 = true;
}

// FUNCTION: STARFLEETOP 0x005d2a58
void fn_005d2a41_Object::fn_005d2a58()
{
	m_08 = NULL;
	m_0c = NULL;
	m_10 = NULL;
	m_14 = NULL;
	m_18 = NULL;
	m_1c = NULL;
	m_20 = NULL;
	m_24 = NULL;
	m_28 = NULL;
	m_2c = NULL;
	m_30 = NULL;
	m_34 = NULL;
	m_38 = NULL;
	m_3c = NULL;
	m_40 = NULL;
	m_44 = NULL;
	m_48 = NULL;
	m_4c = NULL;
}

// FUNCTION: STARFLEETOP 0x005d2b03
void fn_005d2a41_Object::fn_005d2b03()
{
	m_00 = false;
	fn_005d2a58();
}

// The name: this returns the address of tClockRelayS, and the original's validate text
// "tAddressMgr::Instance()->GetClockRelayAddress()" names the getter. The cast is explained at
// 0x005d2d7e below.
// FUNCTION: STARFLEETOP 0x005d2b0b
tSmartPtr<nSwitch::tAddress> tAddressMgr::GetClockRelayAddress()
{
	fn_005d2a41_Object* object = (fn_005d2a41_Object*)this;
	if( !object->m_08.IsValid() )
	{
		object->m_08 = object->m_04->fn_00713fd0( typeid( tClockRelayS ) );
	}

	return object->m_08;
}

// FUNCTION: STARFLEETOP 0x005d2bdc
tSmartPtr<nSwitch::tAddress> fn_005d2a41_Object::fn_005d2bdc()
{
	if( !m_0c.IsValid() )
	{
		m_0c = m_04->fn_00713fd0( typeid( tShipRelayS ) );
	}

	return m_0c;
}

// FUNCTION: STARFLEETOP 0x005d2cad
tSmartPtr<nSwitch::tAddress> fn_005d2a41_Object::fn_005d2cad()
{
	if( !m_10.IsValid() )
	{
		m_10 = m_04->fn_00713fd0( typeid( tEconomyRelayS ) );
	}

	return m_10;
}

// HYPOTHESIS: tAddressMgr and tObject_005d27f1, the names callers use, are the class laid out above
// as fn_005d2a41_Object: these functions have the form of the two before them and use the same
// members. The headers declare no members, so they are reached through a cast.
// FUNCTION: STARFLEETOP 0x005d2d7e
tSmartPtr<nSwitch::tAddress> tAddressMgr::fn_005d2d7e()
{
	fn_005d2a41_Object* object = (fn_005d2a41_Object*)this;
	if( !object->m_14.IsValid() )
	{
		object->m_14 = object->m_04->fn_00713fd0( typeid( tDataBaseHandler ) );
	}

	return object->m_14;
}

// FUNCTION: STARFLEETOP 0x005d2e4f
tSmartPtr<nSwitch::tAddress> tAddressMgr::GetMapRelayAddress()
{
	fn_005d2a41_Object* object = (fn_005d2a41_Object*)this;
	if( !object->m_18.IsValid() )
	{
		object->m_18 = object->m_04->fn_00713fd0( typeid( tMapRelayS ) );
	}

	return object->m_18;
}

// FUNCTION: STARFLEETOP 0x005d2f20
tSmartPtr<nSwitch::tAddress> tAddressMgr::GetCharacterRelayAddress()
{
	fn_005d2a41_Object* object = (fn_005d2a41_Object*)this;
	if( !object->m_1c.IsValid() )
	{
		object->m_1c = object->m_04->fn_00713fd0( typeid( tCharacterRelayS ) );
	}

	return object->m_1c;
}

// FUNCTION: STARFLEETOP 0x005d2ff1
tSmartPtr<nSwitch::tAddress> tObject_005d27f1::fn_005d2ff1()
{
	fn_005d2a41_Object* object = (fn_005d2a41_Object*)this;
	if( !object->m_2c.IsValid() )
	{
		object->m_2c = object->m_04->fn_00713fd0( typeid( tMissionMatcherRelayS ) );
	}

	return object->m_2c;
}
