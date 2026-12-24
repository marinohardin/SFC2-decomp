// Unit:      unsorted/tCharacterCtlrS.cpp
// Functions: 0x00598cf1 to 0x00598d0d, 2 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tCharacterCtlrS.h"

#include <vector>
#include "Common/SmartPtr.h"
#include "Common/Thread/SingleAccessWrapper.h"
#include "unsorted/fn_00599c87_tree.h"
#include "unsorted/tAccessPointer_0060422e.h"

// The SDK's inline tOptex destructor, the same body tClientCharacter.cpp claims as the game's
// copy (0x004296c8). The original sets no unwind state before calling it.
// MATCH-ONLY: the SDK declares no throw(); the build otherwise keeps the unwind state store
// (as in unsorted/fn_005C8700.cpp).
inline tOptex::~tOptex() throw()
{
	if (fUse != tThreadState::kIgnoreThreadObject) {
		if (fUseCriticalSections && fpSharedInfo != NULL)
			::DeleteCriticalSection(&fpSharedInfo->fCriticalSection);
		if (fEvent != NULL)
			::CloseHandle(fEvent);
		if (fFileMapping == NULL) {
			delete fpSharedInfo;
		} else {
			::UnmapViewOfFile(fpSharedInfo);
			::CloseHandle(fFileMapping);
		}
	}
}

// MATCH-ONLY: inline in the SDK, as in unsorted/tClientCharacter.cpp, which claims its
// out-of-line copy (0x00429a18).
inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

// MATCH-ONLY: expanded inline here; unsorted/fn_0059A000.cpp claims the out-of-line copy
// (0x0059a25d).
inline fn_0059a25d_Object::~fn_0059a25d_Object()
{
	fn_0059a416();
}

template< typename tnPtr >
inline tSmartPtr<tnPtr>::tSmartPtr( const tSmartPtr<tnPtr>& copy ) :
	tConstSmartPtr<tnPtr>( copy )
{
}

// MATCH-ONLY: the cast names the folded Done (0x005f4352) by its one symbol, as
// unsorted/fn_0042C000.cpp does.
template<> inline tAccessPointer<std::vector<int>, tSingleAccessWrapper<std::vector<int> > >::~tAccessPointer()
{
	reinterpret_cast<tAccessPointer_0060422e*>(this)->Done();
}

// MATCH-ONLY: the exe folds the wrapper's Lock (0x0042c709), the pointer's operator* (0x00604259)
// and its Done (0x005f4352) with other instantiations; the casts name each by its one symbol.
// FUNCTION: STARFLEETOP 0x00598cf1
// FUNCTION: STARFLEETOP 0x00598d0d
tCharacterCtlrS::~tCharacterCtlrS()
{
	tOptex::tGuard guard( &field_08 );
	tSingleAccessWrapper< std::vector< int > >::iPtr addresses = ( (tSingleAccessWrapper< std::vector< int > >&)field_304 ).Lock();

	for( fn_00599c87_tree::iterator it = ( (fn_00599c87_tree&)*(tAccessPointer< int, int >&)addresses ).begin();
		it != ( (fn_00599c87_tree&)*(tAccessPointer< int, int >&)addresses ).end(); it.fn_00599b2b() )
	{
		tSmartPtr< nSwitch::tAddress > address( it._Ptr->_Value.m00 );
		address.Get()->fn_00717d90( it._Ptr->_Value.m04 );
	}
	( (fn_00599c87_tree&)*(tAccessPointer< int, int >&)addresses ).fn_00599add();
	( (tAccessPointer_0060422e&)addresses ).Done();

	if( field_31c )
	{
		delete field_31c;
		field_31c = 0;
	}
}
