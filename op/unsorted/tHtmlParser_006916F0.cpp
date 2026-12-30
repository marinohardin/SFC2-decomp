// Unit:      unsorted/tHtmlParser_006916F0.cpp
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
// symbol table knows it under. A forwarding function would use up one more of the compiler's inline
// expansions, and the registers after the call then differ.
typedef std::vector<tCoopThread*>	fn_006916f0_threads;
struct fn_006916f0_destroy : public fn_006916f0_threads
{
	fn_006916f0_threads::_Destroy;
};

// MATCH-ONLY: the library vector's insert, written out so that the calls the original makes out of
// line name their targets. The last size() is spelled out: as a call the compiler leaves it out of
// line here, which the original does only in 0x00691b70.
struct fn_006916f0_vector : public fn_00692720_vector
{
	typedef entry	*iterator;

	iterator	begin() { return m_first; }
	iterator	end() { return m_last; }
	unsigned int	size() const { return m_first == 0 ? 0 : m_last - m_first; }
	iterator	construct( const entry *first, const entry *last, iterator dest )
	{
		for ( ; first != last; ++dest, ++first )
			( (std::allocator<std::pair<const long, long> > *)&m_allocator )->construct( (std::pair<const long, long> *)dest, *(const std::pair<const long, long> *)first );
		return dest;
	}
	void	insert( iterator p, unsigned int m, const entry &x )
	{
		if ( m_end - m_last < m )
		{
			unsigned int	n = size() + ( m < size() ? size() : m );
			iterator	s = m_allocator.allocate( n, (void *)0 );
			iterator	q = construct( m_first, p, s );
			fn_00692760( q, m, x );
			fn_00692720( p, m_last, q + m );
			( (fn_006916f0_destroy *)this )->_Destroy( (tCoopThread **)m_first, (tCoopThread **)m_last );
			m_allocator.deallocate( m_first, m_end - m_first );
			m_end = s + n;
			m_last = s + ( m_first == 0 ? 0 : m_last - m_first ) + m;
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

	std::allocator<entry>	m_allocator;
	iterator	m_first;
	iterator	m_last;
	iterator	m_end;
};

// MATCH-ONLY: declared only, so that the call names the folded copy (0x00692700) as the symbol
// table does.
namespace CryptoPP { class PolynomialMod2; }
namespace std
{
template<> class vector< CryptoPP::PolynomialMod2 >
{
public:
	unsigned int	size() const;
};
}

// MATCH-ONLY: the same insert as 0x00691b70 expands it, where the compiler left the last size()
// out of line.
struct fn_00691b70_vector : public fn_006916f0_vector
{
	void	insert( iterator p, unsigned int m, const entry &x )
	{
		if ( m_end - m_last < m )
		{
			unsigned int	n = size() + ( m < size() ? size() : m );
			iterator	s = m_allocator.allocate( n, (void *)0 );
			iterator	q = construct( m_first, p, s );
			fn_00692760( q, m, x );
			fn_00692720( p, m_last, q + m );
			( (fn_006916f0_destroy *)this )->_Destroy( (tCoopThread **)m_first, (tCoopThread **)m_last );
			m_allocator.deallocate( m_first, m_end - m_first );
			m_end = s + n;
			m_last = s + ( (std::vector<CryptoPP::PolynomialMod2> *)this )->size() + m;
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
	void	push( const entry &x ) { push_back( x ); }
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
	dc_SetFontSize( size );
}

// Sets the typeface by its name and keeps the old value.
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

// HYPOTHESIS: packs a color as the page's three setters do (0x0068fda0).
inline unsigned int fn_00691b70_Pack( unsigned char r, unsigned char g, unsigned char b )
{
	return 0x80000000 | r << 10 | g << 5 | b;
}

// Sets the text color and keeps the old one.
// FUNCTION: STARFLEETOP 0x00691b70
void tHtmlParser::fn_00691b70( int color )
{
	fn_006916f0_Entry	entry;
	unsigned int	value = fn_00691b70_Pack( (unsigned int)color >> 16, (unsigned int)color >> 8, color );
	fn_00690a60_Value	old = f_84;

	entry.f_value = old.f_00;
	entry.f_00 = 4;
	( (fn_00691b70_vector *)&f_94 )->push( (const fn_00692720_vector::entry &)entry );
	dc_SetTextColor( value );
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
		fn_00691b70( dc_ReadColorAttribute() );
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
			dc_SetFontSize( entry.f_size );
		if ( entry.f_00 & 2 )
			fn_0068fc50( entry.f_value );
		if ( entry.f_00 & 4 )
			dc_SetTextColor( entry.f_value );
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
