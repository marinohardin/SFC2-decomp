// Unit:      unsorted/fn_006EA000.cpp
// Functions: 0x006ea9e0 to 0x006eaf60, 14 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   network-release (harness/units.json)

#include <string.h>
#include <new>
#include "unsorted/fn_005da180_string.h"

unsigned char* fn_006dcf50( unsigned char* to, const unsigned char* from, unsigned int count );
unsigned char* fn_006f2360( unsigned char* to, unsigned int count, const unsigned char& value );

// HYPOTHESIS: the library's string of unsigned char, whose _Grow is claimed at 0x005da180 under
// basic_string<char>; a reduced stand-in with the members used here. fn_006dbde0 is its assign,
// fn_006dbff0 its _Eos, fn_006dc010 its _Freeze, fn_006f21b0 its assign of a repeated character and
// fn_006f2290 its append of one.
class fn_006eaa30_string
{
public:
	typedef std::allocator<unsigned char> _A;

	fn_006eaa30_string( unsigned int _N, unsigned char _C, const _A& _Al = _A() ) : allocator( _Al )
	{
		_Tidy(), fn_006f21b0( _N, _C );
	}
	fn_006eaa30_string( const fn_006eaa30_string& _X ) : allocator( _X.allocator )
	{
		_Tidy(), fn_006dbde0( _X, 0, (unsigned int)-1 );
	}
	// MATCH-ONLY: the library's _Tidy( true ), stepping back to the count byte in each branch: the
	// original has one such step before its test.
	~fn_006eaa30_string()
	{
		unsigned char* _P = _Ptr;
		if ( _P != 0 )
		{
			if ( _P[-1] != 0 )
			{
				--_P;
				--*_P;
			}
			else
			{
				--_P;
				allocator.deallocate( _P, _Res + 2 );
			}
		}
	}

	fn_006eaa30_string& fn_006dbde0( const fn_006eaa30_string& _X, unsigned int _P, unsigned int _M );
	void fn_006dbff0( unsigned int _N );
	void fn_006dc010();
	fn_006eaa30_string& fn_006f21b0( unsigned int _N, unsigned char _C );
	fn_006eaa30_string& fn_006f2290( unsigned int _M, unsigned char _C );

	// MATCH-ONLY: the library's append with its body, for the one call the original expands.
	fn_006eaa30_string& append( unsigned int _M, unsigned char _C )
	{
		if ( (unsigned int)-1 - _Len <= _M )
			std::_Xlen();
		unsigned int _N;
		if ( 0 < _M && _Grow( _N = _Len + _M ) )
		{
			fn_006f2360( _Ptr + _Len, _M, _C );
			fn_006dbff0( _N );
		}
		return ( *this );
	}
	fn_006eaa30_string& erase( unsigned int _P0 = 0, unsigned int _M = (unsigned int)-1 )
	{
		if ( _Len - _P0 < _M )
			_M = _Len - _P0;
		if ( 0 < _M )
		{
			fn_006dc010();
			fn_006dcf50( _Ptr + _P0, _Ptr + _P0 + _M, _Len - _P0 - _M );
			unsigned int _N = _Len - _M;
			if ( _Grow( _N ) )
				_Ptr[_Len = _N] = 0;
		}
		return ( *this );
	}
	void reserve( unsigned int _N )
	{
		if ( _Res < _N )
			_Grow( _N );
	}
	unsigned int size() const { return ( _Len ); }
	unsigned char* begin()
	{
		_Freeze();
		return ( _Ptr );
	}
	unsigned char* end()
	{
		_Freeze();
		return ( _Ptr == 0 ? 0 : _Ptr + _Len );
	}
	unsigned char& operator[]( unsigned int _P0 )
	{
		if ( _Len < _P0 || _Ptr == 0 )
			return ( (unsigned char&)*_Nullstr() );
		_Freeze();
		return ( _Ptr[_P0] );
	}
	const unsigned char& operator[]( unsigned int _P0 ) const
	{
		if ( _Ptr == 0 )
			return ( *_Nullstr() );
		else
			return ( _Ptr[_P0] );
	}
	// MATCH-ONLY: whether operator[] gives a character with its top bit set; the original tests none
	// where the string has no such character.
	bool top_bit( unsigned int _P0 )
	{
		unsigned char* _P;
		bool _Found = false;
		if ( !( _Len < _P0 || _Ptr == 0 ) )
		{
			_Freeze();
			_P = _Ptr + _P0;
			_Found = true;
		}
		return ( _Found && (signed char)*_P < 0 );
	}

private:
	static const unsigned char* _Nullstr()
	{
		static const unsigned char _C = 0;
		return ( &_C );
	}
	bool _Grow( unsigned int _N, bool _Trim = false )
	{
		return ( ( (std::basic_string<char, std::char_traits<char>, std::allocator<char> >*)this )->fn_005da180( _N, _Trim ) );
	}
	void _Freeze()
	{
		if ( _Ptr != 0 && _Refcnt( _Ptr ) != 0 )
			_Grow( _Len );
		if ( _Ptr != 0 )
			_Refcnt( _Ptr ) = 0;
	}
	unsigned char& _Refcnt( const unsigned char* _U )
	{
		return ( ( (unsigned char*)_U )[-1] );
	}
	void _Tidy()
	{
		_Ptr = 0, _Len = 0, _Res = 0;
	}

