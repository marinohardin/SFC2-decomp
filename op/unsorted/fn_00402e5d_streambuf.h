//	fn_00402e5d_streambuf.h
//
//	MATCH-ONLY: the library's char stream buffer as an explicit specialization, for a unit built for
//	speed that calls its destructor (0x00402e5d) and sputc (0x00404ece). The game kept one copy of
//	each, built for size; the library's template would have the unit expand the first and emit a
//	larger copy of the second. fn_00404ece_Streambuf.h does the same for sputc alone. Include it
//	before any use of a stream.
#if !defined( fn_00402e5d_streambuf_h )
#define fn_00402e5d_streambuf_h

#include <streambuf>

namespace std
{
template<> class basic_streambuf<char, char_traits<char> >
{
public:
	typedef char char_type;
	typedef char_traits<char> traits_type;
	typedef char_traits<char>::int_type int_type;
	typedef char_traits<char>::pos_type pos_type;
	typedef char_traits<char>::off_type off_type;

#ifdef FN_00402E5D_STREAMBUF_INLINE_DESTRUCTOR	// MATCH-ONLY: for the unit whose 0x006fe620 expands it
	virtual ~basic_streambuf()
	{
	}
#else
	virtual ~basic_streambuf();
#endif

	int pubsync()
	{
		return sync();
	}
	int_type sbumpc()
	{
		return ( gptr() != 0 && gptr() < egptr() ? char_traits<char>::to_int_type( *_Gninc() ) : uflow() );
	}
	int_type sgetc();
	int_type snextc();
	int_type sputc( char _C );
	streamsize sgetn( char* _S, streamsize _N )
	{
		return xsgetn( _S, _N );
	}
	streamsize sputn( const char* _S, streamsize _N )
	{
		return xsputn( _S, _N );
	}
#ifdef FN_00402E5D_STREAMBUF_DECLARED_SEEK	// MATCH-ONLY: for unsorted/fn_0070C000.cpp, which defines it (0x0070ca80)
	pos_type pubseekoff( off_type _O, ios_base::seekdir _W, ios_base::openmode _M );
#else
	pos_type pubseekoff( off_type _O, ios_base::seekdir _W, ios_base::openmode _M )
	{
		return seekoff( _O, _W, _M );
	}
#endif
	pos_type pubseekpos( pos_type _P, ios_base::openmode _M )
	{
		return seekpos( _P, _M );
	}
	// The library's body of sputc, for the function that expands it (0x00710870).
	int_type fn_sputc_unused( char _C )
	{
		return ( pptr() != 0 && pptr() < epptr()
			? char_traits<char>::to_int_type( *_Pninc() = _C )
			: overflow( char_traits<char>::to_int_type( _C ) ) );
	}

protected:
#ifdef FN_00402E5D_STREAMBUF_INLINE_CONSTRUCTOR	// MATCH-ONLY: for the units whose functions expand it (0x006fe4f0, 0x0070cb90)
	basic_streambuf()
		: _Loc()
	{
		_Init();
	}
#else
	basic_streambuf();
#endif
	char* eback() const
	{
		return *_IGbeg;
	}
	char* pbase() const
	{
		return *_IPbeg;
	}
	char* gptr() const
	{
		return *_IGnext;
	}
	char* egptr() const
	{
		return *_IGnext + *_IGcnt;
	}
	char* _Gninc()
	{
		--*_IGcnt;
		return ( *_IGnext )++;
	}
	char* pptr() const
	{
		return *_IPnext;
	}
	char* epptr() const
	{
		return *_IPnext + *_IPcnt;
	}
	char* _Pninc()
	{
		--*_IPcnt;
		return ( *_IPnext )++;
	}
	char* _Gndec()
	{
		++*_IGcnt;
		return --*_IGnext;
	}
	void gbump( int _N )
	{
		*_IGcnt -= _N;
		*_IGnext += _N;
	}
	void pbump( int _N )
	{
		*_IPcnt -= _N;
		*_IPnext += _N;
	}
	void setg( char* _B, char* _N, char* _L )
	{
		*_IGbeg = _B, *_IGnext = _N, *_IGcnt = _L - _N;
	}
	void setp( char* _B, char* _L )
	{
		*_IPbeg = _B, *_IPnext = _B, *_IPcnt = _L - _B;
	}
	void setp( char* _B, char* _N, char* _L )
	{
		*_IPbeg = _B, *_IPnext = _N, *_IPcnt = _L - _N;
	}
	void _Init()
	{
		_IGbeg = &_Gfirst, _IPbeg = &_Pfirst;
		_IGnext = &_Gnext, _IPnext = &_Pnext;
		_IGcnt = &_Gcnt, _IPcnt = &_Pcnt;
		setp( 0, 0 ), setg( 0, 0, 0 );
	}
	virtual int_type overflow( int_type _C );
	virtual int_type pbackfail( int_type _C );
	virtual streamsize showmanyc();
	virtual int_type underflow();
	virtual int_type uflow();
	virtual streamsize xsgetn( char* _S, streamsize _N );
	virtual streamsize xsputn( const char* _S, streamsize _N );
	virtual pos_type seekoff( off_type _O, ios_base::seekdir _Way, ios_base::openmode _M );
	virtual pos_type seekpos( pos_type _P, ios_base::openmode _M );
	virtual basic_streambuf* setbuf( char* _S, streamsize _N );
	virtual int sync();
	virtual void imbue( const locale& _L );

private:
	char* _Gfirst;
	char* _Pfirst;
	char** _IGbeg;
	char** _IPbeg;
	char* _Gnext;
	char* _Pnext;
	char** _IGnext;
	char** _IPnext;
	int _Gcnt;
	int _Pcnt;
	int* _IGcnt;
	int* _IPcnt;
	locale _Loc;
};
}

#endif
