// Unit:      unsorted/nSwitch__tAddress.cpp
// Functions: 0x00716bc0 to 0x00716f00, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#define SWITCH_ADDRESS_MEMBERS	// MATCH-ONLY: the members of tAddress instead of padding

#include <new>
#include "Common/Callback.h"
#include "unsorted/nSwitch__tAddress.h"

// HYPOTHESIS: the SDK defines this destructor inline in its header; the original inlines it
// into ~tAddress.
inline tOptex::~tOptex()
{
	if( fUse != tThreadState::kIgnoreThreadObject )
	{
		if( fUseCriticalSections && fpSharedInfo != NULL )
		{
			::DeleteCriticalSection( &fpSharedInfo->fCriticalSection );
		}

		if( fEvent != NULL )
		{
			::CloseHandle( fEvent );
		}

		if( fFileMapping == NULL )
		{
			delete fpSharedInfo;
		}
		else
		{
			::UnmapViewOfFile( fpSharedInfo );
			::CloseHandle( fFileMapping );
		}
	}
}

namespace nSwitch
{

// FUNCTION: STARFLEETOP 0x00716bc0
void* tAddress::scalar_deleting_destructor(unsigned char flags)
{
	// MATCH-ONLY: spells out the compiler-generated deleting destructor, since the
	// harness annotates a function by definition and cannot name the generated one.
	this->tAddress::~tAddress();
	if (flags & 1)
		::operator delete(this);
	return this;
}

// HYPOTHESIS: every byte agrees; the one difference is the name of the callee 0x00702d80, claimed as
// ~tRefCount (unsorted/tRefCount.cpp), which the library matches name as another class's destructor.
// FUNCTION: STARFLEETOP 0x00716f00
tAddress::~tAddress()
{
	delete field_34;
}

}
