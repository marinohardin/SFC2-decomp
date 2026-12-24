// Unit:      unsorted/fn_005D3000.cpp
// Functions: 0x005d30c2 to 0x005d3794, 12 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nSwitch__tUniqueName.h"
#include "Switch/Switch.h"
#include "Common/SmartPtr.h"
#include "unsorted/nSwitch__tAddress.h"
#include "unsorted/tObject_005d27f1.h"
#include "unsorted/fn_005d2a41_Object.h"

#include <new>
#include <typeinfo.h>

class tChatRelayS;
class tNotifyRelayS;
class tMessengerRelayS;
class tServerManager;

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

// HYPOTHESIS: the pointee's destructor is 0x005d28c1; its class is not known.
class fn_005d28c1_object
{
public:
	void fn_005d28c1();
};

// HYPOTHESIS: an owning pointer behind a flag, as 0x005d978b's object.
class fn_005d3794_object
{
public:
	fn_005d3794_object& operator=( const fn_005d3794_object& other );
	~fn_005d3794_object();

	char m_flag;
	fn_005d28c1_object* m_value;
};

// FUNCTION: STARFLEETOP 0x005d3264
tSmartPtr<nSwitch::tAddress> fn_005d2a41_Object::fn_005d3264()
{
	if( !m_38.IsValid() )
	{
		m_38 = m_04->fn_00713fd0( typeid( tChatRelayS ) );
	}

	return m_38;
}

// FUNCTION: STARFLEETOP 0x005d3335
tSmartPtr<nSwitch::tAddress> fn_005d2a41_Object::fn_005d3335()
{
	if( !m_3c.IsValid() )
	{
		m_3c = m_04->fn_00713fd0( typeid( tNotifyRelayS ) );
	}

	return m_3c;
}

// FUNCTION: STARFLEETOP 0x005d3406
tSmartPtr<nSwitch::tAddress> fn_005d2a41_Object::fn_005d3406()
{
	if( !m_40.IsValid() )
	{
		m_40 = m_04->fn_00713fd0( typeid( tMessengerRelayS ) );
	}

	return m_40;
}

// HYPOTHESIS: tObject_005d27f1, the name callers use, is the class laid out as
// fn_005d2a41_Object (see unsorted/fn_005D27BB.cpp); its header declares no members, so they are
// reached through a cast.
// FUNCTION: STARFLEETOP 0x005d3679
tSmartPtr<nSwitch::tAddress> tObject_005d27f1::fn_005d3679()
{
	fn_005d2a41_Object* object = (fn_005d2a41_Object*)this;
	if( !object->m_4c.IsValid() )
	{
		object->m_4c = object->m_04->fn_00713fd0( typeid( tServerManager ) );
	}

	return object->m_4c;
}

// FUNCTION: STARFLEETOP 0x005d374a
fn_005d3794_object& fn_005d3794_object::operator=( const fn_005d3794_object& other )
{
	fn_005d28c1_object* value = m_value;
	if( value != other.m_value )
	{
		if( m_flag )
		{
			if( value )
			{
				value->fn_005d28c1();
				operator delete( value );
			}
		}
		m_flag = other.m_flag;
		fn_005d28c1_object* released = other.m_value;
		const_cast<fn_005d3794_object&>( other ).m_flag = 0;
		m_value = released;
	}
	else if( other.m_flag )
	{
		m_flag = 1;
		const_cast<fn_005d3794_object&>( other ).m_flag = 0;
	}

	return *this;
}

// FUNCTION: STARFLEETOP 0x005d3794
fn_005d3794_object::~fn_005d3794_object()
{
	if( m_flag )
	{
		fn_005d28c1_object* value = m_value;
		if( value )
		{
			value->fn_005d28c1();
			operator delete( value );
		}
	}
}
