// unsorted/tThreadPart.cpp

#include "Tiger/tpart.h"

// HYPOTHESIS: tThreadPart derives from tPart; only its destructor is known here.
class tThreadPart : public tPart
{
	public:
		tThreadPart();
		virtual ~tThreadPart();
};

// MATCH-ONLY: the constructor is not a function of its own in the exe; it is needed so the compiler emits the destructor.
tThreadPart::tThreadPart()
{
}

// MATCH-ONLY: the original's destructor body is empty; the destructor and the deleting destructor are exact with it.
// FUNCTION: STARFLEETOP 0x004351a7
// FUNCTION: STARFLEETOP 0x0043519c
tThreadPart::~tThreadPart()
{
}
