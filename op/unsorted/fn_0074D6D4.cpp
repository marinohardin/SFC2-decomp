// Unit:      unsorted/fn_0074D6D4.cpp
// Functions: 0x0074d6d4 to 0x0074deb8, 42 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include <fstream>
#include <iostream>
#include <istream>
#include <new>
#include <ostream>
#include <stdio.h>
#include "unsorted/fn_00404184_Locale.h"
#include "unsorted/fn_00404b1c_Streambuf.h"
#include "unsorted/fn_0074e000_filebuf.h"	// MATCH-ONLY: the wide file buffer's members, for this unit's copies of them

// The library's members, defined here and in unsorted/fn_0074E000.cpp.
template<> std::basic_filebuf<wchar_t, std::char_traits<wchar_t> >::basic_filebuf( FILE* file );
template<> std::wstreambuf::int_type std::wstreambuf::uflow();
template<> inline std::wstreambuf::pos_type std::wstreambuf::seekoff( off_type, std::ios_base::seekdir, std::ios_base::openmode );
template<> inline std::wstreambuf::pos_type std::wstreambuf::seekpos( pos_type, std::ios_base::openmode );
template<> std::wstreambuf::int_type std::wstreambuf::overflow( int_type );
template<> std::wstreambuf::int_type std::wstreambuf::underflow();
template<> void std::wstreambuf::gbump( int amount );
template<> void std::wstreambuf::pbump( int amount );
template<> wchar_t* std::wstreambuf::_Pninc();
template<> std::streamsize std::wstreambuf::xsgetn( wchar_t* text, std::streamsize count );
template<> std::streamsize std::wstreambuf::xsputn( const wchar_t* text, std::streamsize count );
template<> std::wfilebuf::int_type std::wfilebuf::overflow( int_type value );
template<> std::wfilebuf::~wfilebuf();
template<> std::wfilebuf* std::wfilebuf::close();
template<> unsigned short* std::basic_streambuf<unsigned short, std::char_traits<unsigned short> >::_Gninc();	// 0x0074e469
template<> inline void std::wfilebuf::_Init( FILE* file, std::wfilebuf::_Initfl which );

unsigned short fn_0075a86e( unsigned short ch, FILE* stream );

extern std::wfilebuf g_00c80650;
extern std::wfilebuf g_00c805f8;
extern std::wfilebuf g_00c806e0;

#include <stdlib.h>

void fn_004bd431();

// HYPOTHESIS: registers the empty destructor at 0x004bd431 for a global not identified.
// FUNCTION: STARFLEETOP 0x0074d6d4
void fn_0074d6d4()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: registers the empty destructor at 0x004bd431 for a global not identified.
// FUNCTION: STARFLEETOP 0x0074d6e0
void fn_0074d6e0()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: the object that sets up the narrow standard streams; its name is not known.
// FUNCTION: STARFLEETOP 0x0074d700
// FUNCTION: STARFLEETOP 0x0074d6f6
std::ios_base::Init g_00c80579;

// HYPOTHESIS: the object that sets up the wide standard streams; its name is not known.
// FUNCTION: STARFLEETOP 0x0074d72a
// FUNCTION: STARFLEETOP 0x0074d720
std::_Winit g_00c80578;

// HYPOTHESIS: the wide standard stream objects, built uninitialized and set up later by _Winit.
// FUNCTION: STARFLEETOP 0x0074d757
// FUNCTION: STARFLEETOP 0x0074d74a
std::wfilebuf g_00c80650 = std::_Noinit;

// FUNCTION: STARFLEETOP 0x0074d784
// FUNCTION: STARFLEETOP 0x0074d777
std::wfilebuf g_00c805f8 = std::_Noinit;

// FUNCTION: STARFLEETOP 0x0074d7b1
// FUNCTION: STARFLEETOP 0x0074d7a4
std::wfilebuf g_00c806e0 = std::_Noinit;

// FUNCTION: STARFLEETOP 0x0074d7e0
// FUNCTION: STARFLEETOP 0x0074d7d1
std::wistream std::wcin = std::_Noinit;

// FUNCTION: STARFLEETOP 0x0074d7f6 ??_D?$basic_istream@GU?$char_traits@G@std@@@std@@QAEXXZ

// FUNCTION: STARFLEETOP 0x0074d824
// FUNCTION: STARFLEETOP 0x0074d815
std::wostream std::wcout = std::_Noinit;

// FUNCTION: STARFLEETOP 0x0074d83a ??_D?$basic_ostream@GU?$char_traits@G@std@@@std@@QAEXXZ

// FUNCTION: STARFLEETOP 0x0074d868
// FUNCTION: STARFLEETOP 0x0074d859
std::wostream std::wcerr = std::_Noinit;

// FUNCTION: STARFLEETOP 0x0074d897
// FUNCTION: STARFLEETOP 0x0074d888
std::wostream std::wclog = std::_Noinit;

