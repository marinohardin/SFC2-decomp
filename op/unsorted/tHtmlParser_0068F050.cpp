// Unit:      unsorted/tHtmlParser_0068F050.cpp
// Functions: 0x0068f050 to 0x0068f990, 14 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <string.h>
#include <vector>
#include "unsorted/tDrawHTML.h"
#include "unsorted/tHtmlParser.h"
#include "unsorted/fn_0068e4e0.h"

// MATCH-ONLY: declared ahead of its use, so that the library's _Construct (0x0068f390) stays a call.
namespace std { template<> void _Construct( fn_0068ef40_Element* _P, const fn_0068ef40_Element& _V ); }

// The parser's vftable (0x007b88f0) as its slot 0 shows it: 0x00691f80, which takes one character.
// MATCH-ONLY: tHtmlParser declares that function without virtual, and its claim carries that symbol.
class c_007b88f0
{
public:
	virtual void	fn_vtbl_00( unsigned short c ) = 0;
};

// HYPOTHESIS: a named character below 0xc0 and its code.
struct g_00883768_Entry
{
	const char	*f_00;
	unsigned char	f_04;
};

extern g_00883768_Entry g_00883768[11];
// HYPOTHESIS: the names of the characters 0xc0 to 0xff, in order.
extern const char *g_008837c0[64];

// HYPOTHESIS: seven ascending sizes, one for each HTML font size.
extern short g_008838c2[7];

// The library's vector::insert( iterator, size_type, const T& ) for the parsed page's links.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit; _Destroy is written
// out, to call the element's destructor by the name it is claimed with (0x0068e4e0).
// FUNCTION: STARFLEETOP 0x0068f050
template<> void std::vector<fn_0068ef40_Element>::insert( iterator _P, size_type _M, const fn_0068ef40_Element &_X )
{
	if( _End - _Last < _M )
	{
		size_type _N = size() + ( _M < size() ? size() : _M );
		iterator _S = allocator.allocate( _N, (void *)0 );
		iterator _Q = _Ucopy( _First, _P, _S );
		_Ufill( _Q, _M, _X );
		_Ucopy( _P, _Last, _Q + _M );
		iterator _L = _Last;
		for( iterator _F = _First; _F != _L; ++_F )
			( (fn_0068e4e0 *)_F )->~fn_0068e4e0();
		allocator.deallocate( _First, _End - _First );
		_End = _S + _N;
		_Last = _S + size() + _M;
		_First = _S;
	}
	else if( _Last - _P < _M )
	{
		_Ucopy( _P, _Last, _P + _M );
		_Ufill( _Last, _M - ( _Last - _P ), _X );
		fill( _P, _Last, _X );
		_Last += _M;
	}
	else if( 0 < _M )
	{
		_Ucopy( _Last - _M, _Last, _Last );
		copy_backward( _P, _Last - _M, _Last );
		fill( _P, _P + _M, _X );
		_Last += _M;
	}
}

// MATCH-ONLY: never called; the specialization of 0x0068f050 is inline, and this makes VC6 emit it.
void fn_0068f050_use( std::vector<fn_0068ef40_Element> *v, const fn_0068ef40_Element &value )
{
	void (std::vector<fn_0068ef40_Element>::*insert)( fn_0068ef40_Element *, unsigned int, const fn_0068ef40_Element & ) = &std::vector<fn_0068ef40_Element>::insert;
	(v->*insert)( v->end(), 1, value );
}

// The library's _Construct for the element of the parsed page's links.
// FUNCTION: STARFLEETOP 0x0068f390
template<> void std::_Construct( fn_0068ef40_Element* _P, const fn_0068ef40_Element& _V )
{
	new ((void *)_P) fn_0068ef40_Element( _V );
}

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x0068f430
void fn_0068f430()
{
	atexit( fn_004bd431 );
}

// FUNCTION: STARFLEETOP 0x0068f440
void tHtmlParser::fn_0068f440()
{
	for ( ;; )
	{
		if ( *f_08 == '"' )
		{
			f_08++;
			fn_0068f730();
		}
		else if ( *f_08 == '>' )
		{
			f_08++;
			break;
		}
		else if ( !*f_08 )
			break;
		else
			f_08++;
	}
}

// HYPOTHESIS: skips an attribute's value: the equals sign, the value, quoted or not, and the spaces
// around them.
// FUNCTION: STARFLEETOP 0x0068f480
void tHtmlParser::fn_0068f480()
{
	while ( *f_08 && *f_08 <= ' ' )
		f_08++;
	if ( *f_08 == '=' )
	{
		f_08++;
		while ( *f_08 && *f_08 <= ' ' )
			f_08++;
		if ( *f_08 == '"' )
		{
			f_08++;
			fn_0068f730();
			while ( *f_08 && *f_08 <= ' ' )
				f_08++;
		}
		else
		{
			while ( *f_08 && *f_08 > ' ' && *f_08 != '>' )
				f_08++;
		}
	}
}

