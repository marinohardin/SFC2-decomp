// Unit:      unsorted/tHTMLLine.cpp
// Functions: 0x0068eeb0 to 0x0068eef0, 5 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <new>
#define THTMLLINE_INLINE_DESTRUCTOR
#include "unsorted/tHTMLLine.h"
#include "unsorted/tVisObject.h"

// The inline destructor is in unsorted/tHTMLLine.h.

#include <streambuf>

// MATCH-ONLY: a whole-class specialization that declares the one member, so that VC6 emits it here.
namespace std
{
template<> class basic_streambuf< char, char_traits<char> >
{
protected:
	virtual int overflow( int value );
};
}

// FUNCTION: STARFLEETOP 0x0068eec0
short tHTMLLine::vfunction6( tPoint point )
{
	return 0;
}

// The library's default overflow: returns end of file.
// FUNCTION: STARFLEETOP 0x0068eed0
inline int std::basic_streambuf<char, std::char_traits<char> >::overflow( int )
{
	return std::char_traits<char>::eof();
}

// FUNCTION: STARFLEETOP 0x0068eee0
void tHTMLLine::vfunction9( int a, int b, tString &c )
{
}

// MATCH-ONLY: spells out the compiler-generated deleting destructor.
// FUNCTION: STARFLEETOP 0x0068eef0
tHTMLLine *tHTMLLine::fn_0068eef0( unsigned char flags )
{
	this->tHTMLLine::~tHTMLLine();
	if ( flags & 1 )
		::operator delete( this );
	return this;
}

// MATCH-ONLY: makes VC6 emit overflow, which is inline as every other unit has it, out of line.
#pragma inline_depth( 0 )
struct fn_emit_0068eed0 : public std::basic_streambuf<char, std::char_traits<char> > { void use(); };
void fn_emit_0068eed0::use() { typedef std::basic_streambuf<char, std::char_traits<char> > iBase; this->iBase::overflow( 0 ); }
void fn_emit_0068eeb0( tHTMLLine *line ) { line->tHTMLLine::~tHTMLLine(); }
#pragma inline_depth()
