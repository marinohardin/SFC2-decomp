// Unit:      unsorted/fn_0068B000.cpp
// Functions: 0x0068b3d0 to 0x0068bb00, 11 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/tBrowser.h"
#include "unsorted/fn_0068ff60_Root.h"
#include "unsorted/fn_0046b742_Owner.h"
#include "Tiger/tFile.h"
#include "Tiger/tFileSession.h"
#include "Tiger/tsay.h"
#include "Tiger/tgthread.h"
#include "unsorted/tRulerBreak.h"
#include "unsorted/tSurface.h"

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

// FUNCTION: STARFLEETOP 0x0068b860
void tBrowser::vfunction9( short left, short top, short right, short bottom )
{
	field_34.mSet( left, top, right, bottom );
	// HYPOTHESIS: the browser is the root object of the HTML parse (fn_0068ff60_Root.h).
	( (fn_0068ff60_Root *)this )->fn_0068b7f0( fn_006903f0( (fn_0068ff60_Root *)this ) );
}

// FUNCTION: STARFLEETOP 0x0068b920
void tBrowser::vfunction42( tPath path )
{
	tString	s;

	fn_0068ae30( s, path );
	vfunction43( s );
}

// FUNCTION: STARFLEETOP 0x0068bac0
void tRulerBreak::fn_0068bac0( tSurface *surface, tPoint *point, const tRect *area, bool whole )
{
	surface->fn_006757f0( 0, point->x, point->y, point->x + field_08, point->y, 1, area );
	point->y += field_06;
}
