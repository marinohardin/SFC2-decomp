// unsorted/tWinClockGlobal.h

#if !defined( tWinClockGlobal_h )
#define tWinClockGlobal_h

#include "Common/AutoPtr.h"
#include "unsorted/tWinClock.h"

// HYPOTHESIS: the original header is not known. The static auto_ptr's symbol is
// ?fpAutoWinClockGlobalPtr@tWinClockGlobal@@0V?$auto_ptr@VtWinClockGlobal@@@std@@A, so the class
// holds it as a private static member. The base is read from 0x00498b1f, which calls vtable slot 2
// of the instance and uses the floating-point value it returns.
class tWinClockGlobal : public tWinClock
{
public:
	static tWinClockGlobal* Instance();
	// MATCH-ONLY: the compiler's deleting destructor, written out as a member.
	tWinClockGlobal* fn_006fe230( unsigned int flags );

private:
	tWinClockGlobal();
	// HYPOTHESIS: Instance deletes the old object through vtable slot 0, so the class has a
	// virtual destructor; new allocates 4 bytes, the vtable alone.
	virtual ~tWinClockGlobal();

	typedef std::auto_ptr<tWinClockGlobal> iAutoWinClockGlobalPtr;
	friend iAutoWinClockGlobalPtr;

	static iAutoWinClockGlobalPtr fpAutoWinClockGlobalPtr;
};

#endif // !defined( tWinClockGlobal_h )
