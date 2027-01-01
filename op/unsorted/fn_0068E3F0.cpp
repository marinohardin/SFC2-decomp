// Unit:      unsorted/fn_0068E3F0.cpp
// Functions: 0x0068e3f0 to 0x0068edd0, 15 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#define THTMLLINE_SHORT_LINK	// MATCH-ONLY: see unsorted/tHTMLLine.h
#include <new>
#include <vector>
#include "unsorted/fn_0068ed80_vector.h"
#include "unsorted/tHtmlParser.h"
#include "unsorted/tImageSegment.h"
#include "unsorted/tTextLine.h"
#include "unsorted/tDrawHTML.h"
#define TUNIFONT_DTOR_OUT_OF_LINE	// MATCH-ONLY: see Tiger/tUniFont.h
#include "Tiger/tUniFont.h"
template<> void std::vector< unsigned long >::insert( iterator _P, size_type _M, const unsigned long& _X );	// 0x0071b780
bool fn_0068ba20( unsigned long fontID );	// unsorted/fn_0068B000.cpp

class tCoopThread;
// MATCH-ONLY: defined at the end; declared before the first use.
template<> inline tCoopThread** std::vector< tCoopThread* >::_Ucopy( const_iterator _F, const_iterator _L, iterator _P );

extern char g_00883628;	// HYPOTHESIS: set, a link whose +0x50 is set can be followed too

// MATCH-ONLY: the links' insert (0x0068f050) by its address: under its own name this unit emits a copy of it.
struct fn_0068f050_vector : public std::vector<fn_0068ef40_Element>
{
	void	fn_0068f050( iterator _P, size_type _M, const fn_0068ef40_Element &_X );
	iterator	insertOne( iterator _P, const fn_0068ef40_Element &_X )
	{
		size_type _O = _P - begin();
		fn_0068f050( _P, 1, _X );
		return ( begin() + _O );
	}
	void	push_back( const fn_0068ef40_Element &_X ) { insertOne( end(), _X ); }
};

// The element class is in the header; the empty lines keep the line numbers.
#include "unsorted/fn_0068e4e0.h"









class fn_0068ed40_Vec
{
public:
	void fn_0068ed40();
	int m0;
	fn_0068e4e0* m4;
	fn_0068e4e0* m8;
	fn_0068e4e0* mc;
};

// HYPOTHESIS: opens a link: the page keeps its target and browser, and the segments that follow take
// its number, counted from 1.
// FUNCTION: STARFLEETOP 0x0068e3f0
void fn_0068d830_Item::fn_0068e3f0( tString &href, tString &browser, int c )
{
	// HYPOTHESIS: the parsed page is the tDrawHTML (unsorted/tDrawHTML.h).
	tDrawHTML *page = (tDrawHTML *)this;
	fn_0068ef40_Element blank;
	( (fn_0068f050_vector &)page->field_1c ).push_back( blank );
	fn_0068ef40_Element &link = page->field_1c.back();
	link.field_00 = href;
	link.field_28 = browser;
	link.field_50 = c;
	f_2c = page->field_1c.size();
	f_04.back()->vfunction9( (int)&page->field_8c, f_2c, f_30 );
}

// FUNCTION: STARFLEETOP 0x0068e4e0
fn_0068e4e0::~fn_0068e4e0()
{
}

// FUNCTION: STARFLEETOP 0x0068e530
void fn_0068d830_Item::fn_0068e530()
{
	f_2c = 0;
	// HYPOTHESIS: the parsed page is the tDrawHTML (unsorted/tDrawHTML.h).
	f_04.back()->vfunction9( (int)&((tDrawHTML *)this)->field_8c, 0, f_30 );
}

// FUNCTION: STARFLEETOP 0x0068e560
void fn_0068d830_Item::fn_0068e560( tString &src, int align, tDir dir )
{
	tImageSegment *segment = fn_0068d480( src, align, dir );
	if ( segment )
	{
		segment->field_04 = f_2c;
		if ( f_30.mStrLen() )
		{
			segment->field_08 = f_30;
			f_30 = "";
		}
		tTextLine *line = (tTextLine *)f_04.back();
		if ( segment->field_32 + line->field_08
			> (unsigned short)( line->field_22 - line->field_24.field_05 - line->field_24.field_04 ) )
		{
			line = line->fn_0068c0f0( 0 );
			// MATCH-ONLY: the casts name the vectors' folded members by the element types the symbol
			// table knows them under.
			( (std::vector<unsigned long> *)&f_04 )->push_back( (unsigned long)(tHTMLLine *)line );
		}
		( (std::vector<tCoopThread*> *)&line->field_10 )->push_back( (tCoopThread *)segment );
		line->fn_0068bd70();
	}
}

