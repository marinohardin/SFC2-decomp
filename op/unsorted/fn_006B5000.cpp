// Unit:      unsorted/fn_006B5000.cpp
// Functions: 0x006b5060 to 0x006b56f0, 5 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <windows.h>
#include "Tiger/tUniFont.h"
#include "unsorted/tGLDC.h"
#include "unsorted/tGLRectI.h"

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

// Format bits, from their use here: 0x01 centre, 0x02 right, 0x08 vertical centre, 0x10 bottom,
// 0x20 single line (required), 0x40 only compute the rectangle, 0x80 no '&' prefix.
// The centred positions leave out rect.left and rect.top, as the original does.
// FUNCTION: STARFLEETOP 0x006b56f0
int tGLDC::mDrawText( const char *pString, tGLRectI &rect, unsigned long kFmt, int count )
{
    int kCnt;
    if ( count == -1 )
    {
        int len = 0;
        const char *p = pString;
        while ( *p++ )
            len++;
        kCnt = len;
    }
    else
        kCnt = count;

    if ( kFmt & 0x20 )
    {
        unsigned char bNoPrefix = ( kFmt & 0x80 ) != 0;

        if ( kFmt & 0x40 )
        {
            int wd = ComputeBoundingWidth( m68, pString, kCnt, 0, bNoPrefix );
            int ht = m68.mGetFontHeight( ' ' );

            if ( kFmt & 0x02 )
                rect.left = rect.right - wd;
            else if ( kFmt & 0x01 )
            {
                rect.left = ( rect.right - rect.left ) / 2 - wd / 2;
                rect.right = rect.left + wd;
            }
            else
                rect.right = rect.left + wd;

            if ( kFmt & 0x10 )
                rect.top = rect.bottom - ht;
            else if ( kFmt & 0x08 )
            {
                rect.top = ( rect.bottom - rect.top ) / 2 - ht / 2;
                rect.bottom = rect.top + ht;
            }
            else
                rect.bottom = rect.top + ht;
            return 1;
        }

        unsigned long align;
        int x, y;
        if ( kFmt & 0x02 )
        {
            align = 0x02;
            x = rect.right;
        }
        else if ( kFmt & 0x01 )
        {
            align = 0x06;
            x = ( rect.right - rect.left ) / 2;
        }
        else
        {
            align = 0;
            x = rect.left;
        }

        if ( kFmt & 0x10 )
        {
            align |= 0x08;
            y = rect.bottom;
        }
        else if ( kFmt & 0x08 )
        {
            align |= 0x38;
            y = ( rect.bottom - rect.top ) / 2;
        }
        else
            y = rect.top;

        return _mTextOut( align, bNoPrefix, x, y, pString, 0, kCnt );
    }
    return 0;
}
