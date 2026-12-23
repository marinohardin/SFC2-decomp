// Unit:      unsorted/fn_006B5000.cpp
// Functions: 0x006b5060 to 0x006b56f0, 5 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <windows.h>

// FUNCTION: STARFLEETOP 0x006b5060
int GetWindowWidth( void *pWndPtr )
{
    RECT r;
    if ( !GetClientRect( (HWND)pWndPtr, &r ) )
        return 0;
    return r.right - r.left;
}

// FUNCTION: STARFLEETOP 0x006b5090
int GetWindowHeight( void *pWndPtr )
{
    RECT r;
    if ( !GetClientRect( (HWND)pWndPtr, &r ) )
        return 0;
    return r.bottom - r.top;
}
