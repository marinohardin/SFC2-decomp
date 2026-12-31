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

	virtual ~basic_streambuf();

	int pubsync()
	{
		return sync();
	}
	int_type sgetc();
	int_type snextc();
	int_type sputc( char _C );
	// The library's body of sputc, for the function that expands it (0x00710870).
	int_type fn_sputc_unused( char _C )
	{
		return ( pptr() != 0 && pptr() < epptr()
			? char_traits<char>::to_int_type( *_Pninc() = _C )
			: overflow( char_traits<char>::to_int_type( _C ) ) );
	}

protected:
	basic_streambuf();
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
