//	fn_006eaa30_string.h: the byte string of fn_006EA000.cpp and fn_006EC000.cpp.
// Evidence:  calls (original name and file unknown)

#ifndef fn_006eaa30_string_h
#define fn_006eaa30_string_h 1

// The including unit declares std::basic_string<char> first, with its fn_005da180.
unsigned char* fn_006dcf50( unsigned char* to, const unsigned char* from, unsigned int count );
unsigned char* fn_006f2360( unsigned char* to, unsigned int count, const unsigned char& value );

// HYPOTHESIS: the library's string of unsigned char, whose _Grow is claimed at 0x005da180 under
// basic_string<char>; a reduced stand-in with the members used here. fn_006dbde0 is its assign,
// fn_006dbff0 its _Eos, fn_006dc010 its _Freeze, fn_006f21b0 its assign of a repeated character and
// fn_006f2290 its append of one.
class fn_006eaa30_string
{
public:
	typedef std::allocator<unsigned char> _A;

	fn_006eaa30_string( unsigned int _N, unsigned char _C, const _A& _Al = _A() ) : allocator( _Al )
	{
		_Tidy(), fn_006f21b0( _N, _C );
	}
	fn_006eaa30_string( const fn_006eaa30_string& _X ) : allocator( _X.allocator )
	{
		_Tidy(), fn_006dbde0( _X, 0, (unsigned int)-1 );
	}
	// MATCH-ONLY: the library's _Tidy( true ), stepping back to the count byte in each branch: the
	// original has one such step before its test.
	~fn_006eaa30_string()
	{
		unsigned char* _P = _Ptr;
		if ( _P != 0 )
		{
			if ( _P[-1] != 0 )
			{
				--_P;
				--*_P;
			}
			else
			{
				--_P;
				allocator.deallocate( _P, _Res + 2 );
			}
		}
	}

	fn_006eaa30_string& fn_006dbde0( const fn_006eaa30_string& _X, unsigned int _P, unsigned int _M );
	void fn_006dbff0( unsigned int _N );
	void fn_006dc010();
	fn_006eaa30_string& fn_006f21b0( unsigned int _N, unsigned char _C );
	fn_006eaa30_string& fn_006f2290( unsigned int _M, unsigned char _C );

	// MATCH-ONLY: the library's append with its body, for the one call the original expands.
	fn_006eaa30_string& append( unsigned int _M, unsigned char _C )
	{
		if ( (unsigned int)-1 - _Len <= _M )
			std::_Xlen();
		unsigned int _N;
		if ( 0 < _M && _Grow( _N = _Len + _M ) )
		{
			fn_006f2360( _Ptr + _Len, _M, _C );
			fn_006dbff0( _N );
		}
		return ( *this );
	}
	fn_006eaa30_string& erase( unsigned int _P0 = 0, unsigned int _M = (unsigned int)-1 )
	{
		if ( _Len - _P0 < _M )
			_M = _Len - _P0;
		if ( 0 < _M )
		{
			fn_006dc010();
			fn_006dcf50( _Ptr + _P0, _Ptr + _P0 + _M, _Len - _P0 - _M );
			unsigned int _N = _Len - _M;
			if ( _Grow( _N ) )
				_Ptr[_Len = _N] = 0;
		}
		return ( *this );
	}
	void reserve( unsigned int _N )
	{
		if ( _Res < _N )
			_Grow( _N );
	}
	unsigned int size() const { return ( _Len ); }
	unsigned char* begin()
	{
		_Freeze();
		return ( _Ptr );
	}
	unsigned char* end()
	{
		_Freeze();
		return ( _Ptr == 0 ? 0 : _Ptr + _Len );
	}
	unsigned char& operator[]( unsigned int _P0 )
	{
		if ( _Len < _P0 || _Ptr == 0 )
			return ( (unsigned char&)*_Nullstr() );
		_Freeze();
		return ( _Ptr[_P0] );
	}
	const unsigned char& operator[]( unsigned int _P0 ) const
	{
		if ( _Ptr == 0 )
			return ( *_Nullstr() );
		else
			return ( _Ptr[_P0] );
	}
	// MATCH-ONLY: whether operator[] gives a character with its top bit set; the original tests none
	// where the string has no such character.
	bool top_bit( unsigned int _P0 )
	{
		unsigned char* _P;
		bool _Found = false;
		if ( !( _Len < _P0 || _Ptr == 0 ) )
		{
			_Freeze();
			_P = _Ptr + _P0;
			_Found = true;
		}
		return ( _Found && (signed char)*_P < 0 );
	}

private:
	static const unsigned char* _Nullstr()
	{
		static const unsigned char _C = 0;
		return ( &_C );
	}
	bool _Grow( unsigned int _N, bool _Trim = false )
	{
		return ( ( (std::basic_string<char, std::char_traits<char>, std::allocator<char> >*)this )->fn_005da180( _N, _Trim ) );
	}
	void _Freeze()
	{
		if ( _Ptr != 0 && _Refcnt( _Ptr ) != 0 )
			_Grow( _Len );
		if ( _Ptr != 0 )
			_Refcnt( _Ptr ) = 0;
	}
	unsigned char& _Refcnt( const unsigned char* _U )
	{
		return ( ( (unsigned char*)_U )[-1] );
	}
	void _Tidy()
	{
		_Ptr = 0, _Len = 0, _Res = 0;
	}

	_A allocator;
	unsigned char* _Ptr;
	unsigned int _Len;
	unsigned int _Res;
};

#endif	// fn_006eaa30_string_h
