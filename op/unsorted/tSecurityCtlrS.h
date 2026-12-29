//	tSecurityCtlrS.h: the security server's controller.
// Evidence:  class (RTTI)

#if !defined( tSecurityCtlrS_h )
#define tSecurityCtlrS_h

#include <string>

#include "Common/Thread/Optex.h"
#include "Common/Timer/Timer.h"
#include "unsorted/tVerification.h"

// Name from the exe's RTTI. The constructor is in unsorted/tSecurityCtlrS_005CFED3.cpp, the destructor in
// unsorted/tSecurityCtlrS.cpp.
// HYPOTHESIS: the member names are not recovered. The three pointers are owned.
class tSecurityCtlrS
{
public:
	tSecurityCtlrS();
	virtual ~tSecurityCtlrS();

	// HYPOTHESIS: the timer's callback, which the constructor stores; the parameter's type is the
	// one the callback's vftable names.
	void fn_005d0362( int32u context );

protected:
	tVerification*	m04;
	std::string		m08;
	tTimer*			m18;
	tTimer::iTimerCallback*	m1c;
	tOptex			m20;
};

#endif
