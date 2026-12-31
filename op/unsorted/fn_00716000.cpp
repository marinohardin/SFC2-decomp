// Unit:      unsorted/fn_00716000.cpp
// Functions: 0x00716040 to 0x007161e0, 5 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

// MATCH-ONLY: <iostream> and not <ostream>: VC6 writes out the epilogue at each return in the first
// function of the file and shares one in the later ones, as the original's 0x00716040 does. The
// stream initializer that this header defines is compiled before it.
#include <iostream>
#include "unsorted/fn_00429a18_guard.h"
#include "unsorted/nSwitch__tUniqueName.h"
#include "unsorted/fn_0074d8ad_Object.h"
#include "unsorted/fn_0074d41f_Object.h"

extern "C" int atexit(void (*func)(void));

// The library's operator<<(ostream&, char), defined in unsorted/fn_0041A000.cpp (0x0041a682).
namespace std { template<> basic_ostream<char, char_traits<char> >& __cdecl operator<<( basic_ostream<char, char_traits<char> >& _O, char _C ); }

// The SDK's inline tOptex members, which Optex.h only declares. TryEnter stays a call.
inline void tOptex::Wait()
{
	::WaitForSingleObject( fEvent, INFINITE );
}

inline void tOptex::Enter()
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
			Wait();

			fpSharedInfo->fThreadId = threadId;
			fpSharedInfo->fRecurseCount = 1;
		}
	}
}

inline void tOptex::Leave()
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

// MATCH-ONLY: reaches the members of a tUniqueName; it adds nothing to it.
struct fn_00716040_access : public nSwitch::tUniqueName
{
	friend std::ostream& __cdecl fn_00716040( std::ostream& stream, int32u* address );
};

// HYPOTHESIS: tUniqueName's operator<< to a stream, under the signature its callers name it by; the
// second argument is the name.
// FUNCTION: STARFLEETOP 0x00716040
std::ostream& __cdecl fn_00716040( std::ostream& stream, int32u* address )
{
	fn_00716040_access* name = (fn_00716040_access*)address;
	fn_00429a18_guard guard( &name->fAccess );

	for( int32u i = 0; i < name->field_20.size(); i++ )
	{
		stream << (char)name->field_20[i];
	}
	return stream;
}

// HYPOTHESIS: a global of an unnamed class at 0x00c7fd95; its name is not known.
// FUNCTION: STARFLEETOP 0x00716190
fn_0074d41f_Object g_00c7fd95;

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x007161b0 is not defined in a unit yet.
void fn_007161b0();

// FUNCTION: STARFLEETOP 0x007161a0
void fn_007161a0()
{
	atexit(fn_007161b0);
}

// HYPOTHESIS: the destructor of the global at 0x00c7fd95, a std::ios_base::Init by what it calls.
// FUNCTION: STARFLEETOP 0x007161b0
void fn_007161b0()
{
	((std::ios_base::Init*)&g_00c7fd95)->~Init();
}

// HYPOTHESIS: a global of an unnamed class at 0x00c7fd94; its name is not known.
// FUNCTION: STARFLEETOP 0x007161f0
// FUNCTION: STARFLEETOP 0x007161e0
// FUNCTION: STARFLEETOP 0x007161d0
fn_0074d8ad_Object g_00c7fd94;

void fn_004bd431();

// HYPOTHESIS: registers the empty destructor at 0x004bd431 for a global not identified.
// FUNCTION: STARFLEETOP 0x00716220
void fn_00716220()
{
	atexit( fn_004bd431 );
}
