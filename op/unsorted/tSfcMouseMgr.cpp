// tSfcMouseMgr: the game's mouse manager base class.
// Original source file unknown; functions grouped by class (op/UNITS.tsv).

#include "unsorted/tSfcMouseMgr.h"

// MATCH-ONLY: VC6 inlined the vtable store into 0x0040bdfa.
// FUNCTION: STARFLEETOP 0x0040bdfa
// FUNCTION: STARFLEETOP 0x0040bdf3
inline tSfcMouseMgr::~tSfcMouseMgr()
{
}

// MATCH-ONLY: force the separate destructor at 0x0040bdf3 through exception cleanup.
void fn_0040bdfa_emit( void (*use)( tSfcMouseMgr& ) )
{
    tSfcMouseMgr manager;
    use( manager );
}
