// Unit:      unsorted/fn_0068B000.cpp
// Functions: 0x0068b3d0 to 0x0068bb00, 11 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#define fn_tBrowser_cpp 1	// MATCH-ONLY: tVisObject.h declares 0x0068b7d0 for this unit
#define TBROWSER_SLOT_44	// MATCH-ONLY: shows this unit the slot 0x0068b8a0 calls
#include "unsorted/tBrowser.h"
#include "unsorted/fn_0068ff60_Root.h"
#include "unsorted/fn_0046b742_Owner.h"
#include "Tiger/tFile.h"
#include "Tiger/tFileSession.h"
#include "Tiger/tsay.h"
#include "Tiger/tgthread.h"
#include "unsorted/tRulerBreak.h"
#include "unsorted/tSurface.h"
#include "unsorted/tHtmlParser.h"
#include "unsorted/tScrollBox.h"
#define TUNIFONT_DTOR_OUT_OF_LINE	// MATCH-ONLY: see Tiger/tUniFont.h
#include "Tiger/tUniFont.h"

extern unsigned short g_00883626;	// HYPOTHESIS: the character whose height is the font's

// HYPOTHESIS: writes the path into the string, as a "file://" address.
void fn_0068ae30( tString &s, tPath path );
fn_0068d830_Item *fn_006903f0( fn_0068ff60_Root *root );
fn_0068ff60_Root *fn_00690340( char *text, tString &name, fn_0068ff60_Root *root, tDir dir );

extern tSay g_00c693a0;	// HYPOTHESIS: the say the warning below goes through (as in tSession.cpp)
extern unsigned char g_00c69414;	// HYPOTHESIS: set, it silences that warning
// MATCH-ONLY: an empty debug print, folded with LogThreadEvent (0x006c9980).
typedef void (*fn_006c9980_Message)( const char *format, ... );

// HYPOTHESIS: loads a page ("file" or "file#anchor") into the browser named, or into the one
// given, and goes to the anchor; returns the browser the page was loaded into.
// FUNCTION: STARFLEETOP 0x0068b3d0
tBrowser *fn_0068b3d0( tString page, tString name, tBrowser *browser )
{
	tFile		file;
	tBrowser	*result = 0;

	if ( g_00c690d0 && g_00c690d0->vfunction51( page, name, browser, &result ) )
		return result;
	if ( page.mStrLen() == 0 )
		return result;

	tString	anchor;
	long	pos = page.find( "#", 0 );
	long	length = page.mStrLen();

	if ( pos >= 0 && pos < length )
	{
		anchor = page.substr( pos + 1, length - pos - 1 );
		page = page.substr( 0, pos );
	}

	if ( page.mStrLen() )
	{
		tFileSession	&session = tFile::mGetFileSession();
		tDir	dir;

		dir = session.mGetSpecialDir( (eSpecialDir)6 );

		if ( browser && tDir( browser->field_94 ).mValid() )
			dir = browser->field_94;

		tPath	path = tFile::gGetPath( page.mCharStr(), dir );

		if ( path.mValid() && path.mExist() && file.mOpenForRead( path, 0 ) )
		{
			long	size = file.mGetLength();
			char	*text = new char[ size + 1 ];

			file.mRead( text, size );
			text[ size ] = 0;
			// HYPOTHESIS: the browser is the root object of the HTML parse (fn_0068ff60_Root.h).
			result = (tBrowser *)fn_00690340( text, name, (fn_0068ff60_Root *)browser, path.mGetParentDir() );
			if ( result )
				result->vfunction42( path );
			delete text;
		}
		else
		{
			if ( !g_00c69414 )
			{
				( (fn_006c9980_Message)LogThreadEvent )( "Unable to find or open HTML file %s\n", page.mCharStr() );
				g_00c693a0.mSay( "Unable to find or open HTML file %s\n", page.mCharStr() );
			}
			return result;
		}
	}

	if ( ( browser || result ) && anchor.mStrLen() )
	{
		if ( result )
			result->fn_0068b9c0( anchor );
		else
			browser->fn_0068b9c0( anchor );
	}
	return result;
}

// MATCH-ONLY: inlined twice into 0x0068b7f0; written out there, the coordinates load as words
// where the original extends them to int.
static inline void fn_setArea( tBrowser *browser, int left, int top, int right, int bottom )
{
	browser->tObjBase::vfunction9( left, top, right, bottom );
}