// HYPOTHESIS: whether two settings of the font and the colours differ.
inline bool fn_0068e7b0_Differ( const fn_0068bb30_State &a, const fn_0068bb30_State &b )
{
	return a.field_00 != b.field_00 || a.field_04 != b.field_04 || a.field_08 != b.field_08;
}

// HYPOTHESIS: changes the page's font and colours. A font that lacks the measuring character is
// compared as the default one, but the settings are stored as given.
// FUNCTION: STARFLEETOP 0x0068e7b0
void fn_0068d830_Item::fn_0068e7b0( int *a )
{
	fn_0068bb30_State &current = ((tDrawHTML *)this)->field_8c;
	fn_0068bb30_State state = *(fn_0068bb30_State *)a;
	if ( fn_0068e7b0_Differ( current, state ) )
	{
		if ( !fn_0068ba20( state.field_00 ) )
		{
			state.field_00 = ( state.field_00 & ~0xff ) | 0xa;
			state.field_00 = ( state.field_00 & ~0xff00 ) | 0x100;
			state.field_00 = ( state.field_00 & ~0xff0000 ) | 0x10000;
		}
		if ( fn_0068e7b0_Differ( current, state ) )
		{
			current = *(fn_0068bb30_State *)a;
			f_04.back()->vfunction9( (int)a, f_2c, f_30 );
		}
	}
}

// FUNCTION: STARFLEETOP 0x0068e860
void fn_0068d830_Item::fn_0068e860( fn_0068bb00_Value *a, bool force )
{
	fn_0068bb30_Flags &flags = ((tDrawHTML *)this)->field_84;
	if ( flags.field_00 != a->f_00 || flags.field_04 != a->f_04 || flags.field_05 != a->f_05
		|| flags.field_02 != a->f_02 )
	{
		flags = *(fn_0068bb30_Flags *)a;
		if ( force || ((tTextLine *)f_04.back())->field_08 == 0 )
			f_04.back()->vfunction8( (int)a );
	}
}

// FUNCTION: STARFLEETOP 0x0068e8e0
void fn_0068d830_Item::fn_0068e8e0( tString &name )
{
	f_04.back()->vfunction9( (int)&((tDrawHTML *)this)->field_8c, f_2c, name );
}

// HYPOTHESIS: appends a character. One that does not fit starts a new line, which takes along the
// word it belongs to: the segments, or the part of one, after the line's last space.
// FUNCTION: STARFLEETOP 0x0068e910
void fn_0068d830_Item::fn_0068e910( unsigned short c )
{
	if ( c < 0x1f )
		return;
	tDrawHTML *page = (tDrawHTML *)this;
	tTextLine *line = (tTextLine *)f_04.back();
	if ( !line->field_10.back()->vfunction4() )
	{
		tTextSegment *segment = new tTextSegment;
		segment->vfunction2( (int)&page->field_8c, f_2c );
		if ( f_30.mStrLen() )
		{
			segment->field_08 = f_30;
			f_30 = "";
		}
		// MATCH-ONLY: the casts name the vectors' folded members by the element types the symbol
		// table knows them under, here and below.
		( (std::vector<unsigned long> *)&line->field_10 )->push_back( (unsigned long)segment );
	}
	tUniFont font( (eTypeface)1, (eFontStyle)1, (ePointSize)12 );
	font.mSetFontID( page->field_8c.field_00 & 0xffffff );
	unsigned short room = line->field_22 - line->field_24.field_05 - line->field_24.field_04;
	if ( font.mGetCharWidth( c ) + line->field_08 > room )
	{
		std::vector<unsigned long> word;
		tTextLine *full = line;
		line = line->fn_0068c0f0( 0 );
		while ( full->field_10.size() )
		{
			tTextSegment *segment = full->field_10.back();
			if ( segment->vfunction4() )
			{
				tTextSegment *part = segment->fn_0068c9d0();
				if ( !part )
				{
					word.push_back( (unsigned long &)segment );
					( (std::vector<tCoopThread *> *)&full->field_10 )->pop_back();
					continue;
				}
				word.push_back( (unsigned long)part );
			}
			while ( word.size() )
			{
				( (std::vector<unsigned long> *)&line->field_10 )->push_back( word.back() );
				word.pop_back();
			}
			break;
		}
		( (std::vector<unsigned long> *)&f_04 )->push_back( (unsigned long)(tHTMLLine *)line );
		full->fn_0068bd70();
		line->fn_0068bd70();
	}
	line->fn_0068c140( c, &page->field_8c );
}

