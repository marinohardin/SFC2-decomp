// Unit:      unsorted/fn_00727370.cpp
// Functions: 0x00727370 to 0x00727a70, 13 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "Common/Thread/Optex.h"
#include "Common/Thread/SingleAccessWrapper.h"
#include "unsorted/fn_00429a18_guard.h"
#include "unsorted/fn_006724f0_pair.h"
#include "unsorted/fn_006d2e00_tree.h"
#include "unsorted/fn_00717300_owner.h"
#include "unsorted/fn_00727690_objm30.h"
#include "unsorted/fn_0072a3d0_tree.h"
#include "unsorted/fn_0072d3b0_elem.h"
#include "unsorted/nSwitch__tAddress.h"
#include "unsorted/tJobManager.h"

#include <list>
#include <map>

// MATCH-ONLY: the owner's wrapper of its map of addresses, whose destructor expands ~tOptex; under
// tOptex's own name the body would be expanded in 0x007276a0 and 0x00727890 too, where the original
// calls the game's copy (0x004296c8).
class fn_00727500_addresses
{
public:
	typedef std::map< int32u, nSwitch::tAddress > iAddresses;
	typedef tSingleAccessWrapper< iAddresses > iWrapper;

	fn_00727500_addresses( iAddresses* pointer ) :
		fpPointer( pointer ),
		fPointerOptex( tThreadState::GetCurThreadState()->DefaultThreadObjectUse() )
	{
	}
	~fn_00727500_addresses();
	operator iWrapper*() { return (iWrapper*)this; }

protected:
	iAddresses*			fpPointer;
	fn_004296c8_optex	fPointerOptex;
};
#define FN_00727A40_OWNER_ADDRESSES fn_00727500_addresses
#include "unsorted/fn_00727a40_owner.h"

#include <new>

// The SDK's inline members, which their headers only declare.
template< typename tnPtr >
inline tSmartPtr<tnPtr>::tSmartPtr( tnPtr* pObject ) :
	tConstSmartPtr<tnPtr>( pObject )
{
}

// MATCH-ONLY: the original expands tOptex::Enter in the first Delete of 0x00727500 and calls it in
// the second, so the body stands on a class that adds nothing to tOptex.
class fn_00727500_optex : public tOptex
{
public:
	void Enter();
};

inline void fn_00727500_optex::Enter()
{
	if( fUse == tThreadState::kIgnoreThreadObject )
	{
		return;
	}

	if( fUseCriticalSections )
	{
		::EnterCriticalSection( &( fpSharedInfo->fCriticalSection ) );
		return;
	}

	if( TryEnter() )
	{
		return;
	}

	int32u threadId = ::GetCurrentThreadId();

	if( ::InterlockedIncrement( &fpSharedInfo->fLockCount ) == 1 )
	{
		fpSharedInfo->fThreadId = threadId;
		fpSharedInfo->fRecurseCount = 1;
	}
	else
	{
		if( fpSharedInfo->fThreadId == threadId )
		{
			fpSharedInfo->fRecurseCount++;
		}
		else
		{
			::WaitForSingleObject( fEvent, INFINITE );

			fpSharedInfo->fThreadId = threadId;
			fpSharedInfo->fRecurseCount = 1;
		}
	}
}

// MATCH-ONLY: the map's delete, with its destructor by the name the symbol table gives it (0x0072a3d0).
inline void fn_00727500_delete( fn_00727a40_owner::iAddresses* addresses )
{
	( (fn_0072a3d0_tree*)addresses )->fn_0072a3d0();
	operator delete( addresses );
}

// MATCH-ONLY: the wrapper's Delete with the expanded Enter, for the call the owner's destructor makes.
class fn_00727500_wrapper : public tSingleAccessWrapper< fn_00727a40_owner::iAddresses >
{
public:
	void Delete()
	{
		static_cast< fn_00727500_optex& >( fPointerOptex ).Enter();
		if( fpPointer != NULL )
		{
			fn_00727500_delete( fpPointer );
			fpPointer = NULL;
		}
		fPointerOptex.Leave();
	}
};

template<> inline void tSingleAccessWrapper< fn_00727a40_owner::iAddresses >::Delete()
{
	fPointerOptex.Enter();
	if( fpPointer != NULL )
	{
		fn_00727500_delete( fpPointer );
		fpPointer = NULL;
	}
	fPointerOptex.Leave();
}

inline fn_00727500_addresses::~fn_00727500_addresses()
{
	( (iWrapper*)this )->Delete();
}

// FUNCTION: STARFLEETOP 0x007273e0
fn_00727a40_owner::fn_00727a40_owner() :
	m_30( new nSwitch::tAddress ),
	pad34( new iAddresses )
{
}

