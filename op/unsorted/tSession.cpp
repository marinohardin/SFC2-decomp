// Unit:      unsorted/tSession.cpp
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// HYPOTHESIS: the analysis puts these functions under tSession; 0x0068ff60 is a free function
// that runs the HTML parser (RTTI tHtmlParser, tHtmlParserBase) over a file.

#include <stack>
#include <vector>
#include "Tiger/tstring.h"
#include "Tiger/tgfsys.h"
#include "unsorted/tVisObject.h"

#include "unsorted/tHtmlParser.h"
// The classes are in unsorted/tHtmlParser.h; empty lines keep the line numbers.





























































































































































// FUNCTION: STARFLEETOP 0x0068ff60
fn_0068ff60_Root *fn_0068ff60( iBasicStringElement *a, tString &b, fn_0068ff60_Root *c, tDir dir )
{
	tHtmlParser	parser;

	parser.fn_00690180( b, c, dir );
	fn_0068d830_Item	*item = parser.fn_00692620( a );
	fn_0068ff60_Root	*root = parser.f_6c;
	if ( root )
	{
		if ( dir.mValid() )
			root->fn_006926e0( dir );
		item->fn_0068d830( root->f_34 );
		root->fn_0068b7f0( item );
	}
	else
		delete item;

	return parser.f_6c;
}

// FUNCTION: STARFLEETOP 0x00690180
void tHtmlParser::fn_00690180( tString &name, fn_0068ff60_Root *root, tDir dir )
{
	f_44 = name;
	f_6c = root;
	f_70 = dir;
}

// FUNCTION: STARFLEETOP 0x006901b0
fn_0068d830_Item *fn_006901b0( fn_0068ff60_Root *root )
{
	tHtmlParser	parser;
	tDir	dir;

	parser.fn_00690180( tString( "" ), root, dir );
	return parser.fn_00692620( root->f_68.mWideStr() );
}

// FUNCTION: STARFLEETOP 0x00690300
// HYPOTHESIS: a wrapper with fn_0068ff60's parameters that passes them on unchanged; the
// argument types are taken from fn_0068ff60.
fn_0068ff60_Root *fn_00690300( iBasicStringElement *a, tString &b, fn_0068ff60_Root *c, tDir dir )
{
	return fn_0068ff60( a, b, c, dir );
}

// FUNCTION: STARFLEETOP 0x00690340
// HYPOTHESIS: the same wrapper taking the text as a narrow string.
fn_0068ff60_Root *fn_00690340( char *a, tString &b, fn_0068ff60_Root *c, tDir dir )
{
	tString	text;

	text = a;
	return fn_00690300( text.mWideStr(), b, c, dir );
}

// FUNCTION: STARFLEETOP 0x006903f0
// HYPOTHESIS: a wrapper that passes the root on to fn_006901b0 unchanged.
fn_0068d830_Item *fn_006903f0( fn_0068ff60_Root *root )
{
	return fn_006901b0( root );
}

// FUNCTION: STARFLEETOP 0x00690400
// HYPOTHESIS: both callees take this in ecx, so they are taken as members of the same class.
void tHtmlParser::fn_00690400()
{
	if ( fn_0068f660() )
	{
		tString	name;

		fn_0068f6b0( name );
		if ( f_44.mStrLen() == 0 )
			f_44 = name;
	}
}

// tBrowser (RTTI) is in unsorted/tBrowser.h; the comment lines keep the line numbers.
#include "unsorted/tBrowser.h"
//
//
//

// FUNCTION: STARFLEETOP 0x00690480
// HYPOTHESIS: finds the first browser in an object's tree, the object first, then its children
// (+0x24, siblings through +0x4) depth first.
tBrowser *fn_00690480( tObjBase *object )
{
	if ( object )
	{
		tBrowser	*browser = dynamic_cast< tBrowser * >( object );

		if ( browser )
			return browser;
		for ( tObjBase *child = object->field_24; child; child = child->field_04 )
		{
			browser = fn_00690480( child );
			if ( browser )
				return browser;
		}
	}
	return 0;
}

#include "Tiger/tsay.h"

extern tSay g_00c693a0;	// HYPOTHESIS: the say the warnings below go through (as in tScrollBar.cpp)
extern unsigned char g_00c69414;	// HYPOTHESIS: set, it silences those warnings
void LogThreadEvent( char*, long ); typedef void (*fn_006c9980_Message)( const char *format, ... );	// MATCH-ONLY: an empty debug print, folded with LogThreadEvent (0x006c9980)

// HYPOTHESIS: what 0x00675ec0 (in the tCastMgr range) finds for a group name.
class fn_00675ec0_Result;
fn_00675ec0_Result *fn_00675ec0( const tString &name );

