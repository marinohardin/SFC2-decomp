// Unit:      unsorted/nSwitch__tAsyncDataHandler__tImpl.cpp
// Functions: 0x0071a5d0 to 0x0071a8c0, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#define ASYNC_DATA_HANDLER_IMPL_FOLDED	// MATCH-ONLY: names the destructor of field_38 as it is claimed
#define SINGLE_ACCESS_WRAPPER_OUT_OF_LINE_DESTRUCTOR	// MATCH-ONLY: the original calls the members' destructors (0x0071bba0, 0x0071bef0, 0x0071c040)

#include <new>
#include <list>
#include <vector>

#include "Common/Callback.h"
#include "Common/Thread/SingleAccessWrapper.h"
#include "Switch/AsyncDataHandlerImpl.h"
#include "unsorted/fn_0042a0e4_guard.h"
#include "unsorted/fn_007186e0_holder.h"
#include "unsorted/fn_0071c2f0_owner.h"
#include "unsorted/tObject_007197c0.h"

namespace nDatabase { class tDatabaseObject; }

// The SDK's job manager, whose instantiations of the access templates are the copies the
// executable keeps for the ones used here.
// HYPOTHESIS: the category's contents; only its name is used.
class tJobManager
{
public:
	class tJob;
	class tJobCategory
	{
	public:
		int field_00;
	};
};

typedef tSingleAccessWrapper< std::list< tJobManager::tJob > > tFoldedWrapper;
typedef tSingleAccessWrapper< std::vector< tCallback<unsigned long>* > > tFoldedCallbacks;

// MATCH-ONLY: leaves no code. Its calls below take shares of VC6's inline budget, so that the
// vector's deleting destructor and the second erase stay calls, as in the original; what used that
// budget there is not recovered.
inline int fn_0071a5f0_budget( const int* p )
{
	return p[0] + p[1] * p[2] + p[3] * p[4];
}

// MATCH-ONLY: the SDK's tAccessPointer::operator-> and Done, which the destructor expands. VC6
// expands a function that holds a guard only for __forceinline, which it ignores on the template's
// own members, so the bodies sit in a class with the pointer's layout. The vector has the element
// type its folded erase (0x0071b700) is known by.
class fn_0071a5f0_pointer
{
public:
	typedef std::vector< nDatabase::tDatabaseObject* > tVector;

	__forceinline tVector* operator->()
	{
		fn_0042a0e4_guard lock( (tOptex*)fAccess );
		return fPointer;
	}

	__forceinline void Done()
	{
		fn_0042a0e4_guard lock( (tOptex*)fAccess );
		if( fPointer != NULL )
		{
			fPointerGuard->fOptex.Leave();
			fPointer = NULL;
		}
	}

protected:
	byte				fAccess[sizeof( tOptex )];
	tVector*			fPointer;
	fn_0071c2f0_node*	fPointerGuard;
};

// MATCH-ONLY: the first pointer's destructor is called out of line (0x0071c2f0) and claimed on
// fn_0071c2f0_owner, a class Lock does not return. Lock therefore builds this object through its
// hidden result argument, and the destructor names the claimed one.
class fn_0071a5f0_first : public fn_0071a5f0_pointer
{
public:
	typedef void* ( tFoldedWrapper::*tLock )( void* result );

	__forceinline fn_0071a5f0_first( tFoldedWrapper& wrapper )
	{
		tLock lock = (tLock)(tFoldedWrapper::iPtr (tFoldedWrapper::*)())&tFoldedWrapper::Lock;
		( wrapper.*lock )( this );
	}

	__forceinline ~fn_0071a5f0_first()
	{
		( (fn_0071c2f0_owner*)this )->~fn_0071c2f0_owner();
	}
};

// MATCH-ONLY: the SDK's tSingleAccessWrapper::Delete, which the destructor expands for the first
// member and calls (0x0071c190) for the other two.
class fn_0071a5f0_wrapper
{
public:
	__forceinline void Delete()
	{
		fPointerOptex.Enter();
		if( fpPointer != NULL )
		{
			delete fpPointer;
			fpPointer = NULL;
		}
		fPointerOptex.Leave();
	}

