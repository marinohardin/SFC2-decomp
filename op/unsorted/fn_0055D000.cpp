// MATCH-ONLY: the library's inline wmemmove is defined below, where it can be claimed; so the body
// in <wchar.h> gets another name here.
#define wmemmove wmemmove_header
#include <wchar.h>
#undef wmemmove
extern "C" inline wchar_t* __cdecl wmemmove( wchar_t* _S1, const wchar_t* _S2, size_t _N );

#define DATASTORE_OUT_OF_LINE_WRITE// MATCH-ONLY: the original calls the out-of-line operator<<( const std::string& ) (0x0042a116)
#define DATASTORE_OUT_OF_LINE_READ_STRING	// MATCH-ONLY: the original calls the out-of-line operator>>( std::string& ) (0x0042a397)
#include "unsorted/nStoredProcedureArguments__tGetChatChannelsRequest.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "Common/DataStore/DataStoreInput.h"
#include "unsorted/tSpecEntry.h"

// The original's stream operators for this vector (0x0055d51c, 0x0055d575) write and read each
// channel as a streamable object, which tChatChannel.h does not declare yet; only declared here.
namespace nDataStore
{
template<>
tOutput& operator<<( tOutput& output, const std::vector< tChatChannel >& value );
template<>
tInput& operator>>( tInput& input, std::vector< tChatChannel >& value );
};

// HYPOTHESIS: another instantiation's basic_string::_Freeze, with its _Grow at 0x0046eb99; the
// character type and traits are not known.
class fn_0055d1a4_string
{
public:
	void fn_0055d1a4();
	bool fn_0046eb99( unsigned int aCount, bool aTrim );

	char			f_00[4];
	unsigned char	*f_04;
	unsigned int	f_08;
};

// The specialization defined further down, declared before its first use.
template<> std::wstring& std::wstring::erase( size_type _P0, size_type _M );

// FUNCTION: STARFLEETOP 0x0055d00d
template<> std::wstring& std::wstring::assign( const std::wstring& _X, size_type _P, size_type _M )
{
	if( _X.size() < _P )
		_Xran();
	size_type _N = _X.size() - _P;
	if( _M < _N )
		_N = _M;
	if( this == &_X )
		erase( (size_type)( _P + _N ) ), erase( 0, _P );
	else if( 0 < _N && _N == _X.size() && _Refcnt( _X.c_str() ) < _FROZEN - 1
		&& allocator == _X.allocator )
	{
		_Tidy( true );
		_Ptr = (wchar_t*)_X.c_str();
		_Len = _X.size();
		_Res = _X.capacity();
		++_Refcnt( _Ptr );
	}
	else if( _Grow( _N, true ) )
	{
		std::char_traits<wchar_t>::copy( _Ptr, &_X.c_str()[_P], _N );
		_Eos( _N );
	}
	return (*this);
}

// MATCH-ONLY: a pointer to the member, so that the specialization is emitted.
std::wstring& (std::wstring::*g_fn_0055d00d)( const std::wstring&, std::wstring::size_type, std::wstring::size_type ) = &std::wstring::assign;

// FUNCTION: STARFLEETOP 0x0055d0ee
template<> std::wstring& std::wstring::erase( size_type _P0, size_type _M )
{
	if( _Len < _P0 )
		_Xran();
	if( _Len - _P0 < _M )
		_M = _Len - _P0;
	if( 0 < _M )
	{
		((fn_0055d1a4_string*)this)->fn_0055d1a4();
		std::char_traits<wchar_t>::move( _Ptr + _P0, _Ptr + _P0 + _M, _Len - _P0 - _M );
		size_type _N;
		if( _Grow( _N = _Len - _M ) )
			_Eos( _N );
	}
	return (*this);
}

// MATCH-ONLY: a pointer to the member, so that the specialization is emitted.
std::wstring& (std::wstring::*g_fn_0055d0ee)( std::wstring::size_type, std::wstring::size_type ) = &std::wstring::erase;

// FUNCTION: STARFLEETOP 0x0055d15f
extern "C" inline wchar_t* __cdecl wmemmove( wchar_t* _S1, const wchar_t* _S2, size_t _N )
{
	wchar_t* to = _S1;
	if( _S2 < to && to < _S2 + _N )
		for( to += _N, _S2 += _N; 0 < _N; --_N )
			*--to = *--_S2;
	else
		for( ; 0 < _N; --_N )
			*to++ = *_S2++;
	return (_S1);
}

// FUNCTION: STARFLEETOP 0x0055d1a4
void fn_0055d1a4_string::fn_0055d1a4()
{
	if ( f_04 != 0 && f_04[-1] != 0 )
		fn_0046eb99( f_08, false );
	if ( f_04 != 0 )
		f_04[-1] = 0;
}

// FUNCTION: STARFLEETOP 0x0055d1cb
template<> std::wstring& std::wstring::append( size_type _M, wchar_t _C )
{
	if( (size_type)-1 - _Len <= _M )	// MATCH-ONLY: npos, which VC6 reads from memory in a specialization
		_Xlen();
	size_type _N;
	if( 0 < _M && _Grow( _N = _Len + _M ) )
	{
		std::char_traits<wchar_t>::assign( _Ptr + _Len, _M, _C );
		_Eos( _N );
	}
	return (*this);
}

// MATCH-ONLY: a pointer to the member, so that the specialization is emitted.
std::wstring& (std::wstring::*g_fn_0055d1cb)( std::wstring::size_type, wchar_t ) = &std::wstring::append;

namespace nStoredProcedureArguments
{

// FUNCTION: STARFLEETOP 0x0055d253
void tGetChatChannelsRequest::tResponse::StreamOut( nDataStore::tOutput& output ) const
{
	output << m_10 << m_20;
}

// FUNCTION: STARFLEETOP 0x0055d270
void tGetChatChannelsRequest::tResponse::StreamIn( nDataStore::tInput& input )
{
	input >> m_10 >> m_20;
}

};

#include "unsorted/fn_0055d28d_owner.h"















// FUNCTION: STARFLEETOP 0x0055d28d
int fn_0055d28d_owner::fn_0055d28d(int a1)
{
	return m_10.fn_0055d344(a1);
}

#include "unsorted/fn_0055d29c_owner.h"









// FUNCTION: STARFLEETOP 0x0055d29c
void fn_0055d29c_owner::fn_0055d29c(const std::string & a1)
{
	m_20 = a1;
}

// FUNCTION: STARFLEETOP 0x0055d2b3
const std::string& tSpecEntry::fn_0055d2b3()
{
	return field_0x20;
}