// FUNCTION: STARFLEETOP 0x0074d8ad
std::_Winit::_Winit()
{
	bool first;
	{
		std::_Lockit lock;
		if ( _Init_cnt >= 0 )
		{
			++_Init_cnt;
			first = false;
		}
		else
		{
			_Init_cnt = 1;
			first = true;
		}
	}
	if ( first )
	{
		new ( &g_00c80650 ) std::wfilebuf( stdin );
		new ( &g_00c805f8 ) std::wfilebuf( stdout );
		new ( &g_00c806e0 ) std::wfilebuf( stderr );
		new ( &std::wcin ) std::wistream( &g_00c80650, true );
		new ( &std::wcout ) std::wostream( &g_00c805f8, true );
		std::wcin.tie( &std::wcout );
		new ( &std::wcerr ) std::wostream( &g_00c806e0, true );
		std::wcerr.tie( &std::wcout );
		std::wcerr.setf( std::ios_base::unitbuf );
		new ( &std::wclog ) std::wostream( &g_00c806e0, true );
		std::wclog.tie( &std::wcout );
	}
}

// FUNCTION: STARFLEETOP 0x0074da2e
std::_Winit::~_Winit()
{
	bool last;
	{
		std::_Lockit lock;
		last = --_Init_cnt == 0;
	}
	if ( last )
	{
		// MATCH-ONLY: flush (0x0074db3a) is one body for the two kinds of stream; the evidence has it as
		// the narrow one's, which std::ios_base::Init's destructor uses.
		( (std::ostream&)std::wcout ).flush();
		( (std::ostream&)std::wcerr ).flush();
		( (std::ostream&)std::wclog ).flush();
	}
}

// FUNCTION: STARFLEETOP 0x0074da71
template<> std::basic_ostream<wchar_t, std::char_traits<wchar_t> >::basic_ostream(
	std::wstreambuf* buffer, bool standard, bool initialize )
{
	if ( initialize )
		init( buffer, standard );
}

// FUNCTION: STARFLEETOP 0x0074dadb
template<> std::basic_ostream<wchar_t, std::char_traits<wchar_t> >::basic_ostream(
	std::_Uninitialized )
{
	_Addstd();
}

// MATCH-ONLY: VC6 omits the unused constructor at 0x0074dadb.
// This call makes VC6 emit it out of line.
void fn_emit_0074dadb( void* storage, std::_Uninitialized selector )
{
	new ( storage ) std::wostream( selector );
}

// One body for the two kinds of stream, under the narrow one's name: 0x0074da2e calls it on wcout,
// wcerr and wclog.
// FUNCTION: STARFLEETOP 0x0074db3a
template<> std::ostream& std::ostream::flush()
{
	ios_base::iostate state = ios_base::goodbit;
	if( !fail() && rdbuf()->pubsync() == -1 )
		state |= ios_base::badbit;
	setstate( state );
	return *this;
}

// The library's destructors of the wide stream classes, written out here: its headers define them
// in the class. MATCH-ONLY: inline, so that the copies other units compile do not clash.
// FUNCTION: STARFLEETOP 0x0074e387
// FUNCTION: STARFLEETOP 0x0074db84
template<> inline std::basic_ios<unsigned short, std::char_traits<unsigned short> >::~basic_ios()
{
}

// FUNCTION: STARFLEETOP 0x0074db8f
std::wistream::wistream( std::wstreambuf* buffer, bool standard )
	: _Chcount( 0 )
{
	init( buffer, standard );
}

// FUNCTION: STARFLEETOP 0x0074dbf7
std::wistream::wistream( std::_Uninitialized )
{
	_Addstd();
}

// MATCH-ONLY: VC6 omits the unused constructor at 0x0074dbf7.
// This call makes VC6 emit it out of line.
void fn_emit_0074dbf7( void* storage, std::_Uninitialized selector )
{
	new ( storage ) std::wistream( selector );
}

// MATCH-ONLY: the library's constructor of the stream buffer, expanded in the filebuf's, with its
// locale and _Init by the names 0x00404184 and 0x00404b1c are claimed under.
__forceinline std::_Uninitialized fn_0074dc56_build( std::locale* locale )
{
	( (fn_00404184_LocaleT<char>*)locale )->fn_00404184_LocaleT<char>::fn_00404184_LocaleT();
	return std::_Noinit;
}

template<> inline void std::wstreambuf::_Init()
{
	( (fn_00404b1c_Streambuf*)this )->fn_00404b1c();
}

template<> inline std::basic_streambuf<wchar_t, std::char_traits<wchar_t> >::basic_streambuf()
	: _Loc( fn_0074dc56_build( &_Loc ) )
{
	_Init();
}

// FUNCTION: STARFLEETOP 0x0074dc56
template<> std::basic_filebuf<wchar_t, std::char_traits<wchar_t> >::basic_filebuf( FILE* file )
	: _Loc( fn_0074dc56_build( &_Loc ) )
{
	_Init( file, _Newfl );
}

// FUNCTION: STARFLEETOP 0x0074e3c2
// FUNCTION: STARFLEETOP 0x0074dcb6
template<> inline std::basic_streambuf<unsigned short, std::char_traits<unsigned short> >::~basic_streambuf()
{
}

