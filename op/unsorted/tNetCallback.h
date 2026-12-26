//	tNetCallback.h: tNetCallback.
// Evidence:  class (RTTI; original file unknown)

#ifndef tNetCallback_h
#define tNetCallback_h 1

// HYPOTHESIS: only the virtual destructor is declared; it is inline, as the deleting destructor
// stores the vtable itself.
class tNetCallback
{
public:
	virtual ~tNetCallback();
};

// MATCH-ONLY: the body is empty in the original: the deleting destructor built from it is exact.
// FUNCTION: STARFLEETOP 0x00430c59
// FUNCTION: STARFLEETOP 0x00430c52
inline tNetCallback::~tNetCallback()
{
}

#endif	// tNetCallback_h
