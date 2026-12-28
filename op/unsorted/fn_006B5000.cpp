// Unit:      unsorted/fn_006B5000.cpp
// Functions: 0x006b5060 to 0x006b56f0, 5 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <windows.h>
#include "Tiger/tUniFont.h"
#include "unsorted/tFontDraw.h"
#include "unsorted/tGLDC.h"
#include "unsorted/tGLRectI.h"
#include "unsorted/tGLSurface.h"

int ComputeBoundingWidth( tUniFont &font, const void *pString, int kCnt, unsigned char bStrIsWide, unsigned char bNoPrefix );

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

// Align bits, from their use here: 0x01 draw at the current position and move it, 0x02 right,
// 0x06 centre, 0x08 bottom, 0x18 baseline, 0x38 vertical centre.
// FUNCTION: STARFLEETOP 0x006b50c0
unsigned char tGLDC::_mTextOut(unsigned long align, int flags, int x, int y, const void *text, unsigned char wide, int count)
{
    tGLSurface *surface = m28;
    if ( !surface )
        return 0;

    if ( count == -1 )
    {
        if ( wide )
        {
            int len = 0;
            const unsigned short *p = (const unsigned short *)text;
            while ( *p++ )
                len++;
            count = len;
        }
        else
        {
            int len = 0;
            const char *p = (const char *)text;
            while ( *p++ )
                len++;
            count = len;
        }
    }

    tUniFont &font = m68;
    int wd = ComputeBoundingWidth( font, text, count, wide, flags );
    int ht = font.mGetFontHeight( ' ' );

    if ( align & 0x01 )
    {
        x = m0c;
        y = m10;
    }

    if ( ( align & 0x06 ) == 0x06 )
    {
        x -= wd / 2;
        if ( align & 0x01 )
            m10 += ht;
    }
    else if ( align & 0x02 )
    {
        x -= wd;
        if ( align & 0x01 )
            m0c -= wd;
    }
    else if ( align & 0x01 )
        m0c += wd;

    if ( ( align & 0x38 ) == 0x38 )
        y -= ht / 2;
    else if ( ( align & 0x18 ) == 0x18 )
    {
        const tCharInfo *info = font.mGetCharInfo( ' ' );
        if ( info )
            y -= info->field_c;
        else
            y += ht / 6 - ht;
    }
    else if ( align & 0x08 )
        y -= ht;

    const tGLRectI &clip = mGetClipRect();
    if ( x >= clip.right )
        return 0;
    int right = x + wd;
    if ( right <= clip.left )
        return 0;
    if ( y >= clip.bottom )
        return 0;
    int bottom = y + ht;
    if ( bottom <= clip.top )
        return 0;

    if ( !surface->mLock() )
        return 0;

    if ( m08 )
    {
        tGLRectI r;
        r.left = x;
        r.top = y;
        r.right = right;
        r.bottom = bottom;
        if ( r.left < clip.left )
            r.left = clip.left;
        if ( r.top < clip.top )
            r.top = clip.top;
        if ( r.right > clip.right )
            r.right = clip.right;
        if ( r.bottom > clip.bottom )
            r.bottom = clip.bottom;

        unsigned long save = m18;
        m18 = m20;
        mFillRect( &r, 0 );
        m18 = save;
    }

    int bits = surface->mGetPixFmt().field_0038;
    long pitch = surface->mGetPitch();
    unsigned char *base = (unsigned char *)surface->mGetBitsPtr() + pitch * y;
    int underline = 0;
    unsigned int ch;
    if ( wide )
    {
        ch = *(const unsigned short *)text;
        text = (const unsigned short *)text + 1;
    }
    else
    {
        ch = *(const unsigned char *)text;
        text = (const unsigned char *)text + 1;
    }

    unsigned int color = m18;
    unsigned char started = 0;
    void *dest;
    for ( int i = 0; ch != 0 && i < count; i++ )
    {
        // "&&" draws one '&'; a single '&' underlines the character after it.
        if ( !flags && ch == '&' && i + 1 < count )
        {
            if ( wide )
            {
                if ( *(const unsigned short *)text == '&' )
                {
                    i++;
                    text = (const unsigned short *)text + 1;
                }
                else
                    goto prefix;
            }
            else
            {
                if ( *(const unsigned char *)text == '&' )
                {
                    i++;
                    text = (const unsigned char *)text + 1;
                }
                else
                {
prefix:
                    underline = 1;
                    goto next;
                }
            }
        }

        {
            const tCharInfo *info = font.mGetCharInfo( ch );
            if ( info )
            {
                if ( !started )
                {
                    if ( x + info->field_4 >= clip.left )
                    {
                        started = 1;
                        dest = base + bits / 8 * x;
                    }
                    else
                        x += info->field_4;
                }

                if ( started )
                {
                if ( underline )
                {
                    int line = info->field_c + 1;
                    unsigned char *p = (unsigned char *)dest;
                    int ux = x;
                    if ( y + line >= clip.top && y + line < clip.bottom )
                    {
                        int uw = info->field_4;
                        if ( x < clip.right )
                        {
                            if ( x < clip.left )
                            {
                                int skip = clip.left - x;
                                uw -= skip;
                                ux = skip + x;
                                if ( uw <= 0 )
                                    goto lined;
                                p += ( (unsigned int)bits >> 3 ) * skip;
                            }
                            if ( uw + ux > clip.right )
                                uw = clip.right - ux;

                            int n;
                            switch ( bits )
                            {
                            case 8:
                            {
                                unsigned char *out = p + line * pitch;
                                for ( n = 0; n < uw; n++ )
                                    *out++ = (unsigned char)color;
                                break;
                            }
                            case 16:
                            {
                                unsigned short *out = (unsigned short *)( p + line * pitch );
                                for ( n = 0; n < uw; n++ )
                                    *out++ = (unsigned short)color;
                                break;
                            }
                            case 24:
                            {
                                unsigned char *out = p + line * pitch;
                                for ( n = 0; n < uw; n++ )
                                {
                                    out[0] = (unsigned char)color;
                                    out[1] = (unsigned char)( color >> 8 );
                                    out[2] = (unsigned char)( color >> 16 );
                                    out += 3;
                                }
                                break;
                            }
                            case 32:
                            {
                                unsigned int *out = (unsigned int *)( p + line * pitch );
                                for ( n = 0; n < uw; n++ )
                                    *out++ = color;
                                break;
                            }
                            }
                        }
                    }
                }
lined:
                dest = tFontDraw::mDrawGlyphClipped( clip, x, y, color, bits, pitch, dest, *info );
                x += info->field_4;
                }
            }
        }
        underline = 0;
next:
        if ( wide )
        {
            ch = *(const unsigned short *)text;
            text = (const unsigned short *)text + 1;
        }
        else
        {
            ch = *(const unsigned char *)text;
            text = (const unsigned char *)text + 1;
        }
    }

    surface->mUnlock();
    return 1;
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