// FUNCTION: STARFLEETOP 0x00727500
fn_00727a40_owner::~fn_00727a40_owner()
{
	( (fn_00727500_wrapper&)pad34 ).Delete();
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
#include "unsorted/fn_00727680_owner.h"






// FUNCTION: STARFLEETOP 0x00727680
int fn_00727680_owner::fn_00727680(int a1)
{
	return fn_00715500(a1);
}

#include "unsorted/fn_00727690_objm30.h"






#include "unsorted/fn_00727690_owner.h"








// FUNCTION: STARFLEETOP 0x00727690
int fn_00727690_owner::fn_00727690(int a1)
{
	return m_30->fn_00716ff0(a1);
}

// MATCH-ONLY: tOptex::Leave under a name of its own. The original expands it once in 0x007276a0 and
// 0x00727890 and calls the game's copy (0x004297fa) everywhere else.
class fn_007276a0_optex : public tOptex
{
public:
	__forceinline void Leave()
	{
		if( fUse != tThreadState::kIgnoreThreadObject )
		{
			if( fUseCriticalSections )
			{
				::LeaveCriticalSection( &fpSharedInfo->fCriticalSection );
			}
			else if( --fpSharedInfo->fRecurseCount > 0 )
			{
				::InterlockedDecrement( &fpSharedInfo->fLockCount );
			}
			else
			{
				fpSharedInfo->fThreadId = 0;
				if( ::InterlockedDecrement( &fpSharedInfo->fLockCount ) > 0 )
				{
					::SetEvent( fEvent );
				}
			}
		}
	}
};

// MATCH-ONLY: tOptex::tGuard three times: its destructor expanded with Leave called, expanded with
// Leave expanded, and called (0x00429a18).
class fn_007276a0_guard
{
public:
	__forceinline fn_007276a0_guard( tOptex* optex ) : fOptex( optex )
	{
		fNeedToLeave = true;
		fOptex->Enter();
	}
	__forceinline ~fn_007276a0_guard()
	{
		if( fNeedToLeave )
			fOptex->Leave();
	}

private:
	bool	fNeedToLeave;
	tOptex*	fOptex;
};

class fn_007276a0_guard_expanded
{
public:
	__forceinline fn_007276a0_guard_expanded( tOptex* optex ) : fOptex( optex )
	{
		fNeedToLeave = true;
		fOptex->Enter();
	}
	__forceinline ~fn_007276a0_guard_expanded()
	{
		if( fNeedToLeave )
			( (fn_007276a0_optex*)fOptex )->Leave();
	}

private:
	bool	fNeedToLeave;
	tOptex*	fOptex;
};

class fn_007276a0_guard_called
{
public:
	__forceinline fn_007276a0_guard_called( tOptex* optex ) : fOptex( optex )
	{
		fNeedToLeave = true;
		fOptex->Enter();
	}
	__forceinline ~fn_007276a0_guard_called()
	{
		( (tOptex::tGuard*)this )->tGuard::~tGuard();
	}

private:
	bool	fNeedToLeave;
	tOptex*	fOptex;
};

// MATCH-ONLY: the access pointer to the map of addresses, with the guards above; tnGuard is the one
// its destructor uses. Lock builds the object where its hidden argument points; the constructor only
// takes what that call returns.
template< typename tnGuard >
class fn_007276a0_pointer
{
public:
	typedef std::map< int32u, nSwitch::tAddress > iAddresses;

	fn_007276a0_pointer( fn_007276a0_pointer* )
	{
	}
	__forceinline ~fn_007276a0_pointer()
	{
		tnGuard lock( (tOptex*)&fAccess );
		Clear();
	}
	__forceinline iAddresses* operator->()
	{
		fn_007276a0_guard lock( (tOptex*)&fAccess );
		return fPointer;
	}
	__forceinline void Done()
	{
		fn_007276a0_guard_expanded lock( (tOptex*)&fAccess );
		Clear();
	}

private:
	struct tAccess
	{
		int32u	fOptex[ sizeof( tOptex ) / 4 ];
		~tAccess()
		{
			( (tOptex*)this )->tOptex::~tOptex();
		}
	};
	struct tWrapper
	{
		iAddresses*		fpPointer;
		mutable tOptex	fPointerOptex;
	};

	__forceinline void Clear()
	{
		if( fPointer != NULL )
		{
			fPointerGuard->fPointerOptex.Leave();
			fPointer = NULL;
		}
	}

	tAccess			fAccess;
	iAddresses*		fPointer;
	const tWrapper*	fPointerGuard;
};

// MATCH-ONLY: the wrapper whose Lock (0x0071bcf0) the original shares, folded, with the owner's;
// the evidence names only this one.
typedef tSingleAccessWrapper< std::list< tJobManager::tJob > > fn_007276a0_jobs;

// The map of addresses. MATCH-ONLY: the library's insert and operator[], which the original
// expanded; the tree's insert (0x0072a810) is a call.
class fn_0072a810_tree
{
public:
	typedef std::map< int32u, nSwitch::tAddress > iAddresses;

	fn_006724f0_pair fn_0072a810( const iAddresses::value_type& _V );

	fn_006724f0_pair insert( const iAddresses::value_type& _X )
	{
		fn_006724f0_pair _Ans = fn_0072a810( _X );
		return fn_006724f0_pair( _Ans.first, _Ans.second );
	}
	nSwitch::tAddress& operator[]( const int32u& _Kv )
	{
		fn_006dc5c0_tree::iterator _P = insert( iAddresses::value_type( _Kv, nSwitch::tAddress() ) ).first;
		return (*(iAddresses::iterator&)_P).second;
	}
};

// Keeps a copy of the address under its switch's number.
// FUNCTION: STARFLEETOP 0x007276a0
void fn_00727a40_owner::fn_007276a0( int32u arg )
{
	typedef fn_007276a0_pointer< fn_007276a0_guard_called > iPtr;
	typedef iPtr* (fn_007276a0_jobs::*iOwnerLock)( iPtr* );
	fn_007276a0_jobs::iPtr (fn_007276a0_jobs::*lock)() = &fn_007276a0_jobs::Lock;

	iPtr addresses = ( ( (fn_007276a0_jobs&)pad34 ).*(iOwnerLock)lock )( &addresses );
	( (fn_00727690_objm30&)( *(fn_0072a810_tree*)addresses.operator->() )[ ( (const fn_00717300_owner*)arg )->fn_00717300() ] ).fn_00716ff0( (int)arg );
	addresses.Done();
}

// The shared copy the erase by key calls, claimed in unsorted/fn_0072D000.cpp.
namespace std
{
template<> void _Distance( set<fn_0072d3b0_elem>::iterator _F, set<fn_0072d3b0_elem>::iterator _L, unsigned int& _N );
}

// MATCH-ONLY: the library's equal_range and erase by key, which the original expanded. The bounds
// (0x0072b490, 0x0072b4d0) are called through pointers: VC6 expands a plain call of them here.
class fn_00727890_tree : public fn_00613c70_tree
{
public:
	// The original pushes a fourth argument for _Distance, the iterators' category, which the claimed
	// declaration of 0x0072d3b0 does not have.
	typedef std::set<fn_0072d3b0_elem>::iterator iSharedIterator;
	typedef void (*iSharedDistance)( iSharedIterator, iSharedIterator, unsigned int& );
	typedef void (*iTaggedDistance)( iSharedIterator, iSharedIterator, unsigned int&, std::bidirectional_iterator_tag );

	size_type eraseKey( const int32u& _X )
	{
		iterator (fn_00613c70_tree::*lower)( const key_type& ) = &fn_00613c70_tree::lower_bound;
		iterator (fn_00613c70_tree::*upper)( const key_type& ) = &fn_00613c70_tree::upper_bound;
		_Pairii _P = _Pairii( (this->*lower)( (const key_type&)_X ), (this->*upper)( (const key_type&)_X ) );
		size_type _N = 0;
		iSharedDistance distance = &std::_Distance;
		( (iTaggedDistance)distance )( (iSharedIterator&)_P.first, (iSharedIterator&)_P.second, _N, std::bidirectional_iterator_tag() );
		( (fn_0072aa40_tree*)this )->fn_0072aa40( (fn_0072aa40_tree::iterator&)_P.first, (fn_0072aa40_tree::iterator&)_P.second );
		return _N;
	}
	// The map's erase, which hands the key to the tree's.
	size_type mapErase( const int32u& _Kv )
	{
		return eraseKey( _Kv );
	}
};

// Forgets the address kept under a switch's number.
// FUNCTION: STARFLEETOP 0x00727890
void fn_00727a40_owner::fn_00727890( int32u arg )
{
	typedef fn_007276a0_pointer< fn_007276a0_guard > iPtr;
	typedef iPtr* (fn_007276a0_jobs::*iOwnerLock)( iPtr* );
	fn_007276a0_jobs::iPtr (fn_007276a0_jobs::*lock)() = &fn_007276a0_jobs::Lock;

	iPtr addresses = ( ( (fn_007276a0_jobs&)pad34 ).*(iOwnerLock)lock )( &addresses );
	( (fn_00727890_tree*)addresses.operator->() )->mapErase( arg );
	addresses.Done();
}

#include "unsorted/fn_00727a30_owner.h"






// FUNCTION: STARFLEETOP 0x00727a30
fn_00727a30_owner * fn_00727a30_owner::fn_00727a30()
{
	return this;
}

#include "unsorted/nSwitch__tAddress.h"

// MATCH-ONLY: the SDK's smart pointer copy constructor, defined here because SmartPtr.h only
// declares it; the original inlines it.
template< typename tnPtr >
inline tSmartPtr<tnPtr>::tSmartPtr( const tSmartPtr<tnPtr>& copy ) :
	tConstSmartPtr<tnPtr>( copy )
{
}

#include "unsorted/fn_00727a40_owner.h"










// FUNCTION: STARFLEETOP 0x00727a40
tSmartPtr<nSwitch::tAddress> fn_00727a40_owner::fn_00727a40()
{
	return m_30;
}

// HYPOTHESIS: every byte agrees; the difference is the name of Lock at 0x0071bcf0, which the
// original shares, folded, between wrappers, and the evidence has no name for this map's.
// FUNCTION: STARFLEETOP 0x00727a70
tSingleAccessWrapper< fn_00727a40_owner::iAddresses >::iPtr fn_00727a40_owner::fn_00727a70()
{
	return ( (tSingleAccessWrapper<iAddresses>*)pad34 )->Lock();
}