// HYPOTHESIS: the group object 0x00674780 finds or loads; fn_00690480 searches its children.
class fn_00674780_Group : public tObjBase
{
public:
	tObjBase	*fn_00685ac0( fn_00675ec0_Result *name );
};

// HYPOTHESIS: the object at 0x00c690d0 that holds the groups.
class fn_00674750_Owner
{
public:
	tObjBase	*fn_00674750( fn_00675ec0_Result *name );
	fn_00674780_Group	*fn_00674780( fn_00675ec0_Result *name );
};

extern fn_00674750_Owner *g_00c690d0;

// FUNCTION: STARFLEETOP 0x006904d0
// HYPOTHESIS: finds the browser named by f_44 ("group" or "group.object"), hands it the text and
// lays the result out in its rectangle. The browser found is taken as the root at +0x6c.
void tHtmlParser::fn_006904d0()
{
	if ( f_d8 )
		return;

	tVisObject	*browser = 0;

	if ( f_44.mStrLen() )
	{
		tString	groupName;
		tString	objectName;

		long	pos = f_44.find( ".", 0 );
		if ( pos >= 0 && pos < f_44.mStrLen() )
		{
			groupName = f_44.substr( 0, pos );
			objectName = f_44.substr( pos + 1 );
		}
		else
			groupName = f_44;

		fn_00675ec0_Result	*group = fn_00675ec0( groupName );
		if ( !group )
		{
			if ( !g_00c69414 )
			{
				( (fn_006c9980_Message)LogThreadEvent )( "don't recognize group '%s'\n", groupName.mCharStr() );
				g_00c693a0.mSay( "don't recognize group '%s'\n", groupName.mCharStr() );
			}
		}
		else
		{
			if ( g_00c690d0 )
			{
				tObjBase	*object = g_00c690d0->fn_00674750( group );
				if ( object )
					browser = dynamic_cast< tBrowser * >( (tVisObject *)object );
			}
			if ( !browser )
			{
				fn_00674780_Group	*loaded = 0;

				if ( g_00c690d0 )
					loaded = g_00c690d0->fn_00674780( group );
				if ( !loaded )
				{
					if ( !g_00c69414 )
					{
						( (fn_006c9980_Message)LogThreadEvent )( "failed to find or load group '%s'\n", groupName.mCharStr() );
						g_00c693a0.mSay( "failed to find or load group '%s'\n", groupName.mCharStr() );
					}
				}
				else
				{
					if ( objectName.mStrLen() )
					{
						fn_00675ec0_Result	*name = fn_00675ec0( objectName.mCharStr() );
						if ( !name )
						{
							if ( !g_00c69414 )
							{
								( (fn_006c9980_Message)LogThreadEvent )( "found group '%s' but don't recognize '%s'\n", groupName.mCharStr(), objectName.mCharStr() );
								g_00c693a0.mSay( "found group '%s' but don't recognize '%s'\n", groupName.mCharStr(), objectName.mCharStr() );
							}
						}
						else
						{
							tObjBase	*object = loaded->fn_00685ac0( name );
							if ( !object )
							{
								if ( !g_00c69414 )
								{
									( (fn_006c9980_Message)LogThreadEvent )( "found group '%s' but not object '%s'\n", groupName.mCharStr(), objectName.mCharStr() );
									g_00c693a0.mSay( "found group '%s' but not object '%s'\n", groupName.mCharStr(), objectName.mCharStr() );
								}
							}
							else
								browser = dynamic_cast< tBrowser * >( (tVisObject *)object );
						}
					}
					if ( !browser )
					{
						browser = fn_00690480( loaded );
						if ( !browser )
						{
							if ( !g_00c69414 )
							{
								( (fn_006c9980_Message)LogThreadEvent )( "failed to find child browser in group '%s'\n", groupName.mCharStr() );
								g_00c693a0.mSay( "failed to find child browser in group '%s'\n", groupName.mCharStr() );
							}
						}
					}
				}
			}
		}
	}

	// HYPOTHESIS: the root at +0x6c is the browser (both carry the rectangle at +0x34).
	if ( browser && browser != (tVisObject *)f_6c )
		f_6c = (fn_0068ff60_Root *)browser;

	if ( f_6c )
	{
		f_6c->f_68 = f_04;
		f_40->fn_0068d830( f_6c->f_34 );
	}
	else
	{
		if ( !g_00c69414 )
		{
			( (fn_006c9980_Message)LogThreadEvent )( "Cannot display text - no browser found!\n" );
			g_00c693a0.mSay( "Cannot display text - no browser found!\n" );
		}
		f_40->fn_0068d830( tRect( 0, 0, 200, 300 ) );
	}
	f_3c &= ~1;
}

