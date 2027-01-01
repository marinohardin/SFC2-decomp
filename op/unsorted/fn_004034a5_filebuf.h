//	fn_004034a5_filebuf.h
//
//	MATCH-ONLY: the library's char file buffer as an explicit specialization whose members are
//	declared only. The game kept one copy of each, built for size (0x004041d0 the constructor,
//	0x004034a5 the destructor, 0x00404230 open). A unit built for speed that calls the library's
//	template would emit larger copies under the same names. Include it before any use of a file stream.
#if !defined( fn_004034a5_filebuf_h )
#define fn_004034a5_filebuf_h

#include <fstream>

namespace std
{
template<> class basic_filebuf<char, char_traits<char> > : public basic_streambuf<char, char_traits<char> >
{
public:
	basic_filebuf( FILE* _F = 0 );
#ifdef FN_004034A5_FILEBUF_EXPANDED
	virtual ~basic_filebuf()
	{
		if( _Closef )
			close();
		delete _Str;
	}
#else
	virtual ~basic_filebuf();
#endif

	basic_filebuf* open( const char* _S, ios_base::openmode _M );

#ifdef FN_004034A5_FILEBUF_EXPANDED	// MATCH-ONLY: for the unit whose functions expand the constructor and the destructor
	enum _Initfl
	{
		_Newfl,
		_Openfl,
		_Closefl
	};
	bool is_open() const
	{
		return _File != 0;
	}
	basic_filebuf* close();

protected:
	virtual int_type overflow( int_type _C );
	virtual int_type pbackfail( int_type _C );
	virtual int_type underflow();
	virtual int_type uflow();
	virtual pos_type seekoff( off_type _O, ios_base::seekdir _Way, ios_base::openmode _M );
	virtual pos_type seekpos( pos_type _P, ios_base::openmode _M );
	virtual basic_streambuf<char, char_traits<char> >* setbuf( char* _S, streamsize _N );
	virtual int sync();
	void _Init( FILE* _Fp, _Initfl _Which );

private:
	void* _Pcvt;
	int _State0;
	int _State;
	string* _Str;
	bool _Closef;
	locale _Loc;
	FILE* _File;
#else
private:
	char field_38[0x1c];	// the library's own members, which no includer reads
#endif
};
}

#endif
