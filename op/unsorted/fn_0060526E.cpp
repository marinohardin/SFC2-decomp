#include "Common/Thread/Optex.h"

// HYPOTHESIS: returns the thread state whose default use the optex takes; the name is not known.
tThreadState *fn_005d4c97();

// MATCH-ONLY: the manifest reads a global's definition only without a parameter list.
#define DEFAULT_THREAD_USE fn_005d4c97()->DefaultThreadObjectUse()
// FUNCTION: STARFLEETOP 0x0060528f
// HYPOTHESIS: a global optex at 0x00c3a2a0; the original's name is not known.
// FUNCTION: STARFLEETOP 0x0060526e
tOptex g_00c3a2a0 = DEFAULT_THREAD_USE;
