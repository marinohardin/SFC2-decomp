// Unit:      unsorted/tHelpMgr_Base.cpp
// Evidence:  class (RTTI); original file unknown

#define tHelpMgr_Base_cpp
#define THELPMGR_BASE_INLINE_DESTRUCTOR	// MATCH-ONLY: the body below is inline (unsorted/tHelpMgr_Base.h)
#include "unsorted/tHelpMgr_SFC.h"

// The constructor of tHelpMgr_SFC, with the base's inlined; the symbol table lists it as
// tHelpMgr_Base's destructor.
// FUNCTION: STARFLEETOP 0x004c4ce6
tHelpMgr_SFC::tHelpMgr_SFC()
	: m20(0)
{
	m08 = 0;
	m0c = 0;
	m10 = 0;
	m14 = 0;
	m18 = 0;
	m04 = 1;
}

// The deleting destructor (0x004c4d57) stores the vtable itself, so the original destructor
// was inline; the unwinding of the constructor above keeps the copy below.
// FUNCTION: STARFLEETOP 0x004c4d50
tHelpMgr_Base::~tHelpMgr_Base()
{
}

// The compiler-made deleting destructor.
// FUNCTION: STARFLEETOP 0x004c4d57 ??_GtHelpMgr_Base@@UAEPAXI@Z
