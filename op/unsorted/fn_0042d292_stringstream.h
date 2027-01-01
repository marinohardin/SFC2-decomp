//	fn_0042d292_stringstream.h
//
//	MATCH-ONLY: the library's char iostream, string buffer and string stream as explicit
//	specializations. The game kept one copy of the members declared only here, built for size
//	(0x004040a4 and 0x00402fa8 the iostream's constructor and destructor, 0x0040411e the buffer's
//	constructor, 0x0042d292 str). A unit built for speed that calls the library's templates would
//	emit larger copies under the same names. Include it after the headers that specialize the
//	stream buffer and the output stream, and before any use of a string stream.
#if !defined( fn_0042d292_stringstream_h )
#define fn_0042d292_stringstream_h

#include <istream>
#include <sstream>
#include "unsorted/fn_004041b2_Obj.h"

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
	explicit basic_stringbuf( ios_base::openmode _M = ios_base::in | ios_base::out );
#ifdef STRINGBUF_OUT_OF_LINE_DESTRUCTOR	// MATCH-ONLY: for a unit whose original calls it (0x00403a44)
	virtual ~basic_stringbuf();
#else
	virtual ~basic_stringbuf()
	{
		// The library's _Tidy, by the name it is claimed under.
		( (fn_004041b2_Obj*)this )->fn_004041b2();
	}
#endif

protected:
	virtual int_type overflow( int_type _C );
	virtual int_type pbackfail( int_type _C );
	virtual int_type underflow();
	virtual pos_type seekoff( off_type _O, ios_base::seekdir _Way, ios_base::openmode _M );
	virtual pos_type seekpos( pos_type _P, ios_base::openmode _M );

private:
	char field_38[0x14];	// the library's own members, which no includer reads
};

template<> class basic_stringstream<char, char_traits<char>, allocator<char> > : public basic_iostream<char, char_traits<char> >
{
public:
	explicit basic_stringstream( ios_base::openmode _M = ios_base::in | ios_base::out )
		: basic_iostream<char, char_traits<char> >( &_Sb ), _Sb( _M )
	{
	}
	virtual ~basic_stringstream()
	{
	}
	basic_string<char, char_traits<char>, allocator<char> > str() const;

private:
	basic_stringbuf<char, char_traits<char>, allocator<char> > _Sb;
};
}

#endif