	_A allocator;
	unsigned char* _Ptr;
	unsigned int _Len;
	unsigned int _Res;
};

// HYPOTHESIS: a source of bytes, which fills the string it is given; its class is not known.
class fn_006f1d30_object
{
public:
	void dc_FillWithDigestBytes( fn_006eaa30_string& bytes );
};

#include "unsorted/fn_006eaa00_object.h"
#include "unsorted/WONAPI__BigInteger.h"

int fn_006eaa00( const fn_006eaa00_object* number );

// The number of bytes that hold the bits in use.
// FUNCTION: STARFLEETOP 0x006ea9e0
int WONAPI::BigInteger::fn_006ea9e0() const
{
	return ( fn_006eaa00( (const fn_006eaa00_object*)this ) + 7 ) / 8;
}

// The number of bits in use.
// FUNCTION: STARFLEETOP 0x006eaa00
int fn_006eaa00( const fn_006eaa00_object* number )
{
	int count = number->m_1a;
	if( count == 0 )
		return 0;
	int bits = count * 32 - 32;
	unsigned long top = number->m_14[count - 1];
	while( top != 0 )
	{
		top >>= 1;
		bits++;
	}
	return bits;
}

// As many bytes as hold the bits asked for, with the bits above them cleared in the first.
// FUNCTION: STARFLEETOP 0x006eaa30
fn_006eaa30_string fn_006eaa30( int bits, fn_006f1d30_object* source )
{
	int count = ( bits + 7 ) / 8;
	fn_006eaa30_string bytes( count, 0 );
	if( count > 0 )
	{
		source->dc_FillWithDigestBytes( bytes );
		int extra = count * 8 - bits;
		bytes[0] &= ( 1 << ( 8 - extra ) ) - 1;
	}
	return bytes;
}

// FUNCTION: STARFLEETOP 0x006eab50
bool fn_006eab50( const fn_006eaa00_object* number, int bit )
{
	int shift = bit % 32;
	bit /= 32;
	if( bit < number->m_1a && ( number->m_14[bit] & ( 1 << shift ) ) )
		return true;
	return false;
}

// FUNCTION: STARFLEETOP 0x006eaba0
void fn_006eaba0( fn_006eaa00_object* number, int bit )
{
	int shift = bit % 32;
	bit /= 32;
	if( bit < number->m_1a )
		number->m_14[bit] |= 1 << shift;
}

// Copies words; the ranges may only be the same one.
// FUNCTION: STARFLEETOP 0x006eabe0
void fn_006eabe0( unsigned long* to, const unsigned long* from, unsigned int count )
{
	if( to != from )
		memcpy( to, from, count * 4 );
	else
		memmove( to, from, count * 4 );
}

// Gives the number room for `size` words, its own four where they are enough, clears them unless
// `from` is already there, and copies in the `used` words of `from`.
// FUNCTION: STARFLEETOP 0x006eac10
void fn_006eaa00_object::fn_006eac10( int size, const unsigned long* from, int used )
{
	unsigned long* old = m_14;
	if( size > 4 )
		m_14 = new unsigned long[size];
	else
		m_14 = m_04;
	if( from != m_14 )
		memset( m_14, 0, size * 4 );
	m_18 = size;
	m_1a = used;
	if( from && from != m_14 )
		memcpy( m_14, from, used * 4 );
	if( old != m_04 )
		delete[] old;
}

