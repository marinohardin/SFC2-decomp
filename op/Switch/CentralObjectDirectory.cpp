// Unit:      Switch/CentralObjectDirectory.cpp
// Functions: 0x00722940 to 0x00722940, 1 in op/UNITS.tsv
// Evidence:  assert-path (the original's assertion strings name this file)
// Profile:   sdk-release (harness/units.json)

#include "Common/Exceptions/Validate.h"
#include "Common/Thread/Optex.h"
#include "Common/Thread/SingleAccessWrapper.h"
#include "unsorted/fn_0042a0e4_guard.h"
#include "unsorted/fn_00727a40_owner.h"
#include "unsorted/nSwitch__tCentralObjectDirectory.h"
#include "unsorted/nSwitch__tMessageCache.h"
#include "unsorted/tJobManager.h"

#include <list>
#include <map>

typedef std::map< nSwitch::tUniqueName, fn_00727a40_owner* > fn_00723b10_map;

// Declared only: the definition is in unsorted/fn_00723700.cpp.
template<> fn_00723b10_map::_Imp::iterator fn_00723b10_map::_Imp::find( const nSwitch::tUniqueName& _Kv );

// MATCH-ONLY: the wrapper whose Lock (0x0071bcf0) and Done (0x0072cae0) the original shares,
// folded, with the directory's own wrappers; the evidence names only this one.
typedef std::list< tJobManager::tJob > fn_0071bcf0_list;
typedef tSingleAccessWrapper< fn_0071bcf0_list > fn_0071bcf0_wrapper;

// MATCH-ONLY: tOptex::tGuard where the original expands the constructor and calls the destructor.
class fn_00722940_guard
{
public:
	__forceinline fn_00722940_guard( tOptex* optex ) : fOptex( optex )
	{
		fNeedToLeave = true;
		fOptex->Enter();
	}
	__forceinline ~fn_00722940_guard()
	{
		( (tOptex::tGuard*)this )->tGuard::~tGuard();
	}

private:
	bool	fNeedToLeave;
	tOptex*	fOptex;
};

// MATCH-ONLY: the access pointer Lock builds, under a name of its own, with the expansions of
// 0x00722940: Done and operator-> expand the guard's constructor, Second is the operator-> that
// calls it, and the destructor calls the shared Done.
template< typename tnPtrType >
class fn_00722940_pointer
{
public:
	fn_00722940_pointer( fn_00722940_pointer* )
	{
	}
	__forceinline ~fn_00722940_pointer()
	{
		( (fn_0071bcf0_wrapper::iPtr*)this )->Done();
	}
	__forceinline tnPtrType* operator->()
	{
		fn_00722940_guard guard( (tOptex*)&fAccess );
		return fPointer;
	}
	__forceinline tnPtrType* Second()
	{
		fn_0042a0e4_guard guard( (tOptex*)&fAccess );
		return fPointer;
	}
	__forceinline void Done()
	{
		fn_00722940_guard guard( (tOptex*)&fAccess );
		if( fPointer != NULL )
		{
			fPointerGuard->fPointerOptex.Leave();
			fPointer = NULL;
		}
	}

private:
	struct tAccess
	{
		int32u	fOptex[ sizeof( tOptex ) / 4 ];
		__forceinline ~tAccess()
		{
			( (tOptex*)this )->tOptex::~tOptex();
		}
	};
	struct tWrapper
	{
		tnPtrType*		fpPointer;
		mutable tOptex	fPointerOptex;
	};

	tAccess			fAccess;
	tnPtrType*		fPointer;
	const tWrapper*	fPointerGuard;
};

// MATCH-ONLY: leaves no code. Its calls before the second exit of 0x00722940 take shares of VC6's
// inline budget, so that the smart pointer's destructor (0x00579eca) stays a call at the first exit
// and is expanded at the second, as in the original; what used that budget is not recovered.
inline int fn_00722940_budget( const int* p )
{
	return p[0];
}

namespace nSwitch
{
// Looks a name up; one the directory does not know gets a message cache until its address arrives.
// A second argument other than 0 is noted on the name's entry.
// FUNCTION: STARFLEETOP 0x00722940
tConstSmartPtr<tAddress> tCentralObjectDirectory::fn_slot21( const tUniqueName& name, int32u arg2 )
{
	typedef fn_00722940_pointer< fn_00723b10_map > iNamesPtr;
	// MATCH-ONLY: Lock returns its pointer through a hidden argument; written out here, it can build
	// the pointer class above in place.
	typedef iNamesPtr* (fn_0071bcf0_wrapper::*iNamesLock)( iNamesPtr* );
	fn_0071bcf0_wrapper::iPtr (fn_0071bcf0_wrapper::*lock)() = &fn_0071bcf0_wrapper::Lock;

	iNamesPtr names = ( ( (fn_0071bcf0_wrapper&)f_e4 ).*(iNamesLock)lock )( &names );
	fn_00727a40_owner* pNameInfo = fn_slot29( name );
	if( pNameInfo )
	{
		names.Done();
		if( arg2 )
			pNameInfo->fn_007276a0( arg2 );
		return pNameInfo->fn_00727a40();
	}
	else
	{
		tSmartPtr<tAddress> address = fn_slot15( name, (int32u)new tMessageCache, true, NULL );
		if( arg2 )
		{
			iNamesPtr pObjectIDCache = ( ( (fn_0071bcf0_wrapper&)f_e4 ).*(iNamesLock)lock )( &pObjectIDCache );
			fn_00723b10_map::iterator result = pObjectIDCache->find( name );
			if( !( result != pObjectIDCache.Second()->end() ) )
			{
				nException::tValidationFailed failed( "result != pObjectIDCache->end()", "F:\\Projects\\Taldren\\Projects\\Switch\\CentralObjectDirectory.cpp", 79 );
				failed.ReportException();
			}
			fn_00727a40_owner* pNewInfo = result->second;
			pObjectIDCache.Done();
			pNewInfo->fn_007276a0( arg2 );
		}
		fn_00722940_budget( (const int*)this ); fn_00722940_budget( (const int*)this ); fn_00722940_budget( (const int*)this ); fn_00722940_budget( (const int*)this );
		fn_00722940_budget( (const int*)this ); fn_00722940_budget( (const int*)this ); fn_00722940_budget( (const int*)this ); fn_00722940_budget( (const int*)this );
		fn_00722940_budget( (const int*)this ); fn_00722940_budget( (const int*)this ); fn_00722940_budget( (const int*)this ); fn_00722940_budget( (const int*)this );
		fn_00722940_budget( (const int*)this );
		return address;
	}
}
}
