// Unit:      unsorted/fn_004C762F.cpp
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)

#include "unsorted/tQuickTipMgr_SFC.h"
// tQuickTipMgr_Base and tQuickTipMgr_SFC are declared there; empty lines keep the line numbers.









extern "C" int atexit( void ( *func )( void ) );
void fn_004bd431();
// HYPOTHESIS: the exit registration VC6 writes for a global with an empty destructor (the lone
// `ret` at 0x004bd431); the object is not known, so it is written as a function.
// FUNCTION: STARFLEETOP 0x004c7619
void fn_004c7619()
{
    atexit( fn_004bd431 );
}
// FUNCTION: STARFLEETOP 0x004c7645
// FUNCTION: STARFLEETOP 0x004c7639
// FUNCTION: STARFLEETOP 0x004c762f
tQuickTipMgr_SFC g_009254a0;

// HYPOTHESIS: an object at 0x00925498 that holds a pointer to the quick-tip manager through its base;
// its class and name are not known. A plain pointer would be initialized without code.
class g_00925498_Class
{
public:
    g_00925498_Class() : field_0( &g_009254a0 ) {}
    tQuickTipMgr_Base *field_0;
};
// FUNCTION: STARFLEETOP 0x004c7654
g_00925498_Class g_00925498;