// FUNCTION: STARFLEETOP 0x00690900
// HYPOTHESIS: a heading tag (h1 to h6): the digit after the tag name sets the size, an align
// attribute the alignment; other attributes are skipped.
void tHtmlParser::fn_00690900()
{
	int	level = *f_08 - '0';

	if ( level <= 6 && level >= 1 )
	{
		f_08++;
		f_40->fn_0068db60();
		fn_006916f0( 7 - level, 0 );

		tString	name;
		int	align = f_8c.f_00;

		while ( fn_0068f5c0( name ) )
		{
			if ( name == "align" )
				align = fn_00691fd0();
			else
				fn_0068f480();
		}
		fn_006910a0( align );
		f_92 = ' ';
	}
}

// FUNCTION: STARFLEETOP 0x006909f0
void tHtmlParser::fn_006909f0()
{
	f_40->fn_0068db60();
	fn_00691ed0();
	fn_00691270();
	f_92 = ' ';
}

// FUNCTION: STARFLEETOP 0x00690a20
void tHtmlParser::fn_00690a20()
{
	f_40->fn_0068db40( 1 );
	f_40->fn_0068e7b0( &f_80 );
	f_40->fn_0068e860( &f_8c, 1 );
	f_92 = ' ';
}

// FUNCTION: STARFLEETOP 0x00690a60
// HYPOTHESIS: an anchor tag: with no name attribute it starts a link to href in browser,
// otherwise it marks a named anchor; f_b4 records which, for the closing tag.
void tHtmlParser::fn_00690a60()
{
	tString	href;
	tString	browser;
	tString	name;
	tString	anchor;

	while ( fn_0068f5c0( name ) )
	{
		if ( name == "href" )
		{
			if ( fn_0068f660() )
				fn_0068f6b0( href );
		}
		else if ( name == "browser" )
		{
			if ( fn_0068f660() )
				fn_0068f6b0( browser );
		}
		else if ( name == "name" )
		{
			if ( fn_0068f660() )
				fn_0068f6b0( anchor );
		}
		else
			fn_0068f480();
	}

	if ( anchor.mStrLen() == 0 )
	{
		fn_00691360();
		f_84 = f_40->f_9c;
		f_40->fn_0068e7b0( &f_80 );
		f_40->fn_0068e3f0( href, browser, 0 );
		f_b4.push( 0 );
	}
	else
	{
		f_40->fn_0068e8e0( anchor );
		f_b4.push( (tCoopThread*)1 );
	}
}

// FUNCTION: STARFLEETOP 0x00690de0
// HYPOTHESIS: the closing anchor tag: a link (entry 0 in f_b4) ends here; the entry is dropped.
// Not exact (99.6%): the original has &f_80 in ecx and the color in eax, this has edx and ecx. No change
// from the color or &f_80 in a local, an inline getter for f_a4, or operator= taking a const int &.
void tHtmlParser::fn_00690de0()
{
	if ( !f_b4.empty() )
	{
		if ( f_b4.top() == 0 )
		{
			fn_00691390();
			f_84 = f_40->f_a4;
			f_40->fn_0068e7b0( &f_80 );
			f_40->fn_0068e530();
		}
		f_b4.pop();
	}
}

// FUNCTION: STARFLEETOP 0x00690e70
void tHtmlParser::fn_00690e70()
{
	tString	href;
	tString	browser;
	tString	name;

	while ( fn_0068f5c0( name ) )
	{
		if ( name == "href" )
		{
			if ( fn_0068f660() )
				fn_0068f6b0( href );
		}
		else if ( name == "browser" )
		{
			if ( fn_0068f660() )
				fn_0068f6b0( browser );
		}
		else
			fn_0068f480();
	}

	f_40->fn_0068e3f0( href, browser, 1 );
}

// FUNCTION: STARFLEETOP 0x00690fb0
void tHtmlParser::fn_00690fb0()
{
	f_40->fn_0068e530();
}

// FUNCTION: STARFLEETOP 0x00690fc0
// HYPOTHESIS: a paragraph tag: like fn_00690900 without the size, an align attribute sets the
// alignment; other attributes are skipped.
void tHtmlParser::fn_00690fc0()
{
	f_40->fn_0068db60();

	tString	name;
	int	align = f_8c.f_00;

	while ( fn_0068f5c0( name ) )
	{
		if ( name == "align" )
			align = fn_00691fd0();
		else
			fn_0068f480();
	}
	fn_006910a0( align );
	f_92 = ' ';
}

