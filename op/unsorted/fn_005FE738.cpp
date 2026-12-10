#include <string>

#include "Common/Thread/Optex.h"

// HYPOTHESIS: returns the thread state whose default use the optex takes; the name is not known.
tThreadState *fn_005d4c97();

// MATCH-ONLY: the manifest reads a global's definition only without a parameter list.
#define DEFAULT_THREAD_USE fn_005d4c97()->DefaultThreadObjectUse()
// FUNCTION: STARFLEETOP 0x005fe759
// HYPOTHESIS: a global optex at 0x00c39d68; the original's name is not known.
// FUNCTION: STARFLEETOP 0x005fe738
tOptex g_00c39d68 = DEFAULT_THREAD_USE;
// FUNCTION: STARFLEETOP 0x005fe7bd
// FUNCTION: STARFLEETOP 0x005fe78a
std::string g_00c39d50 = "Ship1Health";
// FUNCTION: STARFLEETOP 0x005fe823
// FUNCTION: STARFLEETOP 0x005fe7f0
std::string g_00c39d40 = "Ship2Health";
// FUNCTION: STARFLEETOP 0x005fe889
// FUNCTION: STARFLEETOP 0x005fe856
std::string g_00c39d30 = "Ship3Health";
