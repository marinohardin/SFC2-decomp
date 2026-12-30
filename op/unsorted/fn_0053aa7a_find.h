//	fn_0053aa7a_find.h: the find of a std::map< long, float >, claimed in unsorted/tMetaMapHex.cpp (0x0053aa7a).
#if !defined( fn_0053aa7a_find_h )
#define fn_0053aa7a_find_h

#include <map>

typedef std::map< long, float >::_Imp fn_0053aa7a_tree;
typedef std::map< long, long > fn_0053aa7a_shared;

// MATCH-ONLY: the same body as the claimed one, which calls the lower bound by the name its shared
// body has (0x004793a8). A unit that calls the find writes a copy of it even where the member is
// only declared as a specialization, and every copy has to name the same callee.
template<> inline fn_0053aa7a_tree::iterator fn_0053aa7a_tree::find( const long& _Kv )
{
	iterator _P( (_Nodeptr)( (fn_0053aa7a_shared *)this )->lower_bound( _Kv )._Mynode() );
	return ( _P == end() || key_compare( _Kv, _Key( _P._Mynode() ) ) ? end() : _P );
}

#endif