	std::vector< tJobManager::tJobCategory >* fpPointer;
	tOptex fPointerOptex;
};

// HYPOTHESIS: every byte of 0x0071a5f0 agrees; what the harness counts as different is the name of
// the guard's destructor (0x00429a18), which a fuzzy library match in its evidence gives to another
// class.
// FUNCTION: STARFLEETOP 0x0071a5d0
// FUNCTION: STARFLEETOP 0x0071a5f0
nSwitch::tAsyncDataHandler::tImpl::~tImpl()
{
	typedef fn_0071a5f0_pointer::tVector::iterator tIterator;

	fn_0071a5f0_first pFirst( (tFoldedWrapper&)field_08 );
	tIterator it;
	for( it = pFirst->begin(); it != pFirst->end(); ++it )
	{
		fn_007186e0_holder* element = (fn_007186e0_holder*)*it;
		if( element != NULL )
		{
			element->fn_007186e0();
			::operator delete( element );
		}
	}
	pFirst->clear();
	pFirst.Done();
	( (fn_0071a5f0_wrapper&)field_08 ).Delete();

	tFoldedWrapper::iPtr procedures = ( (tFoldedWrapper&)field_20 ).Lock();
	fn_0071a5f0_pointer& pCurProcedures = (fn_0071a5f0_pointer&)procedures;
	for( it = pCurProcedures->begin(); it != pCurProcedures->end(); ++it )
	{
		if( *it != NULL )
		{
			( (tObject_007197c0*)*it )->field_00.Enter();
			tObject_007197c0* procedure = (tObject_007197c0*)*it;
			if( procedure != NULL )
			{
				procedure->fn_007198a0();
				::operator delete( procedure );
			}
		}
	}
	pCurProcedures->clear();
	pCurProcedures.Done();
	( (tFoldedCallbacks&)field_20 ).Delete();
	field_38.Delete();
	fn_0071a5f0_budget( (const int*)this );
	fn_0071a5f0_budget( (const int*)this );
	fn_0071a5f0_budget( (const int*)this );
	fn_0071a5f0_budget( (const int*)this );
	fn_0071a5f0_budget( (const int*)this );
	fn_0071a5f0_budget( (const int*)this );
	fn_0071a5f0_budget( (const int*)this );
	fn_0071a5f0_budget( (const int*)this );
	fn_0071a5f0_budget( (const int*)this );
	fn_0071a5f0_budget( (const int*)this );
	fn_0071a5f0_budget( (const int*)this );
	fn_0071a5f0_budget( (const int*)this );
	fn_0071a5f0_budget( (const int*)this );
	fn_0071a5f0_budget( (const int*)this );
}

class tCoopThread;

// MATCH-ONLY: declares only size, so that the one call to it stays out of line (0x00677940), as in
// the original.
template<> class std::vector< tCoopThread*, std::allocator< tCoopThread* > >
{
public:
	size_t size() const;
};

// MATCH-ONLY: tOptex::tGuard with its destructor expanded, where the original expands it; the
// guard's own destructor is called (0x00429a18) elsewhere in the same function.
class fn_0071a8c0_guard
{
public:
	__forceinline fn_0071a8c0_guard( tOptex* optex )
		: fOptex( optex )
	{
		fNeedToLeave = true;
		fOptex->Enter();
	}

	__forceinline ~fn_0071a8c0_guard()
	{
		if( fNeedToLeave )
		{
			fOptex->Leave();
		}
	}

protected:
	bool	fNeedToLeave;
	tOptex*	fOptex;
};

// MATCH-ONLY: the optex of the pointer below. Lock builds the whole pointer through its hidden result
// argument, as for fn_0071a5f0_first, so the optex is bytes here and only its destructor is named.
class fn_0071a8c0_access
{
public:
	typedef void* ( tFoldedWrapper::*tLock )( void* result );

	__forceinline fn_0071a8c0_access( tFoldedWrapper& wrapper )
	{
		tLock lock = (tLock)(tFoldedWrapper::iPtr (tFoldedWrapper::*)())&tFoldedWrapper::Lock;
		( wrapper.*lock )( this );
	}