// FUNCTION: STARFLEETOP 0x0074dcc4
template<> std::wstreambuf::int_type std::wstreambuf::overflow( int_type )
{
	return traits_type::eof();
}

// FUNCTION: STARFLEETOP 0x0074dccb
template<> std::wstreambuf::int_type std::wstreambuf::underflow()
{
	return traits_type::eof();
}

// FUNCTION: STARFLEETOP 0x0074dcd0
template<> std::wstreambuf::int_type std::wstreambuf::uflow()
{
	return traits_type::eq_int_type( traits_type::eof(), underflow() )
		? traits_type::eof() : traits_type::to_int_type( *_Gninc() );
}

// FUNCTION: STARFLEETOP 0x0074dcf1
template<> std::streamsize std::wstreambuf::xsgetn( wchar_t* text, std::streamsize count )
{
	int_type value;
	std::streamsize chunk, copied;
	for( copied = 0; 0 < count; )
		if( gptr() != 0 && 0 < ( chunk = egptr() - gptr() ) )
		{
			if( count < chunk )
				chunk = count;
			traits_type::copy( text, gptr(), chunk );
			text += chunk, copied += chunk, count -= chunk, gbump( chunk );
		}
		else if( traits_type::eq_int_type( traits_type::eof(), value = uflow() ) )
			break;
		else
			*text++ = traits_type::to_char_type( value ), ++copied, --count;
	return copied;
}

// FUNCTION: STARFLEETOP 0x0074dd78
template<> std::streamsize std::wstreambuf::xsputn( const wchar_t* text, std::streamsize count )
{
	std::streamsize chunk, copied;
	for( copied = 0; 0 < count; )
		if( pptr() != 0 && 0 < ( chunk = epptr() - pptr() ) )
		{
			if( count < chunk )
				chunk = count;
			traits_type::copy( pptr(), text, chunk );
			text += chunk, copied += chunk, count -= chunk, pbump( chunk );
		}
		else if( traits_type::eq_int_type( traits_type::eof(), overflow( traits_type::to_int_type( *text ) ) ) )
			break;
		else
			++text, ++copied, --count;
	return copied;
}

// MATCH-ONLY: passed through a reference, so that VC6 copies the position into the result, as the
// original does.
__forceinline const std::streampos& fn_emit_0074de00( const std::streampos& position )
{
	return position;
}

// FUNCTION: STARFLEETOP 0x0074de00
template<> inline std::wstreambuf::pos_type std::wstreambuf::seekoff( off_type, std::ios_base::seekdir, std::ios_base::openmode )
{
	return fn_emit_0074de00( pos_type( _BADOFF ) );
}

// FUNCTION: STARFLEETOP 0x0074de24
template<> inline std::wstreambuf::pos_type std::wstreambuf::seekpos( pos_type, std::ios_base::openmode )
{
	return fn_emit_0074de00( pos_type( _BADOFF ) );
}

// FUNCTION: STARFLEETOP 0x0074e3de
// FUNCTION: STARFLEETOP 0x0074de53
template<> std::wfilebuf::~wfilebuf()
{
	if( _Closef )
		close();
	delete _Str;
}

// The library's _Fputc for a wide character, with fputwc by the name 0x0075a86e is claimed under.
inline bool fn_0074deb8_Fputc( wchar_t ch, FILE* file )
{
	return fn_0075a86e( ch, file ) != WEOF;
}

// FUNCTION: STARFLEETOP 0x0074deb8
template<> std::wfilebuf::int_type std::wfilebuf::overflow( int_type value )
{
	if( traits_type::eq_int_type( traits_type::eof(), value ) )
		return traits_type::not_eof( value );
	else if( pptr() != 0 && pptr() < epptr() )
	{
		*_Pninc() = traits_type::to_char_type( value );
		return value;
	}
	else if( _File == 0 )
		return traits_type::eof();
	else if( _Pcvt == 0 )
		return fn_0074deb8_Fputc( traits_type::to_char_type( value ), _File ) ? value : traits_type::eof();
	else
	{
		const int step = 8;
		const wchar_t ch = traits_type::to_char_type( value );
		const wchar_t* source;
		char* dest;
		_Str->erase();
		for( size_t size = step; ; size += step )
		{
			_Str->append( step, '\0' );
			switch( _Pcvt->out( _State, &ch, &ch + 1, source, _Str->begin(), _Str->end(), dest ) )
			{
			case std::codecvt_base::partial:
				if( source == &ch )
					return traits_type::eof();
			case std::codecvt_base::ok:	// can fall through
			{
				size_t count = dest - _Str->begin();
				return fwrite( _Str->begin(), count, 1, _File ) == count ? value : traits_type::eof();
			}
			case std::codecvt_base::noconv:
				return fn_0074deb8_Fputc( ch, _File ) ? value : traits_type::eof();
			default:
				return traits_type::eof();
			}
		}
	}
}

#include "unsorted/fn_0074e4c4_init.h"
