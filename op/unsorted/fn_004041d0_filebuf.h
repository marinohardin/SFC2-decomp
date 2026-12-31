//	fn_004041d0_filebuf.h
//
//	MATCH-ONLY: the library's char file buffer as an explicit specialization whose members are
//	declared only. The game kept one copy of each, built for size (0x004041d0 the constructor,
//	0x004034a5 the destructor, 0x00404230 open). A unit built for speed that calls the library's
//	template would emit larger copies under the same names. Include it before any use of a file stream.
#if !defined( fn_004041d0_filebuf_h )
#define fn_004041d0_filebuf_h

#include <fstream>

namespace std
{
template<> class basic_filebuf<char, char_traits<char> > : public basic_streambuf<char, char_traits<char> >
{
public:
	basic_filebuf( FILE* _F = 0 );
	virtual ~basic_filebuf();

	basic_filebuf* open( const char* _S, ios_base::openmode _M );

private:
	char field_38[0x1c];	// the library's own members, which no includer reads
};
}

#endif