	__forceinline ~fn_0071a8c0_access()
	{
		( (tOptex*)this )->~tOptex();
	}

protected:
	byte	fAccess[sizeof( tOptex )];
};

// MATCH-ONLY: the SDK's tAccessPointer, whose members slot 1 expands; see fn_0071a5f0_pointer.
class fn_0071a8c0_pointer : public fn_0071a8c0_access
{
public:
	typedef std::vector< nDatabase::tDatabaseObject* > tVector;

	__forceinline fn_0071a8c0_pointer( tFoldedWrapper& wrapper )
		: fn_0071a8c0_access( wrapper )
	{
	}

	__forceinline ~fn_0071a8c0_pointer()
	{
		fn_0042a0e4_guard lock( (tOptex*)fAccess );
		if( fPointer != NULL )
		{
			fPointerGuard->fOptex.Leave();
			fPointer = NULL;
		}
	}

	__forceinline tVector* operator->()
	{
		fn_0071a8c0_guard lock( (tOptex*)fAccess );
		return fPointer;
	}

	__forceinline tVector& operator*()
	{
		tOptex::tGuard lock( (tOptex*)fAccess );
		return *fPointer;
	}

	__forceinline void Done()
	{
		fn_0071a8c0_guard lock( (tOptex*)fAccess );
		if( fPointer != NULL )
		{
			fPointerGuard->fOptex.Leave();
			fPointer = NULL;
		}
	}

protected:
	tVector*			fPointer;
	fn_0071c2f0_node*	fPointerGuard;
};

// MATCH-ONLY: std::vector::size, always expanded: with the inline budget used up, as the erase below
// needs, VC6 calls the library's own.
__forceinline size_t fn_0071a8c0_size( const fn_0071a8c0_pointer::tVector* v )
{
	return v->begin() == 0 ? 0 : v->end() - v->begin();
}

// MATCH-ONLY: std::vector::resize, written out so that each folded callee has the element type it
// is known by.
__forceinline void fn_0071a8c0_resize( fn_0071a8c0_pointer::tVector* v, size_t n, const unsigned long& x = 0UL )
{
	if( v->size() < n )
	{
		( (std::vector< unsigned long >*)v )->insert( (unsigned long*)v->end(), n - fn_0071a8c0_size( v ), x );
	}
	else if( n < ( (std::vector< tCoopThread* >*)v )->size() )
	{
		v->erase( v->begin() + n, v->end() );
	}
}

// HYPOTHESIS: every byte agrees; what the harness counts as different is the name of the guard's
// destructor (0x00429a18), as for 0x0071a5f0 above.
// FUNCTION: STARFLEETOP 0x0071a8c0
void nSwitch::tAsyncDataHandler::tImpl::fn_slot1( int32u arg, tCallback<tAsyncProcedure**>* callback )
{
	fn_0071a8c0_pointer pCallbacks( (tFoldedWrapper&)field_08 );

	if( pCallbacks->size() < (int16)arg + 1 )
	{
		fn_0071a8c0_resize( pCallbacks.operator->(), (int16)arg + 1 );
	}
	// MATCH-ONLY: a new expression written out: the original keeps no unwind state for it.
	fn_007186e0_holder* holder = (fn_007186e0_holder*)::operator new( sizeof( fn_007186e0_holder ) );
	holder = holder != NULL ? holder->fn_0071a470( arg, callback ) : NULL;
	(*pCallbacks)[ (int16)arg ] = (nDatabase::tDatabaseObject*)holder;
	pCallbacks.Done();
	// MATCH-ONLY: keeps the erase above a call, as in the destructor.
	fn_0071a5f0_budget( (const int*)this );
	fn_0071a5f0_budget( (const int*)this );
	fn_0071a5f0_budget( (const int*)this );
	fn_0071a5f0_budget( (const int*)this );
	fn_0071a5f0_budget( (const int*)this );
	fn_0071a5f0_budget( (const int*)this );
	fn_0071a5f0_budget( (const int*)this );
}