// FUNCTION: STARFLEETOP 0x00691080
void tHtmlParser::fn_00691080()
{
	f_40->fn_0068db60();
	fn_00691270();
	f_92 = ' ';
}

// FUNCTION: STARFLEETOP 0x006910a0
void tHtmlParser::fn_006910a0( int align )
{
	f_a4.push_back( (tCoopThread*)f_8c.f_00 );
	f_8c.fn_0068bb00( align );
	f_40->fn_0068e860( &f_8c, 1 );
}

// FUNCTION: STARFLEETOP 0x00691270
void tHtmlParser::fn_00691270()
{
	if ( f_a4.size() != 0 )
	{
		f_8c.fn_0068bb00( (int)f_a4.back() );
		f_a4.pop_back();
		f_40->fn_0068e860( &f_8c, 1 );
	}
}

// FUNCTION: STARFLEETOP 0x006912f0
void tHtmlParser::fn_006912f0()
{
	f_40->fn_0068db40( 0 );
	fn_006910a0( 1 );
	f_40->fn_0068e7b0( &f_80 );
	f_40->fn_0068e860( &f_8c, 1 );
}

// FUNCTION: STARFLEETOP 0x00691330
void tHtmlParser::fn_00691330()
{
	f_40->fn_0068db40( 0 );
	fn_00691270();
	f_40->fn_0068e7b0( &f_80 );
	f_92 = ' ';
}

// FUNCTION: STARFLEETOP 0x00691360
void tHtmlParser::fn_00691360()
{
	f_80 |= 0x80000000;
	f_c8++;
	f_40->fn_0068e7b0( &f_80 );
}

// FUNCTION: STARFLEETOP 0x00691390
void tHtmlParser::fn_00691390()
{
	if ( f_c8 == 1 )
		f_80 &= 0x7fffffff;
	if ( f_c8 != 0 )
		f_c8--;
	f_40->fn_0068e7b0( &f_80 );
}

// FUNCTION: STARFLEETOP 0x006913d0
void tHtmlParser::fn_006913d0()
{
	if ( f_c4 == 0 )
		f_80 = f_80 & ~0x10000 | 0x40000;
	f_c4++;
	f_40->fn_0068e7b0( &f_80 );
}

// FUNCTION: STARFLEETOP 0x00691410
void tHtmlParser::fn_00691410()
{
	if ( f_c4 == 1 )
	{
		f_80 &= ~0x40000;
		if ( ( f_80 & 0xff0000 ) == 0 )
			f_80 |= 0x10000;
	}
	if ( f_c4 != 0 )
		f_c4--;
	f_40->fn_0068e7b0( &f_80 );
}

// FUNCTION: STARFLEETOP 0x00691460
void tHtmlParser::fn_00691460()
{
	if ( f_c6 == 0 )
		f_80 = f_80 & ~0x10000 | 0x20000;
	f_c6++;
	f_40->fn_0068e7b0( &f_80 );
}

// FUNCTION: STARFLEETOP 0x006914a0
void tHtmlParser::fn_006914a0()
{
	if ( f_c6 == 1 )
	{
		f_80 &= ~0x20000;
		if ( ( f_80 & 0xff0000 ) == 0 )
			f_80 |= 0x10000;
	}
	if ( f_c6 != 0 )
		f_c6--;
	f_40->fn_0068e7b0( &f_80 );
}

// FUNCTION: STARFLEETOP 0x006914f0
void tHtmlParser::fn_006914f0()
{
	f_88 = dc_ReadColorAttribute();
	f_40->fn_0068e7b0( &f_80 );
}

// FUNCTION: STARFLEETOP 0x00691510
void tHtmlParser::fn_00691510()
{
	f_88 = 0;
	f_40->fn_0068e7b0( &f_80 );
}

// FUNCTION: STARFLEETOP 0x00691530
// HYPOTHESIS: an image tag: a src attribute names the image, an align attribute places it
// (2 by default); the image is added only when a src was given.
void tHtmlParser::fn_00691530()
{
	tString	name;
	tString	src;
	int	align = 2;
	bool	haveSrc = false;

	while ( fn_0068f5c0( name ) )
	{
		if ( name == "src" )
		{
			if ( !fn_0068f660() )
				return;
			fn_0068f6b0( src );
			haveSrc = true;
		}
		else if ( name == "align" )
		{
			tString	value;

			if ( fn_0068f660() )
			{
				fn_0068f630( value );
				if ( value == "top" )
					align = 1;
				else if ( value == "middle" )
					align = 0;
			}
		}
		else
			fn_0068f480();
	}

	if ( haveSrc )
		f_40->fn_0068e560( src, align, f_70 );
}
