//	fn_0074db3a_stream.h: the library's char output stream, for the units built for speed that call put
//	and flush.
// Evidence:  library (STL)

#ifndef fn_0074db3a_stream_h
#define fn_0074db3a_stream_h 1

#include <ios>

// MATCH-ONLY: the class as an explicit specialization. The game kept one copy of each member, built
// for size; the library's class would have these units emit larger ones under the same names, even where
// the member is declared as a specialization. So the claimed members are declared only, and the others
// these units use have the library's bodies. Include it before any header that uses a stream. The input
// stream is in fn_005b6086_istream.h.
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
#ifdef OSTREAM_DECLARED_WRITE	// MATCH-ONLY: 0x0070c780 calls flush in opfx and expands it here
	void osfx()
	{
		if( flags() & unitbuf )
			fn_flush_unused();
	}
	_Myt& fn_flush_unused()
	{
		iostate _St = goodbit;
		if( !fail() && rdbuf()->pubsync() == -1 )
			_St |= badbit;
		setstate( _St );
		return *this;
	}
#else
	void osfx()
	{
		if( flags() & unitbuf )
			flush();
	}
#endif
	_Myt& put( char _X );	// 0x0041a403
#ifdef OSTREAM_DECLARED_WRITE	// MATCH-ONLY: for unsorted/fn_0070C000.cpp, which defines them (0x0070c780, 0x0070c8e0), and units that call write
	_Myt& write( const char* _S, streamsize _N );
#ifndef OSTREAM_SEEK
	_Myt& seekp( pos_type _P );
#endif
#else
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
#endif
	_Myt& flush();	// 0x0074db3a
#if defined( OSTREAM_SEEK ) || !defined( OSTREAM_DECLARED_WRITE )
	_Myt& seekp( pos_type _P )
	{
		if( !fail() )
			rdbuf()->pubseekpos( _P, out );
		return *this;
	}
#endif
#ifdef OSTREAM_SEEK	// MATCH-ONLY: the library's bodies, for the unit whose 0x0070c100 expands both
	_Myt& seekp( off_type _O, seekdir _W )
	{
		if( !fail() )
			rdbuf()->pubseekoff( _O, _W, out );
		return *this;
	}
	pos_type tellp()
	{
		if( !fail() )
			return rdbuf()->pubseekoff( 0, cur, out );
		else
			return pos_type( _BADOFF );
	}
#endif
};
}

#endif	// fn_0074db3a_stream_h
