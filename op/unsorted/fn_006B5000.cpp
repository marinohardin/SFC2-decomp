// Unit:      unsorted/fn_006B5000.cpp
// Functions: 0x006b5060 to 0x006b56f0, 5 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <windows.h>
#include "Tiger/tUniFont.h"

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

// FUNCTION: STARFLEETOP 0x006b5660
int ComputeBoundingWidth( tUniFont &font, const void *pString, int kCnt, unsigned char bStrIsWide, unsigned char bNoPrefix )
{
    int boundingWd = 0;
    for ( int i = 0; i < kCnt; i++ )
    {
        unsigned int ch;
        if ( bStrIsWide )
        {
            ch = *(const unsigned short *)pString;
            pString = (const unsigned short *)pString + 1;
        }
        else
        {
            ch = *(const unsigned char *)pString;
            pString = (const unsigned char *)pString + 1;
        }

        // "&&" draws one '&'; a single '&' is a prefix and has no width.
        if ( !bNoPrefix && ch == '&' && i + 1 < kCnt )
        {
            if ( bStrIsWide )
            {
                if ( *(const unsigned short *)pString != '&' )
                    continue;
                i++;
                pString = (const unsigned short *)pString + 1;
            }
            else
            {
                if ( *(const unsigned char *)pString != '&' )
                    continue;
                i++;
                pString = (const unsigned char *)pString + 1;
            }
        }

        const tCharInfo *info = font.mGetCharInfo( ch );
        if ( info )
            boundingWd += info->field_4;
    }
    return boundingWd;
}