// FUNCTION: STARFLEETOP 0x0068ebe0
fn_0068edd0_owner *fn_0068d830_Item::fn_0068ebe0( tPoint point )
{
	tDrawHTML *page = (tDrawHTML *)this;
	if ( point.y >= page->field_14.top && point.x >= page->field_14.left && point.x <= page->field_14.right )
	{
		std::vector<tHTMLLine *>::iterator it = page->field_04.begin();
		tHTMLLine *line = 0;
		int y = page->field_14.top;
		while ( !line && it != page->field_04.end() )
		{
			int bottom = y + ((tTextLine *)*it)->field_06;
			if ( point.y <= bottom )
				line = *it;
			else
				y = bottom;
			++it;
		}
		if ( line )
		{
			point.x -= page->field_14.left;
			point.y -= y;
			int link = (unsigned short)line->vfunction6( point );
			if ( link > 0 && link <= page->field_1c.size() )
			{
				fn_0068ef40_Element *element = &page->field_1c[link - 1];
				if ( !element->field_50 || g_00883628 )
					return (fn_0068edd0_owner *)element;
			}
		}
	}
	return 0;
}

// FUNCTION: STARFLEETOP 0x0068ecd0
int fn_0068d830_Item::fn_0068ecd0( tString &name )
{
	int height = 0;
	for ( std::vector<tHTMLLine *>::iterator it = f_04.begin(); it != f_04.end(); ++it )
	{
		if ( (*it)->vfunction7( name ) >= 0 )
			return height;
		height += ((tTextLine *)*it)->field_06;
	}
	return -1;
}

// FUNCTION: STARFLEETOP 0x0068ed20
short fn_0068d830_Item::fn_0068ed20()
{
	short height = 0;
	for ( std::vector<tHTMLLine *>::iterator it = f_04.begin(); it != f_04.end(); ++it )
		height += ((tTextLine *)*it)->field_06;
	return height;
}

// FUNCTION: STARFLEETOP 0x0068ed40
void fn_0068ed40_Vec::fn_0068ed40()
{
	fn_0068e4e0* end = m8;
	for (fn_0068e4e0* p = m4; p != end; ++p)
		p->~fn_0068e4e0();
	operator delete(m4);
	mc = m8 = m4 = 0;
}

namespace std
{
// FUNCTION: STARFLEETOP 0x0068ed80
inline unsigned int vector< tSmartPtr< tLanguageTag > >::capacity() const
{
	return _First == 0 ? 0 : _End - _First;
}
}

#include "unsorted/fn_0068edd0_owner.h"
// The class is in the header; the empty lines keep the line numbers.








// The library's _Ucopy of the vector of the threads' pointers, which the original's vectors of
// pointers share.
// FUNCTION: STARFLEETOP 0x0068eda0
template<> inline tCoopThread** std::vector< tCoopThread* >::_Ucopy( const_iterator _F, const_iterator _L, iterator _P )
{
	for ( ; _F != _L; ++_P, ++_F )
		allocator.construct( _P, *_F );
	return ( _P );
}

// MATCH-ONLY: with inline expansion off, makes this unit emit the _Ucopy above. Not a function of
// the original.
struct fn_0068eda0_use : public std::vector< tCoopThread* > { void use(); };
#pragma inline_depth( 0 )
void fn_0068eda0_use::use() { _Ucopy( 0, 0, 0 ); }
#pragma inline_depth()

// FUNCTION: STARFLEETOP 0x0068edd0
int * fn_0068edd0_owner::fn_0068edd0()
{
	return &m_28;
}

// MATCH-ONLY: makes VC6 emit capacity, which is inline as every other unit has it, out of line.
#pragma inline_depth( 0 )
unsigned int fn_emit_0068ed80( const std::vector< tSmartPtr< tLanguageTag > >& tags ) { return tags.capacity(); }
#pragma inline_depth()
