//	fn_005b6086_istream.h: the library's char input stream, for the units built for speed that call read.
// Evidence:  library (STL)

#ifndef fn_005b6086_istream_h
#define fn_005b6086_istream_h 1

#include <ios>
#include <xlocale>
#include "unsorted/fn_0074db3a_stream.h"

// MATCH-ONLY: the class as an explicit specialization, for the reason fn_0074db3a_stream.h gives: read is
// declared only, and the other members these units use have the library's bodies.
namespace std
{
template<> class basic_istream<char, char_traits<char> > : virtual public basic_ios<char, char_traits<char> >
{
public:
	typedef basic_istream<char, char_traits<char> > _Myt;
	typedef ctype<char> _Ctype;
	explicit basic_istream( basic_streambuf<char, char_traits<char> >* _S, bool _Isstd = false );
	virtual ~basic_istream()
	{
	}
	class sentry;
	bool ipfx( bool _Noskip = false );
	int_type get();
	_Myt& read( char* _S, streamsize _N );	// 0x005b6086
#ifdef ISTREAM_SEEK	// MATCH-ONLY: the library's bodies, for the unit whose 0x0070ac90 expands both
	pos_type tellg()
	{
		if( !fail() )
			return rdbuf()->pubseekoff( 0, cur, in );
		else
			return pos_type( _BADOFF );
	}
	_Myt& seekg( off_type _O, seekdir _W )
	{
		if( !fail() )
			rdbuf()->pubseekoff( _O, _W, in );
		return *this;
	}
#endif
private:
	streamsize _Chcount;
};

// Outside the class, so that tools/manifest.py does not read this sentry and the output stream's as one.
class basic_istream<char, char_traits<char> >::sentry
{
public:
	explicit sentry( _Myt& _Is, bool _Noskip = false )
		: _Ok( _Is.ipfx( _Noskip ) )
	{
	}
	operator bool() const
	{
		return _Ok;
	}
private:
	bool _Ok;
};

inline bool basic_istream<char, char_traits<char> >::ipfx( bool _Noskip )
{
	if( good() )
	{
		if( tie() != 0 )
			tie()->flush();
		if( !_Noskip && flags() & skipws )
		{
			const _Ctype& _Fac = _USE( getloc(), _Ctype );
			_TRY_BEGIN
			int_type _C = rdbuf()->sgetc();
			while( !char_traits<char>::eq_int_type( char_traits<char>::eof(), _C )
				&& _Fac.is( _Ctype::space, char_traits<char>::to_char_type( _C ) ) )
				_C = rdbuf()->snextc();
			_CATCH_ALL
				setstate( badbit, true );
			_CATCH_END
		}
		if( good() )
			return true;
	}
	setstate( failbit );
	return false;
}

// FUNCTION: STARFLEETOP 0x0070e110
inline basic_istream<char, char_traits<char> >::int_type basic_istream<char, char_traits<char> >::get()
{
	int_type _C;
	iostate _St = goodbit;
	_Chcount = 0;
	const sentry _Ok( *this, true );
	if( !_Ok )
		_C = char_traits<char>::eof();
	else
	{
		_TRY_BEGIN
		_C = rdbuf()->sbumpc();
		if( char_traits<char>::eq_int_type( char_traits<char>::eof(), _C ) )
			_St |= eofbit | failbit;
		else
			++_Chcount;
		_CATCH_ALL
			setstate( badbit, true );
		_CATCH_END
	}
	setstate( _St );
	return _C;
}
}

#endif	// fn_005b6086_istream_h
