//	fn_0074e000_filebuf.h: the library's wide file buffer, its virtual members as the game's copies have them.
// Evidence:  library (<fstream>); the game's fgetpos, fsetpos, setvbuf, ungetwc and fgetwc are its own copies

#ifndef fn_0074e000_filebuf_h
#define fn_0074e000_filebuf_h 1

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

#endif	// fn_0074e000_filebuf_h
