//	WONAPI__ArithmeticException.h: what the big integer's functions throw.
// Evidence:  rtti (original file unknown)

#ifndef WONAPI__ArithmeticException_h
#define WONAPI__ArithmeticException_h 1

#include <exception>
#include <string>

// MATCH-ONLY: the library header's npos, given its value before its first use in the units that throw:
// the original has the constant -1, and VC6 otherwise reads npos from memory. selectany keeps it the
// shared copy the template would give.
template<> __declspec( selectany ) const std::string::size_type std::string::npos = -1;

#ifdef XSTRING_OUT_OF_LINE_TIDY
// MATCH-ONLY: the library's default constructor, with the call of _Tidy( false ) that the original keeps
// where the header's _Tidy() is expanded.
inline std::basic_string<char, std::char_traits<char>, std::allocator<char> >::basic_string( const std::allocator<char>& _Al )
	: allocator( _Al )
{
	_Tidy( false );
}

// MATCH-ONLY: the library's destructor, with _Tidy( true ) written out: the original expands it here and
// calls _Tidy in other places.
inline std::basic_string<char, std::char_traits<char>, std::allocator<char> >::~basic_string()
{
	if( _Ptr == 0 )
		;
	else if( _Refcnt( _Ptr ) == 0 || _Refcnt( _Ptr ) == _FROZEN )
		allocator.deallocate( _Ptr - 1, _Res + 2 );
	else
		--_Refcnt( _Ptr );
	_Ptr = 0, _Len = 0, _Res = 0;
}
#endif

// MATCH-ONLY: the library's copy constructor with its assign written out: 0x006ebc80 expands it, and the
// constructor from a string below calls it (0x00403b49). _P and _M are plain variables, as assign's
// parameters are: as constants they change the registers of the expanded erase.
inline std::basic_string<char, std::char_traits<char>, std::allocator<char> >::basic_string( const std::basic_string<char, std::char_traits<char>, std::allocator<char> >& _X )
	: allocator( _X.allocator )
{
	size_type _P = 0;
	size_type _M = (size_type)-1;
	_Tidy();
	if ( _X.size() < _P )
		_Xran();
	size_type _N = _X.size() - _P;
	if ( _M < _N )
		_N = _M;
	if ( this == &_X )
		erase( (size_type)( _P + _N ) ), erase( 0, _P );
	else if ( 0 < _N && _N == _X.size() && _Refcnt( _X.c_str() ) < _FROZEN - 1
		&& allocator == _X.allocator )
	{
		_Tidy( true );
		_Ptr = (char*)_X.c_str();
		_Len = _X.size();
		_Res = _X.capacity();
		++_Refcnt( _Ptr );
	}
	else if ( _Grow( _N, true ) )
	{
		_Tr::copy( _Ptr, &_X.c_str()[_P], _N );
		_Eos( _N );
	}
}

// The exe's type information names the class and its base; slot 1 of its vftable (0x007bb00c) is
// exception's own.
// HYPOTHESIS: 0x1c bytes, from the object 0x006ec1c0 throws; the member's name; the constructor from
// a string is only seen expanded, at the throws.
namespace WONAPI { class ArithmeticException : public std::exception
{
public:
	// MATCH-ONLY: for 0x006ec1c0: the exe passes the literal -1 where this library header's
	// operator= passes npos.
	ArithmeticException( const std::string& description ) { m_0c.assign( description, 0, (size_t)-1 ); }

private:
	std::string m_0c;
}; }

#endif	// WONAPI__ArithmeticException_h
