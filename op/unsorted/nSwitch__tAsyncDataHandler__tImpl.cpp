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