// FUNCTION: STARFLEETOP 0x0068b7d0
tPoint tRect::fn_0068b7d0() const
{
	tPoint point;
	point.x = left;
	point.y = top;
	return point;
}

// HYPOTHESIS: the browser is the root object of the HTML parse; takes the parsed page, drops
// the old one and takes the page's height.
// HYPOTHESIS: tObjBase's slot 9 (0x0067cc70) takes int, not short: the original sign-extends the
// coordinates, this loads words. With int there and in its overrides, and both calls written out as
// "browser->tObjBase::vfunction9( ..., browser->field_34.top + item->fn_0068ed20() )", it is exact.
// FUNCTION: STARFLEETOP 0x0068b7f0
void fn_0068ff60_Root::fn_0068b7f0( fn_0068d830_Item *item )
{
	tBrowser	*browser = (tBrowser *)this;

	if ( browser->field_90 )
		delete browser->field_90;
	browser->field_90 = 0;
	fn_setArea( browser, browser->field_34.left, browser->field_34.top, browser->field_34.right,
		browser->field_34.top );
	if ( item )
	{
		browser->field_90 = item;
		fn_setArea( browser, browser->field_34.left, browser->field_34.top, browser->field_34.right,
			browser->field_34.top + (short)item->fn_0068ed20() );
	}
}

// FUNCTION: STARFLEETOP 0x0068b860
void tBrowser::vfunction9( short left, short top, short right, short bottom )
{
	field_34.mSet( left, top, right, bottom );
	// HYPOTHESIS: the browser is the root object of the HTML parse (fn_0068ff60_Root.h).
	( (fn_0068ff60_Root *)this )->fn_0068b7f0( fn_006903f0( (fn_0068ff60_Root *)this ) );
}

// HYPOTHESIS: loads the page into the browser (or a new one) and hands the first value to the
// browser the page was loaded into; the value's type is not known.
// FUNCTION: STARFLEETOP 0x0068b8a0
void fn_0068b8a0( void *value, const char *page, tBrowser *browser )
{
	tBrowser	*result = fn_0068b3d0( page, "", browser );

	if ( result )
		result->vfunction44( value );
}

// FUNCTION: STARFLEETOP 0x0068b920
void tBrowser::vfunction42( tPath path )
{
	tString	s;

	fn_0068ae30( s, path );
	vfunction43( s );
}

// FUNCTION: STARFLEETOP 0x0068b9c0
void tBrowser::fn_0068b9c0( tString &anchor )
{
	if ( field_90 )
	{
		int	y = field_90->fn_0068ecd0( anchor );
		if ( y >= 0 )
		{
			tScrollBox	*box = 0;
			for ( tObjBase *object = field_0C; object; object = object->field_0C )
			{
				box = dynamic_cast< tScrollBox * >( object );
				if ( box )
					break;
			}
			if ( box )
				box->fn_006883e0( 0, -y );
		}
	}
}

// HYPOTHESIS: whether the font given has the character the lines are measured with.
// FUNCTION: STARFLEETOP 0x0068ba20
bool fn_0068ba20( unsigned long fontID )
{
	tUniFont	font( (eTypeface)1, (eFontStyle)1, (ePointSize)12 );

	font.mSetFontID( fontID & 0xffffff );
	return font.mGetCharInfo( g_00883626 ) != 0;
}

// HYPOTHESIS: the original loads all of eax from field_c before it returns the short; this form
// loads ax only.
// FUNCTION: STARFLEETOP 0x0068baa0
short fn_0068baa0( tUniFont *font )
{
	const tCharInfo *info = font->mGetCharInfo( 0x79 );
	return info ? info->field_c : 0;
}

// FUNCTION: STARFLEETOP 0x0068bac0
void tRulerBreak::fn_0068bac0( tSurface *surface, tPoint *point, const tRect *area, bool whole )
{
	surface->fn_006757f0( 0, point->x, point->y, point->x + field_08, point->y, 1, area );
	point->y += field_06;
}

// FUNCTION: STARFLEETOP 0x0068bb00
void fn_0068bb00_Value::fn_0068bb00( int align )
{
	f_00 = (unsigned char)align;
}
