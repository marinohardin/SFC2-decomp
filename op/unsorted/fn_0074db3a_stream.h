//	fn_0074db3a_stream.h: the library's char streams, for the units built for speed that call read, put
//	and flush.
// Evidence:  library (STL)

#ifndef fn_0074db3a_stream_h
#define fn_0074db3a_stream_h 1

#include <ios>
#include <xlocale>

// MATCH-ONLY: the two classes as explicit specializations. The game kept one copy of each member, built
// for size; the library's class would have these units emit larger ones under the same names, even where
// the member is declared as a specialization. So the claimed members are declared only, and the others
// these units use have the library's bodies. Include it before any header that uses a stream.
namespace std
{
template<> class basic_ostream<char, char_traits<char> > : virtual public basic_ios<char, char_traits<char> >
{
public:
	typedef basic_ostream<char, char_traits<char> > _Myt;
	explicit basic_ostream( basic_streambuf<char, char_traits<char> >* _S, bool _Isstd = false, bool _Doinit = true );
	virtual ~basic_ostream()
	{
	}
	class sentry
	{
	public:
		explicit sentry( _Myt& _Os )
			: _Ok( _Os.opfx() ), _Ostr( _Os )
		{
		}
		~sentry()
		{
			if( !uncaught_exception() )
				_Ostr.osfx();
		}
		operator bool() const
		{
			return _Ok;
		}
	private:
		bool _Ok;
		_Myt& _Ostr;
	};
	bool opfx()
	{
		if( good() && tie() != 0 )
			tie()->flush();
		return good();
	}
	void osfx()
	{
		if( flags() & unitbuf )
			flush();
	}
	_Myt& put( char _X );	// 0x0041a403
	_Myt& write( const char* _S, streamsize _N )
	{
		iostate _St = goodbit;
		const sentry _Ok( *this );
		if( !_Ok )
			_St |= badbit;
		else
		{
			_TRY_BEGIN
			if( rdbuf()->sputn( _S, _N ) != _N )
				_St |= badbit;
			_CATCH_ALL
				setstate( badbit, true );
			_CATCH_END
		}
		setstate( _St );
		return *this;
	}
	_Myt& flush();	// 0x0074db3a
	_Myt& seekp( pos_type _P )
	{
		if( !fail() )
			rdbuf()->pubseekpos( _P, out );
		return *this;
	}
};

template<> class basic_istream<char, char_traits<char> > : virtual public basic_ios<char, char_traits<char> >
{
public:
	typedef basic_istream<char, char_traits<char> > _Myt;
	typedef ctype<char> _Ctype;
	explicit basic_istream( basic_streambuf<char, char_traits<char> >* _S, bool _Isstd = false );
	virtual ~basic_istream()
	{
	}
	class sentry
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
	bool ipfx( bool _Noskip = false )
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
	int_type get()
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
	_Myt& read( char* _S, streamsize _N );	// 0x005b6086
private:
	streamsize _Chcount;
};
}

#endif	// fn_0074db3a_stream_h
