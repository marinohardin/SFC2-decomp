// Unit:      unsorted/nSwitch__tCentralObjectDirectory.cpp
// Functions: 0x00722850 to 0x00722920, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "Switch/ObjectDirectory.h"

#include "unsorted/nSwitch__tCentralObjectDirectory.h"

// MATCH-ONLY: the SDK's smart pointer assignments, defined here because SmartPtr.h only
// declares them; the original inlines them.
template< typename tnPtr >
inline tnPtr* tConstSmartPtr<tnPtr>::operator=( const tnPtr* pPtrCopy )
{
	if( fObject != pPtrCopy )
	{
		if( fObject != NULL )
		{
			fObject->Release();
		}

		if( pPtrCopy )
		{
			fObject = const_cast<tnPtr*>( pPtrCopy );
			fObject->AddRef();
		}
		else
		{
			fObject = NULL;
		}
	}

	return fObject;
}

template< typename tnPtr >
inline tSmartPtr<tnPtr>& tSmartPtr<tnPtr>::operator=( const tSmartPtr<tnPtr>& copy )
{
	tConstSmartPtr<tnPtr>::operator=( copy.Get() );
	return *this;
}

namespace nSwitch
{

// FUNCTION: STARFLEETOP 0x00722850
tCentralObjectDirectory::tCentralObjectDirectory( tDataHandler* owner )
	: tObjectDirectory( owner )
{
	f_e0 = f_bc;
}

// FUNCTION: STARFLEETOP 0x00722900
// MATCH-ONLY: the scalar deleting destructor is compiler-generated and has no source line, so
// it is written out as a member.
tCentralObjectDirectory* tCentralObjectDirectory::scalar_deleting_destructor( unsigned char flags )
{
	this->tCentralObjectDirectory::~tCentralObjectDirectory();
	if( flags & 1 )
		::operator delete( this );
	return this;
}

};

namespace nSwitch
{

// FUNCTION: STARFLEETOP 0x00722920
tCentralObjectDirectory::~tCentralObjectDirectory()
{
}

};

// The compiler's adjustor thunk of the deleting destructor, for the base at +0xb4.
// FUNCTION: STARFLEETOP 0x00723f80 ??_EtCentralObjectDirectory@nSwitch@@WLE@AEPAXI@Z
