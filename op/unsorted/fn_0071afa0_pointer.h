#if !defined( fn_0071afa0_pointer_h )
#define fn_0071afa0_pointer_h

#include <list>

#include "Common/Thread/SingleAccessWrapper.h"
#include "unsorted/fn_0042a0e4_guard.h"
#include "unsorted/fn_0071c2f0_owner.h"
#include "unsorted/tJobManager.h"

// MATCH-ONLY: the wrapper whose Lock (0x0071bcf0) the original shares, folded, with the wrappers of
// nSwitch::tAsyncDataHandler::tImpl; the symbol table knows it for the job manager's list.
typedef std::list< tJobManager::tJob > fn_0071afa0_list;
typedef tSingleAccessWrapper< fn_0071afa0_list > fn_0071afa0_wrapper;

// MATCH-ONLY: tOptex::tGuard with its destructor expanded.
class fn_0071afa0_guard
{
public:
	__forceinline fn_0071afa0_guard( tOptex* optex )
		: fOptex( optex )
	{
		fNeedToLeave = true;
		fOptex->Enter();
	}

	__forceinline ~fn_0071afa0_guard()
	{
		if( fNeedToLeave )
			fOptex->Leave();
	}

protected:
	bool	fNeedToLeave;
	tOptex*	fOptex;
};

// MATCH-ONLY: tOptex with the SDK's Leave and destructor in view. 0x0071afa0 expands each of them
// once and calls the game's copy of Leave (0x004297fa) elsewhere.
class fn_0071afa0_optex
{
public:
	__forceinline ~fn_0071afa0_optex() throw()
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

	__forceinline void Leave()
	{
		if( fUse != tThreadState::kIgnoreThreadObject )
		{
			if( fUseCriticalSections )
			{
				::LeaveCriticalSection( &fpSharedInfo->fCriticalSection );
			}
			else
			{
				--fpSharedInfo->fRecurseCount;
				if( fpSharedInfo->fRecurseCount > 0 )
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
	}

protected:
	struct tSharedInfo
	{
		int32u				fSpinCount;
		long				fLockCount;
		int32u				fThreadId;
		long				fRecurseCount;
		CRITICAL_SECTION	fCriticalSection;
	};

	tThreadState::eUse	fUse;
	bool				fInitComplete;
	bool				fUseCriticalSections;
	void*				fEvent;
	void*				fFileMapping;
	tSharedInfo*		fpSharedInfo;
};

// MATCH-ONLY: the SDK's access pointer as 0x0071afa0 expands it: Leave in operator-> and the optex's
// destructor.
template<> class tAccessPointer< fn_0071afa0_list, fn_0071afa0_wrapper >
{
public:
	__forceinline ~tAccessPointer()
	{
		fn_0071afa0_guard guard( (tOptex*)&fAccess );
		if( fPointer != NULL )
		{
			fPointerGuard->fOptex.Leave();
			fPointer = NULL;
		}
	}

	__forceinline fn_0071afa0_list* operator->()
	{
		( (tOptex*)&fAccess )->Enter();
		fn_0071afa0_list* pointer = fPointer;
		fAccess.Leave();
		return pointer;
	}

	void Done();	// 0x0072cae0

protected:
	fn_0071afa0_optex	fAccess;
	fn_0071afa0_list*	fPointer;
	fn_0071c2f0_node*	fPointerGuard;
};

// MATCH-ONLY: the optex of the pointer below. Lock builds the whole pointer through its hidden result
// argument, so the optex is bytes here and only its destructor is named.
class fn_0071b150_access
{
public:
	typedef void* ( fn_0071afa0_wrapper::*tLock )( void* result );

	__forceinline fn_0071b150_access( fn_0071afa0_wrapper& wrapper )
	{
		tLock lock = (tLock)(fn_0071afa0_wrapper::iPtr (fn_0071afa0_wrapper::*)())&fn_0071afa0_wrapper::Lock;
		( wrapper.*lock )( this );
	}

	__forceinline ~fn_0071b150_access()
	{
		( (tOptex*)this )->~tOptex();
	}

protected:
	byte	fAccess[sizeof( tOptex )];
};

// MATCH-ONLY: the SDK's access pointer as 0x0071b150 expands it: the destructor calls the guard's
// constructor (0x0042a0e4) and destructor (0x00429a18), Done expands both.
template< typename tnPtrType >
class fn_0071b150_pointer : public fn_0071b150_access
{
public:
	__forceinline fn_0071b150_pointer( fn_0071afa0_wrapper& wrapper )
		: fn_0071b150_access( wrapper )
	{
	}

	__forceinline ~fn_0071b150_pointer()
	{
		fn_0042a0e4_guard guard( (tOptex*)fAccess );
		if( fPointer != NULL )
		{
			fPointerGuard->fOptex.Leave();
			fPointer = NULL;
		}
	}

	__forceinline tnPtrType* operator->()
	{
		fn_0071afa0_guard guard( (tOptex*)fAccess );
		return fPointer;
	}

	__forceinline void Done()
	{
		fn_0071afa0_guard guard( (tOptex*)fAccess );
		if( fPointer != NULL )
		{
			fPointerGuard->fOptex.Leave();
			fPointer = NULL;
		}
	}

protected:
	tnPtrType*			fPointer;
	fn_0071c2f0_node*	fPointerGuard;
};

#endif
