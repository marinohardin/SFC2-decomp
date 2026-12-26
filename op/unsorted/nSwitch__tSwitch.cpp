// Unit:      unsorted/nSwitch__tSwitch.cpp
// Functions: 0x007136f0 to 0x00713a20, 5 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <new>
#include "Switch/Switch.h"
#include "Switch/SwitchDirectory.h"
#include "unsorted/fn_00714cb0_elem.h"
#include "unsorted/nSwitch__tCentralObjectDirectory.h"
#include "unsorted/nSwitch__tProxyObjectDirectory.h"

// HYPOTHESIS: the object at tSwitch +0xe4; the destructor calls slot 5, then deletes it.
class fn_00713a20_e4_object
{
public:
	virtual ~fn_00713a20_e4_object();
	virtual void fn_slot1();
	virtual void fn_slot2();
	virtual void fn_slot3();
	virtual void fn_slot4();
	virtual void fn_slot5();
};

// HYPOTHESIS: the object at tSwitch +0xe8; only its virtual destructor is seen.
class fn_00713a20_e8_object
{
public:
	virtual ~fn_00713a20_e8_object();
};

// MATCH-ONLY: the SDK's smart pointer members, defined here because SmartPtr.h only declares
// them; the original inlines them.
template< typename tnPtr >
inline tConstSmartPtr<tnPtr>::tConstSmartPtr() :
	fObject( NULL )
{
}

template< typename tnPtr >
inline tSmartPtr<tnPtr>::tSmartPtr()
{
}

// Only this class's assignment: the object directory's is called out of line (0x00714cd0).
inline nSwitch::tSwitchDirectory* tSmartPtr<nSwitch::tSwitchDirectory>::operator=( nSwitch::tSwitchDirectory* pPtr )
{
	if( fObject != pPtr )
	{
		if( fObject )
		{
			fObject->Release();
		}
		if( pPtr )
		{
			fObject = pPtr;
			pPtr->AddRef();
			return fObject;
		}
		fObject = 0;
	}
	return fObject;
}

// MATCH-ONLY: the same assignment for the proxy directory, which the second constructor inlines.
inline nSwitch::tProxyObjectDirectory* tSmartPtr<nSwitch::tProxyObjectDirectory>::operator=( nSwitch::tProxyObjectDirectory* pPtr )
{
	if( fObject != pPtr )
	{
		if( fObject )
		{
			fObject->Release();
		}
		if( pPtr )
		{
			fObject = pPtr;
			pPtr->AddRef();
			return fObject;
		}
		fObject = 0;
	}
	return fObject;
}

// Only this class's copy: the object directory's is called out of line (0x00714cb0).
inline tSmartPtr<nSwitch::tInterSwitchConnection>::tSmartPtr( const tSmartPtr<nSwitch::tInterSwitchConnection>& copy ) :
	tConstSmartPtr<nSwitch::tInterSwitchConnection>( copy )
{
}

namespace nSwitch
{

// FUNCTION: STARFLEETOP 0x007136f0
nSwitch::tSwitch::tSwitch()
	: f_bc( true ),
	  f_e0( 60 ),
	  f_e4( 0 ),
	  f_e8( 0 )
{
	f_b4 = (fn_00714cb0_elem*)new tCentralObjectDirectory( this );
	f_b8 = new tSwitchDirectory( f_b4, tSmartPtr<tInterSwitchConnection>() );
	((tObjectDirectory*)f_b4.Get())->fn_slot11( f_b8.Get()->fn_00720d30() );
}

// FUNCTION: STARFLEETOP 0x00713850
void* nSwitch::tSwitch::scalar_deleting_destructor(unsigned char flags)
{
	// MATCH-ONLY: spells out the compiler-generated deleting destructor, since the
	// harness annotates a function by definition and cannot name the generated one.
	this->tSwitch::~tSwitch();
	if (flags & 1)
		::operator delete(this);
	return this;
}

// HYPOTHESIS: a counted object whose count is at +0xb4; its class is not known.
struct fn_00713870_object
{
	char field_00[0xb4];
	tRefCount field_b4;
};

// HYPOTHESIS: a pointer that releases the object it holds; its class is not known.
class fn_00713870_owner
{
public:
	void fn_00713870();

	fn_00713870_object* field_00;
};

// FUNCTION: STARFLEETOP 0x00713870
void fn_00713870_owner::fn_00713870()
{
	if ( field_00 )
		field_00->field_b4.Release();
}

// MATCH-ONLY: the original assigns to f_b4 itself and expands the assignment here; the
// constructor above calls that assignment out of line (0x00714cd0), so this one goes through
// a cast to the class it allocates.
// FUNCTION: STARFLEETOP 0x00713890
nSwitch::tSwitch::tSwitch( tSmartPtr<tInterSwitchConnection> defaultPipe )
	: f_bc( false ),
	  f_e0( 60 ),
	  f_e4( 0 ),
	  f_e8( 0 )
{
	(tSmartPtr<tProxyObjectDirectory>&)f_b4 = new tProxyObjectDirectory( this );
	f_b8 = new tSwitchDirectory( f_b4, defaultPipe );
}

// FUNCTION: STARFLEETOP 0x00713a20
nSwitch::tSwitch::~tSwitch()
{
	if( f_e4 )
	{
		f_e4->fn_slot5();
		delete f_e4;
		f_e4 = 0;
	}
	if( f_e8 )
	{
		delete f_e8;
		f_e8 = 0;
	}
	((tObjectDirectory*)f_b4.Get())->fn_slot23( (int32u*)this );
}

}
