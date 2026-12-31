//	fn_006db000_string.h: the second copy of std::string, shared by unsorted/fn_006DB000.cpp,
//	unsorted/fn_006DC000.cpp and unsorted/fn_006DD000.cpp.

#ifndef fn_006db000_string_h
#define fn_006db000_string_h 1

#include <xstring>

// HYPOTHESIS: the second copy of std::string, whose _Grow is 0x005da180 and _Copy 0x005da242
// (unsorted/fn_005DA000.cpp); its traits copy character by character.
// MATCH-ONLY: a specialization, so that the calls name that copy's members. A member the original
// both expands and calls has two declarations: an inline helper for the expanded body, and the one
// the call names.
extern const char g_007b4be4;
char* fn_006dcf50( char* _U, const char* _V, unsigned int _N );

namespace std
{
template<> class basic_string< char, char_traits< char >, allocator< char > >
{
public:
	typedef unsigned int size_type;

	basic_string( const basic_string& _X );
	// MATCH-ONLY: the copy constructor with _Tidy( false ) expanded; 0x006ddee0 has it once.
	basic_string( const basic_string& _X, int ) : _Al( _X._Al )
	{
		_Ptr = 0, _Len = 0, _Res = 0;
		fn_006dbde0( _X, 0, (size_type)-1 );
	}
#ifdef FN_006DB000_STRING_ERASE_EXPANDED	// MATCH-ONLY: 0x006d8230 expands the destructor down to _Tidy
	~basic_string() { _Tidy( true ); }
#else
	~basic_string();
#endif
	basic_string& operator=( const char* _S );
	basic_string& fn_006db9e0( size_type _P0, size_type _M );
	basic_string& fn_006dbde0( const basic_string& _X, size_type _P, size_type _M );
	bool fn_005da180( size_type _N, bool _Trim );
	void fn_006dbff0( size_type _N );
	void fn_006dc010();
	size_type max_size() const;
#ifdef FN_006DB000_STRING_ERASE_EXPANDED	// MATCH-ONLY: erase as 0x006d84e0 expands it, for unsorted/fn_006D8000.cpp alone
	basic_string( const char* _S, const allocator< char >& _Alloc = allocator< char >() );	// declared for <vector>, not used
	__forceinline basic_string& erase( size_type _P0 = 0, size_type _M = (size_type)-1 )
	{
		if ( _Len < _P0 )
			_Xran();
		if ( _Len - _P0 < _M )
			_M = _Len - _P0;
		if ( 0 < _M )
		{
			_Freeze();
			_Move( _Ptr + _P0, _Ptr + _P0 + _M, _Len - _P0 - _M );
			size_type _N = _Len - _M;
			if ( _GrowErase( _N ) )
				_Eos( _N );
		}
		return ( *this );
	}
	// _Grow( _N, false ), whose _Tidy( true ) is called and whose _Eos( 0 ) is expanded
	__forceinline bool _GrowErase( size_type _N )
	{
		if ( (size_type)-3 < _N )
			_Xlen();
		if ( _N < _Len )
			_Len = _N;
		if ( _Ptr != 0 && _Refcnt( _Ptr ) != 0 && _Refcnt( _Ptr ) != _FROZEN )
			if ( _N == 0 )
			{
				_Tidy( true );
				return ( false );
			}
			else
			{
				fn_005da242( _N );
				return ( true );
			}
		if ( _N == 0 )
		{
			if ( _Ptr != 0 )
				_Eos( 0 );
			return ( false );
		}
		else
		{
			if ( _Res < _N )
				fn_005da242( _N );
			return ( true );
		}
	}
#endif
	size_type size() const { return ( _Len ); }
	size_type capacity() const { return ( _Res ); }
	const char* c_str() const { return ( _Ptr == 0 ? &g_007b4be4 : _Ptr ); }

private:
	enum { _MIN_SIZE = 31 };
#ifdef FN_006DB000_STRING_ERASE_EXPANDED	// public, as in <xstring>
public:
#endif
	enum _Mref { _FROZEN = 0 };

private:
	void _Tidy( bool _Built );
	void fn_005da242( size_type _N );
	unsigned char& _Refcnt( const char* _U ) { return ( ( (unsigned char*)_U )[-1] ); }
	void _Eos( size_type _N ) { char_traits< char >::assign( _Ptr[_Len = _N], char( 0 ) ); }
	static void _Move( char* _U, const char* _V, size_type _N )
	{
		if ( _V < _U && _U < _V + _N )
			for ( _U += _N, _V += _N; 0 < _N; --_N )
				*--_U = *--_V;
		else
			for ( ; 0 < _N; --_N, ++_U, ++_V )
				*_U = *_V;
	}
	static void _CopyChars( char* _U, const char* _V, size_type _N )
	{
		for ( ; 0 < _N; --_N, ++_U, ++_V )
			*_U = *_V;
	}
	// _Tidy( true )
	void _TidyBuilt()
	{
		if ( _Ptr == 0 )
			;
		else if ( _Refcnt( _Ptr ) == 0 || _Refcnt( _Ptr ) == _FROZEN )
			_Al.deallocate( _Ptr - 1, _Res + 2 );
		else
			--_Refcnt( _Ptr );
		_Ptr = 0, _Len = 0, _Res = 0;
	}
	// erase( _P0, _M ), whose _Eos is expanded or called
	void _Erase( size_type _P0, size_type _M, bool _Call )
	{
		if ( _Len < _P0 )
			_Xran();
		if ( _Len - _P0 < _M )
			_M = _Len - _P0;
		if ( 0 < _M )
		{
			fn_006dc010();
			fn_006dcf50( _Ptr + _P0, _Ptr + _P0 + _M, _Len - _P0 - _M );
			size_type _N = _Len - _M;
			if ( fn_005da180( _N, false ) )
				if ( _Call )
					fn_006dbff0( _N );
				else
					_Eos( _N );
		}
	}
	// _Grow( _N, false )
	bool _GrowKeep( size_type _N )
	{
		if ( (size_type)-3 < _N )
			_Xlen();
		if ( _N < _Len )
			_Len = _N;
		if ( _Ptr != 0 && _Refcnt( _Ptr ) != 0 && _Refcnt( _Ptr ) != _FROZEN )
			if ( _N == 0 )
			{
				_TidyBuilt();
				return ( false );
			}
			else
			{
				fn_005da242( _N );
				return ( true );
			}
		if ( _N == 0 )
		{
			if ( _Ptr != 0 )
				fn_006dbff0( 0 );
			return ( false );
		}
		else
		{
			if ( _Res < _N )
				fn_005da242( _N );
			return ( true );
		}
	}
	// _Grow( _N, true )
	bool _GrowTrim( size_type _N )
	{
		if ( max_size() < _N )
			_Xlen();
		_Len = 0;
		if ( _Ptr != 0 && _Refcnt( _Ptr ) != 0 && _Refcnt( _Ptr ) != _FROZEN )
			if ( _N == 0 )
			{
				_Tidy( true );
				return ( false );
			}
			else
			{
				fn_005da242( _N );
				return ( true );
			}
		if ( _N == 0 )
		{
			_Tidy( true );
			return ( false );
		}
		else
		{
			if ( _MIN_SIZE < _Res || _Res < _N )
			{
				_Tidy( true );
				fn_005da242( _N );
			}
			return ( true );
		}
	}
	// _Grow( _Len, false ) as _Freeze expands it in 0x006dc010: its empty case writes the
	// terminator itself.
	bool _GrowFreeze( size_type _N )
	{
		if ( (size_type)-3 < _N )
			_Xlen();
		if ( _N < _Len )
			_Len = _N;
		if ( _Ptr != 0 && _Refcnt( _Ptr ) != 0 && _Refcnt( _Ptr ) != _FROZEN )
			if ( _N == 0 )
			{
				_TidyBuilt();
				return ( false );
			}
			else
			{
				fn_005da242( _N );
				return ( true );
			}
		if ( _N == 0 )
		{
			if ( _Ptr != 0 )
				_Eos( 0 );
			return ( false );
		}
		else
		{
			if ( _Res < _N )
				fn_005da242( _N );
			return ( true );
		}
	}
	void _Freeze()
	{
		if ( _Ptr != 0 && _Refcnt( _Ptr ) != 0 && _Refcnt( _Ptr ) != _FROZEN )
			fn_005da180( _Len, false );
		if ( _Ptr != 0 )
			_Refcnt( _Ptr ) = _FROZEN;
	}

	allocator< char > _Al;
	char* _Ptr;
	size_type _Len, _Res;
};
}

#endif	// fn_006db000_string_h