// FUNCTION: STARFLEETOP 0x0068f530
void tHtmlParser::fn_0068f530( tString &name )
{
	if ( name.mStrLen() )
		name = "";
	if ( *f_08 == '/' )
	{
		name += (iBasicStringElement)'/';
		f_08++;
	}
	for ( ;; )
	{
		iBasicStringElement	c = *f_08;

		if ( c >= 'A' && c <= 'Z' )
			c += 'a' - 'A';
		if ( c < 'a' || c > 'z' )
			break;
		f_08++;
		name += c;
	}
}

// FUNCTION: STARFLEETOP 0x0068f5c0
bool tHtmlParser::fn_0068f5c0( tString &name )
{
	if ( name.mStrLen() )
		name = "";
	while ( *f_08 && *f_08 <= ' ' )
		f_08++;
	if ( *f_08 && *f_08 != '>' )
	{
		fn_0068f530( name );
		return name.mStrLen() ? 1 : 0;
	}
	return false;
}

// FUNCTION: STARFLEETOP 0x0068f630
void tHtmlParser::fn_0068f630( tString &value )
{
	if ( *f_08 == '"' )
		fn_0068f6b0( value );
	else
		fn_0068f530( value );
}

// FUNCTION: STARFLEETOP 0x0068f660
bool tHtmlParser::fn_0068f660()
{
	while ( *f_08 && *f_08 <= ' ' )
		f_08++;
	if ( *f_08 != '=' )
		return false;
	f_08++;
	while ( *f_08 && *f_08 <= ' ' )
		f_08++;
	return true;
}

// FUNCTION: STARFLEETOP 0x0068f6b0
void tHtmlParser::fn_0068f6b0( tString &name )
{
	while ( *f_08 && *f_08 != '>' && *f_08 != '"' )
		f_08++;
	if ( *f_08 == '"' )
	{
		f_08++;
		while ( *f_08 && *f_08 != '>' && *f_08 != '"' )
		{
			name += *f_08;
			f_08++;
		}
		if ( *f_08 == '"' )
			f_08++;
	}
}

// HYPOTHESIS: skips a quoted value, from after the opening quote, and its closing quote.
// FUNCTION: STARFLEETOP 0x0068f730
void tHtmlParser::fn_0068f730()
{
	while ( *f_08 && *f_08 != '"' )
		f_08++;
	if ( *f_08 )
		f_08++;
}

// HYPOTHESIS: reads a character reference, from its ampersand: a number, or a name from the two
// tables. One that is not known, too long or not closed gives the ampersand itself.
// FUNCTION: STARFLEETOP 0x0068f760
void tHtmlParser::fn_0068f760()
{
	char	name[24];
	char	*out = name;
	int	room = 18;
	unsigned short	*in = f_08 + 1;

	for ( ;; )
	{
		int	c = *in++;

		if ( c == ';' )
		{
			*out = 0;
			if ( name[0] == '#' )
			{
				tString	number( name + 1 );
				int	value = number.mGetInt32s();

				( (c_007b88f0 *)this )->fn_vtbl_00( value );
				f_08 = in;
				return;
			}

			int	i;
			g_00883768_Entry	*entry = g_00883768;

			for ( i = 0; i < 11; i++, entry++ )
			{
				if ( !strcmp( name, entry->f_00 ) )
				{
					( (c_007b88f0 *)this )->fn_vtbl_00( entry->f_04 );
					f_08 = in;
					return;
				}
			}

			const char	**high = g_008837c0;

			for ( i = 0xc0; i < 0x100; i++, high++ )
			{
				if ( !strcmp( name, *high ) )
					break;
			}
			if ( i > 0xff )
			{
				( (c_007b88f0 *)this )->fn_vtbl_00( *f_08++ );
				return;
			}
			( (c_007b88f0 *)this )->fn_vtbl_00( i );
			f_08 = in;
			return;
		}
		if ( !c || c == '<' || !room )
		{
			( (c_007b88f0 *)this )->fn_vtbl_00( *f_08++ );
			return;
		}
		*out++ = c;
		room--;
	}
}

// HYPOTHESIS: the value of a colour written in hexadecimal, with or without its number sign.
// FUNCTION: STARFLEETOP 0x0068f940
int fn_0068f940( char *text )
{
	int	value = 0;
	int	c;

	if ( *text == '#' )
		text++;
	while ( (c = *text++) != 0 )
	{
		int	digit;

		if ( c >= '0' && c <= '9' )
			digit = c - '0';
		else
			digit = c - ( 'A' - 10 );
		value = value * 16 + digit;
	}
	return value;
}

// HYPOTHESIS: the size for an HTML font size, 1 to 7.
// FUNCTION: STARFLEETOP 0x0068f980
unsigned short fn_0068f980( unsigned short c )
{
	return g_008838c2[(short)c - 1];
}

// HYPOTHESIS: the HTML font size, 1 to 7, that holds a size.
// FUNCTION: STARFLEETOP 0x0068f990
short fn_0068f990( short size )
{
	for ( int i = 1; i < 8; i++ )
	{
		if ( size <= g_008838c2[i - 1] )
			return i;
	}
	return 7;
}