// FUNCTION: STARFLEETOP 0x006eac90
void fn_006eaa00_object::fn_006eac90()
{
	m_14 = 0;
	fn_006eac10( 4, 0, 0 );
	m_1c = 0;
}

// FUNCTION: STARFLEETOP 0x006eacd0
// FUNCTION: STARFLEETOP 0x006eacb0
WONAPI::BigInteger::~BigInteger()
{
	if( field_14 != (unsigned int*)field_4 )
		delete[] field_14;
}

// FUNCTION: STARFLEETOP 0x006eacf0
void fn_006eacf0( fn_006eaa00_object* to, const fn_006eaa00_object* from )
{
	if( to != from )
	{
		to->fn_006eac10( from->m_18, from->m_14, from->m_1a );
		to->m_1c = from->m_1c;
	}
}

// Makes room for more than `size` words, keeping the number where `keep` is set.
// FUNCTION: STARFLEETOP 0x006ead20
void fn_006ead20( fn_006eaa00_object* number, int size, bool keep )
{
	if( size > number->m_18 )
	{
		size += 0x10;
		if( keep )
			number->fn_006eac10( size, number->m_14, number->m_1a );
		else
			number->fn_006eac10( size, 0, 0 );
	}
}

// MATCH-ONLY: the library's std::reverse, iter_swap and all; <algorithm> would bring in its own traits.
inline void fn_006ead60_swap( unsigned char* _X, unsigned char* _Y )
{
	unsigned char _Tmp = *_X;
	*_X = *_Y, *_Y = _Tmp;
}

inline void fn_006ead60_reverse_random( unsigned char* _F, unsigned char* _L )
{
	for ( ; _F < _L; ++_F )
		fn_006ead60_swap( _F, --_L );
}

inline void fn_006ead60_reverse( unsigned char* _F, unsigned char* _L )
{
	fn_006ead60_reverse_random( _F, _L );
}

// Writes the number's bytes, the highest first, and returns how many hold its bits.
// FUNCTION: STARFLEETOP 0x006ead60
int fn_006eaa00_object::fn_006ead60( fn_006eaa30_string& bytes ) const
{
	int count = ( fn_006eaa00( this ) + 7 ) / 8;
	bytes.erase();
	bytes.reserve( count + 1 );
	int word = 0;
	int shift = 0;
	if( count == 0 )
		bytes.fn_006f2290( 1, 0 );
	for( int i = 0; i < count; i++ )
	{
		unsigned long value = ( m_14[word] >> shift ) & 0xff;
		shift += 8;
		if( shift >= 32 )
		{
			shift -= 32;
			word++;
			if( shift > 0 )
				value |= ( m_14[word] << ( 8 - shift ) ) & 0xff;
		}
		bytes.fn_006f2290( 1, (unsigned char)value );
	}
	if( !m_1c && bytes.top_bit( bytes.size() - 1 ) )
		bytes.append( 1, 0 );
	fn_006ead60_reverse( bytes.begin(), bytes.end() );
	return count;
}

// Reads the number from its bytes, the highest first, and drops the empty words at its top.
// HYPOTHESIS: the original adds the offset and the pointer in the other order in the address of the
// two plain stores to m_14[word]; everything else is the same.
// FUNCTION: STARFLEETOP 0x006eaf60
void fn_006eaa00_object::fn_006eaf60( const fn_006eaa30_string& bytes )
{
	m_1c = 0;
	int words = ( bytes.size() * 8 + 31 ) / 32;
	fn_006ead20( this, words, false );
	m_1a = words;
	m_14[0] = 0;
	int shift = 0;
	int word = 0;
	for( int i = bytes.size() - 1; i >= 0; i-- )
	{
		unsigned long value = bytes[i];
		m_14[word] |= value << shift;
		shift += 8;
		if( shift >= 32 && i > 0 )
		{
			word++;
			shift -= 32;
			m_14[word] = 0;
			if( shift > 0 )
				m_14[word] = value >> ( 8 - shift );
		}
	}
	while( m_1a > 0 && m_14[m_1a - 1] == 0 )
		m_1a--;
}
