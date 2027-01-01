//	fn_0041a2f0_ostream.h
//
//	MATCH-ONLY: the library's char output stream as an explicit specialization whose members are
//	declared only. The game kept one copy of each, built for size (0x0041a1c9, 0x0041a2f0 and
//	0x0057a4ab the number writers, 0x00461164 the text writer). A unit built for speed that calls the library's
//	template would emit larger copies under the same names, and with them the sentry, num_put,
//	numpunct and string members they use. Include it before any other header that names a stream.
#if !defined( fn_0041a2f0_ostream_h )
#define fn_0041a2f0_ostream_h

#include <ios>

namespace std
{
template<> class basic_ostream<char, char_traits<char> > : virtual public basic_ios<char, char_traits<char> >
{
public:
	explicit basic_ostream( basic_streambuf<char, char_traits<char> >* _S, bool _Isstd = false, bool _Doinit = true );
#ifdef FN_0041A2F0_OSTREAM_INLINE_DESTRUCTOR	// MATCH-ONLY: for the unit whose 0x00710510 expands it
	virtual ~basic_ostream()
	{
	}
#else
	virtual ~basic_ostream();
#endif

	basic_ostream& operator<<( basic_ostream& ( __cdecl *_F )( basic_ostream& ) )
	{
		return ( *_F )( *this );
	}
	basic_ostream& operator<<( int _X );
	basic_ostream& operator<<( long _X );
	basic_ostream& operator<<( unsigned long _X );
#ifdef FN_0041A2F0_OSTREAM_POINTER	// MATCH-ONLY: for the unit that writes an address (0x005ca5da)
	basic_ostream& operator<<( const void* _X );
#endif
	basic_ostream& put( char _X );
#ifdef FN_0041A2F0_OSTREAM_INLINE_FLUSH	// MATCH-ONLY: for the unit whose 0x006fd380 expands it
#ifdef FN_0041A2F0_OSTREAM_TWO_FLUSHES	// MATCH-ONLY: for a unit that also calls it (0x0074db3a): the expanded one by a name of its own
	basic_ostream& flush();
	basic_ostream& ExpandedFlush()
#else
	basic_ostream& flush()
#endif
	{
		iostate _St = goodbit;
		if ( !fail() && rdbuf()->pubsync() == -1 )
			_St |= badbit;
		setstate( _St );
		return *this;
	}
#else
	basic_ostream& flush();
#endif
};

template<> ostream& operator<<( ostream& _O, const char* _X );
}

#endif
