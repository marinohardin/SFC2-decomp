//	fn_00429a18_guard.h
//
//	MATCH-ONLY: tOptex::tGuard and tOptex under names of their own, for the units built for speed
//	whose functions expand the SDK's ~tGuard and ~tOptex. The one copy the game kept of each
//	(0x00429a18, 0x004296c8) is built for size; under the SDK's names these units would emit a
//	second, different copy. A unit defines tOptex::Leave before it uses the guard. One whose guards
//	expand tOptex::Enter while other functions call it (0x00429717) names in GUARD_ENTER_OPTEX a
//	class of its own that adds only the expanded Enter to tOptex.
#if !defined( fn_00429a18_guard_h )
#define fn_00429a18_guard_h

#include "Common/Thread/Optex.h"

#ifndef GUARD_ENTER_OPTEX
#define GUARD_ENTER_OPTEX tOptex
#endif

class fn_00429a18_guard
{
public:
	fn_00429a18_guard( tOptex* optex )
		: fOptex( optex )
	{
		Enter();
	}

	~fn_00429a18_guard()
	{
		if( fNeedToLeave )
		{
			fOptex->Leave();
		}
	}

	void Enter()
	{
		fNeedToLeave = true;
		static_cast< GUARD_ENTER_OPTEX* >( fOptex )->Enter();
	}

	void Leave()
	{
		fOptex->Leave();
		fNeedToLeave = false;
	}

protected:
	bool	fNeedToLeave;
	tOptex*	fOptex;
};

// Reaches the members of a tOptex; it adds nothing to it.
class fn_004296c8_access : public tOptex
{
public:
	void Construct( tThreadState::eUse use, int32u spinCount )
	{
		CommonConstructor( use, spinCount, false, NULL );
	}

	friend class fn_004296c8_optex;
};

// The bytes of a tOptex, as a member of a class whose destructor expands ~tOptex.
class fn_004296c8_optex
{
public:
	fn_004296c8_optex( tThreadState::eUse use = tThreadState::kUseThreadObject, int32u spinCount = 4000 )
	{
		( (fn_004296c8_access*)this )->Construct( use, spinCount );
	}

	~fn_004296c8_optex()
	{
		fn_004296c8_access* optex = (fn_004296c8_access*)this;
		if( optex->fUse != tThreadState::kIgnoreThreadObject )
		{
			if( optex->fUseCriticalSections && optex->fpSharedInfo != NULL )
			{
				::DeleteCriticalSection( &optex->fpSharedInfo->fCriticalSection );
			}

			if( optex->fEvent != NULL )
			{
				::CloseHandle( optex->fEvent );
			}

			if( optex->fFileMapping == NULL )
			{
				delete optex->fpSharedInfo;
			}
			else
			{
				::UnmapViewOfFile( optex->fpSharedInfo );
				::CloseHandle( optex->fFileMapping );
			}
		}
	}

protected:
	int32u	f_00[ sizeof( tOptex ) / sizeof( int32u ) ];
};

typedef char fn_004296c8_optex_size_check[ sizeof( fn_004296c8_optex ) == sizeof( tOptex ) ? 1 : -1 ];

#endif
