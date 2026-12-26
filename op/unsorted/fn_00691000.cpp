// Unit:      unsorted/fn_00691000.cpp
// Functions: 0x006916f0 to 0x00691fd0, 7 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#define TUNIFONT_DTOR_OUT_OF_LINE	// MATCH-ONLY: see Tiger/tUniFont.h
#include "unsorted/fn_0066c570_owner.h"
#include "unsorted/tHtmlParser.h"
#include "unsorted/fn_00692720_vector.h"

// MATCH-ONLY: declared only, so that the call names the folded copy (0x00692790) as the symbol
// table does.
namespace std
{
template<> void _Construct( pair<const long, long> *_P, const pair<const long, long>& _V );
}

// HYPOTHESIS: unclaimed callee; the parameter and return widths are those its caller uses.
short fn_0068f990( unsigned short size );

// HYPOTHESIS: an element of the parser's vector at +0x94, an attribute that a tag replaced: which
// one it is (1 for the font size, 2 for the typeface) and its old value.
struct fn_006916f0_Entry
{
	fn_006916f0_Entry() { f_00 = 0; }

	unsigned char	f_00;
	union
	{
		unsigned char	f_size;
		int	f_value;
	};
};

// MATCH-ONLY: gives access to the vector's folded _Destroy (0x006dfe40) by the element type the
// symbol table knows it under.
struct fn_006916f0_destroy : public std::vector<tCoopThread*>
{
	void	destroy( void *first, void *last ) { _Destroy( (tCoopThread **)first, (tCoopThread **)last ); }
};

// MATCH-ONLY: the library vector's insert, written out so that the calls the original makes out of
// line name their targets.
struct fn_006916f0_vector : public fn_00692720_vector
{
	typedef entry	*iterator;

	iterator	begin() { return m_first; }
	iterator	end() { return m_last; }
	unsigned int	size() const { return m_first == 0 ? 0 : m_last - m_first; }
	static iterator	allocate( int n )
	{
		if ( n < 0 )
			n = 0;
		return (iterator)operator new( n * sizeof( entry ) );
	}
	static iterator	construct( iterator first, iterator last, iterator dest )
	{
		for ( ; first != last; ++dest, ++first )
			std::_Construct( (std::pair<const long, long> *)dest, *(const std::pair<const long, long> *)first );
		return dest;
	}
	void	insert( iterator p, unsigned int m, const entry &x )
	{
		if ( m_end - m_last < m )
		{
			unsigned int	n = size() + ( m < size() ? size() : m );
			iterator	s = allocate( n );
			iterator	q = construct( m_first, p, s );
			fn_00692760( q, m, x );
			fn_00692720( p, m_last, q + m );
			( (fn_006916f0_destroy *)this )->destroy( m_first, m_last );
			operator delete( m_first );
			m_end = s + n;
			m_last = s + size() + m;
			m_first = s;
		}
		else if ( m_last - p < m )
		{
			fn_00692720( p, m_last, p + m );
			fn_00692760( m_last, m - ( m_last - p ), x );
			std::fill( p, m_last, x );
			m_last += m;
		}
		else if ( 0 < m )
		{
			fn_00692720( m_last - m, m_last, m_last );
			std::copy_backward( p, m_last - m, m_last );
			std::fill( p, p + m, x );
			m_last += m;
		}
	}
	iterator	insert( iterator p, const entry &x )
	{
		unsigned int	o = p - begin();
		insert( p, 1, x );
		return begin() + o;
	}
	void	push_back( const entry &x ) { insert( end(), x ); }

	char	m_allocator;
	iterator	m_first;
	iterator	m_last;
	iterator	m_end;
};

// MATCH-ONLY: not a function of the original. As the unit's first function to expand the insert,
// 0x006916f0 gets a copy of its end after each branch; the same text after an earlier expansion
// shares one end, as the original does. HYPOTHESIS: there another parser function came first.
void fn_expand_006916f0( fn_006916f0_vector *v, const fn_00692720_vector::entry &x )
{
	v->push_back( x );
}

