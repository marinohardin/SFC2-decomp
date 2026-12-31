// Unit:      unsorted/fn_0074E000.cpp
// Functions: 0x0074e000 to 0x0074e4c4, 20 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <ios>
#include <fstream>

int fn_00736b21( FILE* stream, __int64* position );
int fn_00736c14( FILE* stream, char* buffer, int mode, unsigned int size );
int fn_00736bfc( FILE* stream, const __int64* position );
unsigned short fn_0075a991( unsigned short ch, FILE* stream );
unsigned short fn_0075aaa8( FILE* stream );
bool fn_0040608b( const unsigned char* buf, void* stream, unsigned int count );

// The library's virtual members of the file buffers, written out here: its header defines them in
// the class.
// MATCH-ONLY: inline, so that the copies other units compile from the header do not clash.
// FUNCTION: STARFLEETOP 0x0074e000
template<> inline std::wfilebuf::int_type std::wfilebuf::pbackfail( int_type _C )
{
	if( gptr() != 0 && eback() < gptr()
		&& ( std::char_traits<unsigned short>::eq_int_type( std::char_traits<unsigned short>::eof(), _C )
			|| std::char_traits<unsigned short>::eq_int_type( std::char_traits<unsigned short>::to_int_type( gptr()[-1] ), _C ) ) )
	{
		_Gndec();
		return std::char_traits<unsigned short>::not_eof( _C );
	}
	else if( _File == 0 || std::char_traits<unsigned short>::eq_int_type( std::char_traits<unsigned short>::eof(), _C ) )
		return std::char_traits<unsigned short>::eof();
	else if( _Pcvt == 0 )
		return fn_0075a991( std::char_traits<unsigned short>::to_char_type( _C ), _File ) != WEOF ? _C : std::char_traits<unsigned short>::eof();
	else if( 0 < _Str->size() && fn_0040608b( (const unsigned char*)_Str->begin(), _File, _Str->size() ) )
	{
		_Str->erase();
		_State = _State0;
		return _C;
	}
	else
		return std::char_traits<unsigned short>::eof();
}

// FUNCTION: STARFLEETOP 0x0074e0b7
template<> inline std::wfilebuf::int_type std::wfilebuf::underflow()
{
	if( gptr() != 0 && gptr() < egptr() )
		return std::char_traits<unsigned short>::to_int_type( *gptr() );
	else
		return pbackfail( uflow() );
}

// FUNCTION: STARFLEETOP 0x0074e0e5
template<> inline std::wfilebuf::int_type std::wfilebuf::uflow()
{
	if( gptr() != 0 && gptr() < egptr() )
		return std::char_traits<unsigned short>::to_int_type( *_Gninc() );
	else if( _File == 0 )
		return std::char_traits<unsigned short>::eof();
	else if( _Pcvt == 0 )
	{
		const unsigned short ch = fn_0075aaa8( _File );
		return ch != WEOF ? ch : std::char_traits<unsigned short>::eof();
	}
	else
	{
		_State0 = _State;
		_Str->erase();
		for( ; ; )
		{
			unsigned short wide;
			unsigned short* wideNext;
			const char* next;
			const int byte = fgetc( _File );
			if( byte == EOF )
				return std::char_traits<unsigned short>::eof();
			_Str->append( 1, (char)byte );
			_State = _State0;
			switch( _Pcvt->in( _State, _Str->begin(), _Str->end(), next, &wide, &wide + 1, wideNext ) )
			{
			case std::codecvt_base::partial:
				break;
			case std::codecvt_base::noconv:
				if( _Str->size() < sizeof( unsigned short ) )
					break;
				memcpy( &wide, _Str->begin(), sizeof( unsigned short ) );
			case std::codecvt_base::ok:
				return std::char_traits<unsigned short>::to_int_type( wide );
			default:
				return std::char_traits<unsigned short>::eof();
			}
		}
	}
}

// FUNCTION: STARFLEETOP 0x0074e203
template<> inline std::wfilebuf::pos_type std::wfilebuf::seekoff( off_type offset, std::ios_base::seekdir way, std::ios_base::openmode )
{
	__int64 position;
	if( _File == 0 || fseek( _File, offset, way ) != 0 || fn_00736b21( _File, &position ) != 0 )
	{
		// MATCH-ONLY: copies the temporary into the result, as the original does.
		const pos_type* bad = &pos_type( _BADOFF );
		return *bad;
	}
	const pos_type& answer = pos_type( _State, position );
	return answer;
}

// FUNCTION: STARFLEETOP 0x0074e272
template<> inline std::wfilebuf::pos_type std::wfilebuf::seekpos( pos_type target, std::ios_base::openmode )
{
	__int64 position = target.get_fpos_t();
	const off_type offset = (off_type)target - (off_type)position;
	if( _File == 0 || fn_00736bfc( _File, &position ) != 0
		|| ( offset != 0 && fseek( _File, offset, SEEK_CUR ) != 0 )
		|| fn_00736b21( _File, &position ) != 0 )
	{
		// MATCH-ONLY: copies the temporary into the result, as at 0x0074e203.
		const pos_type* bad = &pos_type( _BADOFF );
		return *bad;
	}
	if( _Str != 0 )
	{
		_State = target.state();
		_Str->erase();
	}
	const pos_type& answer = pos_type( _State, position );
	return answer;
}

