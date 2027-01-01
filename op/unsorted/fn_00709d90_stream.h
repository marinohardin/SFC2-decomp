//	fn_00709d90_stream.h
//
//	MATCH-ONLY: the library's char string stream for a unit built for speed, as explicit specializations
//	whose larger members are declared only. The game kept one copy of each, built for size (0x0040411e,
//	0x0042d292); tFileDatabaseMgr::CopyDirectory (0x00709d90) calls them, and with the library's
//	templates in sight this unit would emit larger copies under the same names.
#if !defined( fn_00709d90_stream_h )
#define fn_00709d90_stream_h

#include <sstream>
#include <string>

namespace std
{
template<> class basic_iostream<char, char_traits<char> > : public basic_istream<char, char_traits<char> >, public basic_ostream<char, char_traits<char> >
{
public:
	explicit basic_iostream( basic_streambuf<char, char_traits<char> >* _S );
	virtual ~basic_iostream();
};

template<> class basic_stringbuf<char, char_traits<char>, allocator<char> > : public basic_streambuf<char, char_traits<char> >
{
public:
	explicit basic_stringbuf( ios_base::openmode _W = ios_base::in | ios_base::out );
	virtual ~basic_stringbuf();

private:
	char* _Pendsave;
	char* _Seekhigh;
	int _Alsize;
	int _Strmode;
	allocator<char> _Al;
};

template<> class basic_stringstream<char, char_traits<char>, allocator<char> > : public basic_iostream<char, char_traits<char> >
{
public:
	explicit basic_stringstream( openmode _W = in | out )
		: basic_iostream<char, char_traits<char> >( &_Sb ), _Sb( _W ) {}
	virtual ~basic_stringstream();
	basic_string<char, char_traits<char>, allocator<char> > str() const;

private:
	basic_stringbuf<char, char_traits<char>, allocator<char> > _Sb;
};

template<> ostream& operator<<( ostream& _O, const char* _X );	// called (0x00461164), never emitted here
}

// MATCH-ONLY: the string inserter as the original's library writes it (the out-of-line copy is
// 0x00404e8a), inlined in 0x00709d90; as in Switch/AsyncDataHandler.cpp, with the call of the string's
// operator[] (0x0070aba0). The compiler's own <string> is chosen unless the call is qualified.
inline std::ostream& operator<<( std::ostream& stream, const std::string& text )
{
	for( size_t i = 0; i < text.size(); ++i )
	{
		std::streambuf* buffer = stream.rdbuf();
#pragma inline_depth(0)
		const char& character = text[i];
#pragma inline_depth()
		if( buffer->sputc( character ) == EOF )
			break;
	}
	return stream;
}

// MATCH-ONLY: leaves no code. Its four calls in 0x00709d90 take the share of VC6's inline budget that
// the library's str() takes while its body is in sight (the function is exact with that body and no
// helper too), so that only the last stream's `vbase destructor' (0x00401fd2) is expanded, as in the
// original; with three calls a second one is.
inline int fn_00709d90_budget( const int* p )
{
	return p[0] + p[1] * p[2] + p[3] * p[4];
}

#endif