// Sets the font size, 1 to 7, and keeps the old one: b is 1 to add to it, -1 to subtract from it,
// and anything else to replace it.
// FUNCTION: STARFLEETOP 0x006916f0
void tHtmlParser::fn_006916f0( char size, int b )
{
	fn_006916f0_Entry	entry;
	short	old = fn_0068f990( ( (fn_0068fc50_Bits *)&f_80 )->f_b0 );

	if ( b == 1 )
	{
		int	n = old + (unsigned char)size;
		size = n > 7 ? 7 : n;
	}
	else if ( b == -1 )
	{
		int	n = old - (unsigned char)size;
		size = n < 1 ? 1 : n;
	}
	else
	{
		unsigned char	n = size;
		if ( n > 7 )
			n = 7;
		else if ( n < 1 )
			n = 1;
		size = n;
	}
	entry.f_size = old;
	entry.f_00 = 1;
	( (fn_006916f0_vector *)&f_94 )->push_back( (const fn_00692720_vector::entry &)entry );
	fn_0068fc80( size );
}

// Sets the typeface by its name and keeps the old value.
// HYPOTHESIS: 95.82%; the instructions are the original's, but from the vector's _Destroy call
// (0x00691a44) on, the scratch registers eax, ecx and edx are handed out in another order.
// FUNCTION: STARFLEETOP 0x00691940
void tHtmlParser::fn_00691940( const tString &name )
{
	fn_006916f0_Entry	entry;
	tUniFont	font( (eTypeface)1, (eFontStyle)1, (ePointSize)12 );
	int	value = ( (fn_0066c570_owner *)&font )->fn_0066c570( name ) << 8;
	int	old = f_80;

	entry.f_value = old;
	entry.f_00 = 2;
	( (fn_006916f0_vector *)&f_94 )->push_back( (const fn_00692720_vector::entry &)entry );
	fn_0068fc50( value );
}

// The font tag: reads one attribute, the size (a sign makes it relative), the typeface or the color.
// FUNCTION: STARFLEETOP 0x00691d80
void tHtmlParser::fn_00691d80()
{
	int	sign = 0;
	tString	value;
	tString	name;

	if ( !fn_0068f5c0( name ) )
		return;
	if ( name == "size" )
	{
		if ( fn_0068f660() )
		{
			if ( *f_08 == '+' || *f_08 == '-' )
			{
				sign = *f_08 == '+' ? 1 : -1;
				f_08++;
			}
			char	size = *f_08++ - '0';
			fn_006916f0( size, sign );
		}
	}
	else if ( name == "face" )
	{
		if ( fn_0068f660() )
		{
			fn_0068f6b0( value );
			fn_00691940( value );
		}
	}
	else if ( name == "color" )
		fn_00691b70( fn_0068fd00() );
	else
		fn_0068f480();
}

// The end of a font tag: puts back the attribute that the last entry kept.
// HYPOTHESIS: f_94 is a stack over a vector; the vector's own back() gives other bytes.
// FUNCTION: STARFLEETOP 0x00691ed0
void tHtmlParser::fn_00691ed0()
{
	typedef std::stack<fn_006916f0_Entry, std::vector<fn_006916f0_Entry> >	tEntries;

	if ( !( (tEntries *)&f_94 )->empty() )
	{
		fn_006916f0_Entry	entry = ( (tEntries *)&f_94 )->top();
		if ( entry.f_00 & 1 )
			fn_0068fc80( entry.f_size );
		if ( entry.f_00 & 2 )
			fn_0068fc50( entry.f_value );
		if ( entry.f_00 & 4 )
			fn_0068fcc0( entry.f_value );
		( (tEntries *)&f_94 )->pop();
		f_40->fn_0068e7b0( &f_80 );
	}
}

// FUNCTION: STARFLEETOP 0x00691f80
void tHtmlParser::fn_00691f80( unsigned short c )
{
	if ( !f_38 )
		return;
	if ( c == '\r' || c == '\n' )
		c = ' ';
	if ( c > 0x1f && ( c != ' ' || f_92 != ' ' ) )
	{
		f_40->fn_0068e910( c );
		f_92 = c;
	}
}

// Reads an align attribute's value: 1 for center, 2 for right, 0 for anything else.
// FUNCTION: STARFLEETOP 0x00691fd0
int tHtmlParser::fn_00691fd0()
{
	tString	value;

	if ( !fn_0068f660() )
		return 0;
	fn_0068f630( value );
	return value == "center" ? 1 : value == "right" ? 2 : 0;
}