// FUNCTION: STARFLEETOP 0x0074e321
template<> inline std::wstreambuf* std::wfilebuf::setbuf( unsigned short* buffer, std::streamsize count )
{
	return _File == 0 || fn_00736c14( _File, (char*)buffer, _IOFBF, count * sizeof( unsigned short ) ) != 0 ? 0 : this;
}

// FUNCTION: STARFLEETOP 0x0074e34f
template<> inline int std::filebuf::sync()
{
	return _File == 0 || 0 <= fflush( _File ) ? 0 : -1;
}

// MATCH-ONLY: never called; makes VC6 emit the seven inline members above in this unit.
struct fn_emit_0074e0b7_wide : std::wfilebuf
{
	void apply( unsigned short* buffer, std::streamsize count );
};

struct fn_emit_0074e34f_narrow : std::filebuf
{
	void apply();
};

#pragma inline_depth(0)
void fn_emit_0074e0b7_wide::apply( unsigned short* buffer, std::streamsize count )
{
	_Myt::pbackfail( 0 );
	_Myt::underflow();
	_Myt::uflow();
	_Myt::seekoff( 0, std::ios_base::beg );
	_Myt::seekpos( 0 );
	_Myt::setbuf( buffer, count );
}

void fn_emit_0074e34f_narrow::apply()
{
	_Myt::sync();
}
#pragma inline_depth()

// HYPOTHESIS: the wide counterpart of 0x004043de. The final flag registers a standard stream.
// FUNCTION: STARFLEETOP 0x0074e3fa
template<> void std::basic_ios<unsigned short, std::char_traits<unsigned short> >::init(std::wstreambuf* buffer, bool standard)
{
	_Sb = buffer;
	_Tiestr = 0;
	_Fillch = std::_Widen(' ', (unsigned short*)0);
	_Init();
	if (!_Sb)
		setstate(badbit);
	if (standard)
		_Addstd();
}

#include <streambuf>

// HYPOTHESIS: the get pointers in the wide stream buffer move in two-byte steps.
// FUNCTION: STARFLEETOP 0x0074e444
template<> void std::basic_streambuf<unsigned short, std::char_traits<unsigned short> >::gbump(int amount)
{
	*_IGcnt -= amount;
	*_IGnext += amount;
}

// HYPOTHESIS: 0x0074e000 uses the preceding wide character.
// FUNCTION: STARFLEETOP 0x0074e458
template<> unsigned short* std::basic_streambuf<unsigned short, std::char_traits<unsigned short> >::_Gndec()
{
	++*_IGcnt;
	return --*_IGnext;
}

// HYPOTHESIS: the pointer precedes the two-byte advance of the get area, as at 0x0074e48d.
// FUNCTION: STARFLEETOP 0x0074e469
template<> unsigned short* std::basic_streambuf<unsigned short, std::char_traits<unsigned short> >::_Gninc()
{
	--*_IGcnt;
	return (*_IGnext)++;
}

// HYPOTHESIS: 0x0074dd78 advances the put area by a wide character count.
// FUNCTION: STARFLEETOP 0x0074e479
template<> void std::basic_streambuf<unsigned short, std::char_traits<unsigned short> >::pbump(int amount)
{
	*_IPcnt -= amount;
	*_IPnext += amount;
}

// HYPOTHESIS: the pointer returned to 0x0074deb8 precedes the two-byte advance.
// FUNCTION: STARFLEETOP 0x0074e48d
template<> unsigned short* std::basic_streambuf<unsigned short, std::char_traits<unsigned short> >::_Pninc()
{
	--*_IPcnt;
	return (*_IPnext)++;
}

// MATCH-ONLY: never called. Require the four buffer accessors above
// without instantiating unrelated stream operations.
struct fn_0074e444_use : std::wstreambuf
{
	void apply(int amount);
};

void fn_0074e444_use::apply(int amount)
{
	gbump(amount);
	_Gndec();
	_Gninc();
	pbump(amount);
	_Pninc();
}

// MATCH-ONLY: never called. Reach the protected init member at
// 0x0074e3fa without instantiating every member of basic_ios.
struct fn_0074e3fa_use : std::wios
{
	void apply(std::wstreambuf* buffer, bool standard);
};

void fn_0074e3fa_use::apply(std::wstreambuf* buffer, bool standard)
{
	init(buffer, standard);
}

#include "unsorted/fn_00404184_Locale.h"
#include "unsorted/fn_00404b1c_Streambuf.h"

template<> inline void std::wfilebuf::_Init( FILE* file, std::wfilebuf::_Initfl which );
template<> std::wstreambuf::int_type std::wstreambuf::overflow( int_type );	// claimed in fn_0074D6D4.cpp
template<> std::wstreambuf::int_type std::wstreambuf::underflow();
template<> std::wstreambuf::int_type std::wstreambuf::uflow();
// MATCH-ONLY: 0x0074e49d calls _Init, which the header defines in the class, out of line.
#pragma inline_depth(0)
// FUNCTION: STARFLEETOP 0x0074e49d
template<> std::wfilebuf* std::wfilebuf::close()
{
	if( _File != 0 && fclose( _File ) == 0 )
	{
		_Init( 0, _Closefl );
		return this;
	}
	else
		return 0;
}
#pragma inline_depth()

// MATCH-ONLY: never called; makes VC6 emit 0x0074e49d, an inline member, in this unit.
#pragma inline_depth(0)
std::wfilebuf* fn_emit_0074e49d( std::wfilebuf* buffer )
{
	return buffer->close();
}
#pragma inline_depth()

#include "unsorted/fn_0074e4c4_init.h"	// 0x0074e4c4
