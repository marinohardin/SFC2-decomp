//	fn_006e0aa0_section.h: the members of an operation that end themselves: a critical section and a
//	counted pointer.
// Evidence:  calls (original name and file unknown)

#ifndef fn_006e0aa0_section_h
#define fn_006e0aa0_section_h 1

#include <windows.h>

#include "unsorted/fn_0046de63_Object.h"

// HYPOTHESIS: the critical section as a member that makes and deletes itself.
class fn_006e0aa0_section
{
public:
	fn_006e0aa0_section() { ::InitializeCriticalSection(&mSection); }
	~fn_006e0aa0_section() { ::DeleteCriticalSection(&mSection); }

	CRITICAL_SECTION mSection;
};

// HYPOTHESIS: a counted pointer of the operation, the count at +4 of the object, with its release
// expanded, as 0x006e0440 has it for both of the operation's pointers.
class fn_006e0440_ref
{
public:
	fn_006e0440_ref() : mPtr( 0 ) {}
	~fn_006e0440_ref()
	{
		if( mPtr )
			release( mPtr );
	}
	static void release( fn_0046de63_Object* object )
	{
		if( ::InterlockedDecrement( reinterpret_cast< LONG* >( object ) + 1 ) <= 0 )
			delete object;
	}

	fn_0046de63_Object* mPtr;
};

#endif	// fn_006e0aa0_section_h
