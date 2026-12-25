// Unit:      unsorted/nSwitch__tSwitch.cpp
// Functions: 0x007136f0 to 0x00713a20, 5 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <new>
#include "Switch/Switch.h"
#include "Switch/SwitchDirectory.h"
#include "unsorted/fn_00714cb0_elem.h"
#include "unsorted/nSwitch__tCentralObjectDirectory.h"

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

namespace nSwitch
{

// FUNCTION: STARFLEETOP 0x007136f0
tSwitch::tSwitch()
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
void* tSwitch::scalar_deleting_destructor(unsigned char flags)
{
	// MATCH-ONLY: spells out the compiler-generated deleting destructor, since the
	// harness annotates a function by definition and cannot name the generated one.
	this->tSwitch::~tSwitch();
	if (flags & 1)
		::operator delete(this);
	return this;
}

}
