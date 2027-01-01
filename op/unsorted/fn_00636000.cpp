#define XTREE_OUT_OF_LINE_ERASE	// MATCH-ONLY: the trees' single-element erases are called, never emitted here
#include <windows.h>
#define TVOLUME_OUT_OF_LINE_COPY	// MATCH-ONLY: 0x00636250 calls the copy (0x00633e40)
#define TDIR_OUT_OF_LINE_COPY	// MATCH-ONLY: 0x006364e0 calls the copy (0x00633e80)
#define TCOOKIEMANAGER_OUT_OF_LINE_RESOLVE	// MATCH-ONLY: 0x00636ad0 is defined here
#include "Tiger/tFSCookiePart.h"
#include "unsorted/fn_006353f0_tree.h"

// MATCH-ONLY: with inline expansion off, makes this unit emit the original's instance of tCookie's
// assignment, claimed below as the compiler writes it. Not a function of the original.
#pragma inline_depth( 0 )
void fn_emit_tCookie_assign( tCookie &cookie, const tCookie &other )
{
	cookie = other;
}
#pragma inline_depth()

// MATCH-ONLY: the original's instance of tPathIterator's copy constructor (0x00636040) is the
// compiler's copy of the inline function in Tiger/tgfsys.h; with inline expansion off, a copy makes
// this unit emit it. Not a function of the original.
#pragma inline_depth( 0 )
void fn_emit_tPathIterator_copy( tPathIterator &iterator )
{ tPathIterator copy( iterator ); }
#pragma inline_depth()

// FUNCTION: STARFLEETOP 0x00636080 ??4tCookie@@QAEAAV0@ABV0@@Z

typedef std::map<twQueueName, twIORequestQueue *> fn_006360a0_map;

// MATCH-ONLY: declared as specializations, so that VC6 calls them and emits no copy of them.
template<> void fn_00684120_tree::iterator::_Dec();	// 0x006847e0
template<> fn_00684120_tree::iterator fn_00684120_tree::_Insert( _Nodeptr _X, _Nodeptr _Y, const value_type& _V );	// 0x00637160

// MATCH-ONLY: the library's tree insert, which the original expands in 0x006360a0 with every _Insert
// (0x00637160) a call; 0x00636c40 below expands the first one.
struct fn_006360a0_access : public fn_00684120_tree
{
	_Pairib	insertValue( const value_type& _V )
	{
		_Nodeptr _X = _Root();
		_Nodeptr _Y = _Head;
		bool _Ans = true;
		while ( _X != _Nil )
		{
			_Y = _X;
			_Ans = key_compare( fn_006360a0_map::_Kfn()( _V ), _Key( _X ) );
			_X = _Ans ? _Left( _X ) : _Right( _X );
		}
		if ( _Multi )
			return ( _Pairib( _Insert( _X, _Y, _V ), true ) );
		iterator _P = iterator( _Y );
		if ( !_Ans )
			;
		else if ( _P == begin() )
			return ( _Pairib( _Insert( _X, _Y, _V ), true ) );
		else
			--_P;
		if ( key_compare( _Key( _P._Mynode() ), fn_006360a0_map::_Kfn()( _V ) ) )
			return ( _Pairib( _Insert( _X, _Y, _V ), true ) );
		return ( _Pairib( _P, false ) );
	}
};

// The library's insert of the map of request queues, with the tree's expanded.
// FUNCTION: STARFLEETOP 0x006360a0
template<> fn_006360a0_map::_Pairib fn_006360a0_map::insert( const value_type& _X )
{
	_Imp::_Pairib _Ans = ( (fn_006360a0_access&)_Tr ).insertValue( _X );
	return ( _Pairib( _Ans.first, _Ans.second ) );
}

// MATCH-ONLY: makes this unit emit the insert above. Not a function of the original.
#pragma inline_depth( 0 )
void fn_emit_006360a0( fn_006360a0_map &map, const fn_006360a0_map::value_type &value ) { map.insert( value ); }
#pragma inline_depth()

// The library's range erase of the map of request queues, with _Erase (0x00636ef0) expanded once.
// FUNCTION: STARFLEETOP 0x006361a0
template<> fn_00684120_tree::iterator fn_00684120_tree::erase( iterator _F, iterator _L )
{
	if ( size() == 0 || _F != begin() || _L != end() )
	{
		while ( _F != _L )
			erase( _F++ );
		return ( _F );
	}
	else
	{
		_Erase( _Root() );
		_Root() = _Nil, _Size = 0;
		_Lmost() = _Head, _Rmost() = _Head;
		return ( begin() );
	}
}

// MATCH-ONLY: makes this unit emit the erase above. Not a function of the original.
#pragma inline_depth( 0 )
void fn_emit_006361a0( fn_00684120_tree &tree, fn_00684120_tree::iterator first, fn_00684120_tree::iterator last ) { tree.erase( first, last ); }
#pragma inline_depth()

// MATCH-ONLY: tgVolume::mCookie (STARFLEETOP 0x00634e50, unsorted/tgVolume.cpp) as the volume's
// mMake has it expanded inline.
inline tVolume fn_00636250_mCookie( tgVolume &volume, tVolume &cookie )
{
	volume.f_34 = cookie;
	return volume.f_34;
}

// MATCH-ONLY: a new cookie, with the constructor of tVolume from a cookie written as
// tVolIterator's is: the original has it expanded inline here, where the one in Tiger/tgfsys.h calls
// tCookie's (STARFLEETOP 0x00635770).
inline void fn_00636250_new( tVolume &volume, int32u cookie )
{
	volume.fCookie = cookie;
	volume.fSession.fCookie = tSession::kInvalidCookie;
}

// HYPOTHESIS: the volume's instance, with the volume iterator's code (STARFLEETOP 0x006358e0).
// MATCH-ONLY: unsorted/fn_00635360.cpp has an inline form of it for 0x006354c0, which expands it.
// FUNCTION: STARFLEETOP 0x00636250
template<> tVolume tCookieManager<tVolume,twVolume>::mMake( twVolume &item )
{
	tVolume	ret;

	if ( fValues.fn_00621250_count( item ) != 0 )
	{
		ret = fValues.fn_00621250_addUse( item );
		item.fn_006358e0_session().mAddCookie( ret );
	}
	else
	{
		fn_00636250_new( ret, f_00++ );
		item.fn_006358e0_session().mAddCookie( ret );
		fn_00636250_mCookie( item, ret );
		fValues.fMaps[ret.fCookie & 0xff][ret] = item;
		// MATCH-ONLY: three inline calls with no effect on the code, for their share of the inline
		// budget, as in the volume iterator's instance: without them VC6 expands the cookie's
		// assignment, which the original calls.
		ret != ret;
		ret != ret;
		ret != ret;
	}
	return ret;
}

// MATCH-ONLY: a new cookie, as fn_00636250_new.
inline void fn_006364e0_new( tDir &dir, int32u cookie )
{
	dir.fCookie = cookie;
	dir.fSession.fCookie = tSession::kInvalidCookie;
}

// HYPOTHESIS: the directory's instance, with the volume's code (STARFLEETOP 0x00636250).
// FUNCTION: STARFLEETOP 0x006364e0
template<> tDir tCookieManager<tDir,twDir>::mMake( twDir &item )
{
	tDir	ret;

	if ( fValues.fn_00621250_count( item ) != 0 )
	{
		ret = fValues.fn_00621250_addUse( item );
		item.fn_006358e0_session().mAddCookie( ret );
	}
	else
	{
		fn_006364e0_new( ret, f_00++ );
		item.fn_006358e0_session().mAddCookie( ret );
		item.mCookie( ret );
		fValues.fMaps[ret.fCookie & 0xff][ret] = item;
		// MATCH-ONLY: three inline calls with no effect on the code, for their share of the inline
		// budget, as in the volume's instance.
		ret != ret;
		ret != ret;
		ret != ret;
	}
	return ret;
}

// FUNCTION: STARFLEETOP 0x00636770
iTruth twDir::operator==( const twDir &other )
{
	return f_64 == other.f_64 && f_4c.fCookie == other.f_4c.fCookie;
}

// HYPOTHESIS: the path's instance, with the volume's code (STARFLEETOP 0x00636250).
// FUNCTION: STARFLEETOP 0x006367b0
template<> tPath tCookieManager<tPath,twPath>::mMake( twPath &item )
{
	tPath	ret;

	if ( fValues.fn_00621250_count( item ) != 0 )
	{
		ret = fValues.fn_00621250_addUse( item );
		item.fn_006358e0_session().mAddCookie( ret );
	}
	else
	{
		ret = tPath( f_00++ );
		item.fn_006358e0_session().mAddCookie( ret );
		item.mCookie( ret );
		fValues.fMaps[ret.fCookie & 0xff][ret] = item;
	}
	return ret;
	// MATCH-ONLY: four inline calls that are never reached, for their share of the inline budget, as
	// in the volume's instance. After the return, they also leave too little of it for the cookie's
	// copy (0x00407c5b) in the returned path's, which the original calls.
	ret != ret;
	ret != ret;
	ret != ret;
	ret != ret;
}

// FUNCTION: STARFLEETOP 0x00636a90
iTruth twPath::operator==( const twPath &other )
{
	return f_54 == other.f_54 && f_3c.fCookie == other.f_3c.fCookie;
}

// HYPOTHESIS: the code of the session's instance, which 0x00620320 has expanded inline.
// FUNCTION: STARFLEETOP 0x00636ad0
template<> twPath *tCookieManager<tPath,twPath>::mResolve( tPath &cookie )
{
	int32u	index = cookie.fCookie & 0xff;
	tMap::iterator it( 0 );
	it = fValues.fMaps[index].fn_00621680_mFind( cookie );

	if ( it.fNode == 0 || it.fNode->fCount == 0 )
		throw "Use of invalid cookie to resolve an item";
	return &fValues.fMaps[cookie.fCookie & 0xff][cookie];
}

// MATCH-ONLY: the members that the original's trees share, by the names their addresses have; declared
// as specializations, so that VC6 calls them and emits no copy of them.
typedef std::map< char, long >::_Imp fn_00613b70_tree;
template<> void fn_00613b70_tree::_Lrotate( _Nodeptr _X );	// 0x00613b70
template<> void fn_00613b70_tree::_Rrotate( _Nodeptr _X );	// 0x006d3d60
typedef std::map< tString, int, less_ss >::_Imp fn_006373b0_tree;
template<> fn_006373b0_tree::_Nodeptr fn_006373b0_tree::_Buynode( _Nodeptr _Parg, char _Carg );	// 0x006373b0
namespace std
{
template<> void _Construct( fn_00684120_tree::value_type* _P, const fn_00684120_tree::value_type& _V );	// 0x00637750
}

// MATCH-ONLY: these two reach the protected members above.
struct fn_00636c40_rotate : public fn_00613b70_tree
{
	void	left( void* node ) { _Lrotate( (_Nodeptr)node ); }
	void	right( void* node ) { _Rrotate( (_Nodeptr)node ); }
};
struct fn_00636c40_buynode : public fn_006373b0_tree
{
	void*	buy( void* parent ) { return _Buynode( (_Nodeptr)parent, _Red ); }
};

// MATCH-ONLY: the library's _Insert, which the original expands once in 0x00636c40 and calls
// (0x00637160) elsewhere in it.
struct fn_00636c40_access : public fn_00684120_tree
{
	void	rotateLeft( _Nodeptr _X ) { ( (fn_00636c40_rotate*)this )->left( _X ); }
	void	rotateRight( _Nodeptr _X ) { ( (fn_00636c40_rotate*)this )->right( _X ); }
	iterator	insertNode( _Nodeptr _X, _Nodeptr _Y, const value_type& _V )
	{
		_Nodeptr _Z = (_Nodeptr)( (fn_00636c40_buynode*)this )->buy( _Y );
		_Left( _Z ) = _Nil, _Right( _Z ) = _Nil;
		std::_Construct( &_Value( _Z ), _V );
		++_Size;
		if ( _Y == _Head || _X != _Nil || key_compare( _V.first, _Key( _Y ) ) )
		{
			_Left( _Y ) = _Z;
			if ( _Y == _Head )
			{
				_Root() = _Z;
				_Rmost() = _Z;
			}
			else if ( _Y == _Lmost() )
				_Lmost() = _Z;
		}
		else
		{
			_Right( _Y ) = _Z;
			if ( _Y == _Rmost() )
				_Rmost() = _Z;
		}
		for ( _X = _Z; _X != _Root() && _Color( _Parent( _X ) ) == _Red; )
			if ( _Parent( _X ) == _Left( _Parent( _Parent( _X ) ) ) )
			{
				_Y = _Right( _Parent( _Parent( _X ) ) );
				if ( _Color( _Y ) == _Red )
				{
					_Color( _Parent( _X ) ) = _Black;
					_Color( _Y ) = _Black;
					_Color( _Parent( _Parent( _X ) ) ) = _Red;
					_X = _Parent( _Parent( _X ) );
				}
				else
				{
					if ( _X == _Right( _Parent( _X ) ) )
					{
						_X = _Parent( _X );
						rotateLeft( _X );
					}
					_Color( _Parent( _X ) ) = _Black;
					_Color( _Parent( _Parent( _X ) ) ) = _Red;
					rotateRight( _Parent( _Parent( _X ) ) );
				}
			}
			else
			{
				_Y = _Left( _Parent( _Parent( _X ) ) );
				if ( _Color( _Y ) == _Red )
				{
					_Color( _Parent( _X ) ) = _Black;
					_Color( _Y ) = _Black;
					_Color( _Parent( _Parent( _X ) ) ) = _Red;
					_X = _Parent( _Parent( _X ) );
				}
				else
				{
					if ( _X == _Left( _Parent( _X ) ) )
					{
						_X = _Parent( _X );
						rotateRight( _X );
					}
					_Color( _Parent( _X ) ) = _Black;
					_Color( _Parent( _Parent( _X ) ) ) = _Red;
					rotateLeft( _Parent( _Parent( _X ) ) );
				}
			}
		_Color( _Root() ) = _Black;
		return ( iterator( _Z ) );
	}
};

// The library's insert of the map of request queues, with the first _Insert expanded.
// FUNCTION: STARFLEETOP 0x00636c40
template<> fn_00684120_tree::_Pairib fn_00684120_tree::insert( const value_type& _V )
{
	_Nodeptr _X = _Root();
	_Nodeptr _Y = _Head;
	bool _Ans = true;
	while ( _X != _Nil )
	{
		_Y = _X;
		_Ans = key_compare( _Kfn()( _V ), _Key( _X ) );
		_X = _Ans ? _Left( _X ) : _Right( _X );
	}
	if ( _Multi )
		return ( _Pairib( ( (fn_00636c40_access*)this )->insertNode( _X, _Y, _V ), true ) );
	iterator _P = iterator( _Y );
	if ( !_Ans )
		;
	else if ( _P == begin() )
		return ( _Pairib( _Insert( _X, _Y, _V ), true ) );
	else
		--_P;
	if ( key_compare( _Key( _P._Mynode() ), _Kfn()( _V ) ) )
		return ( _Pairib( _Insert( _X, _Y, _V ), true ) );
	return ( _Pairib( _P, false ) );
}

// MATCH-ONLY: makes this unit emit the insert above. Not a function of the original.
#pragma inline_depth( 0 )
void fn_emit_00636c40( fn_00684120_tree &tree, const fn_00684120_tree::value_type &value ) { tree.insert( value ); }
#pragma inline_depth()

// The library's equal_range of the map of request queues.
// FUNCTION: STARFLEETOP 0x00636e70
template<> inline fn_00684120_tree::_Paircc fn_00684120_tree::equal_range( const twQueueName& _Kv ) const
{
	return ( _Paircc( const_iterator( _Lbound( _Kv ) ), const_iterator( _Ubound( _Kv ) ) ) );
}

// The _Erase of the tree 0x006353f0 destroys. The original's tree keeps its nil node at +8, which
// the toolchain's library does not, so it is read from there.
// FUNCTION: STARFLEETOP 0x00636ef0
template<> void fn_00684120_tree::_Erase( _Nodeptr root )
{
	for ( _Nodeptr next = root; next != *(_Nodeptr *)( (char *)this + 8 ); root = next )
	{
		_Erase( _Right( next ) );
		next = _Left( next );
		_Destval( &_Value( root ) );
		operator delete( root );
	}
}

// MATCH-ONLY: never called; makes VC6 emit the specialization above.
struct fn_00636ef0_use : public fn_00684120_tree { void use( _Nodeptr root ) { _Erase( root ); } };
void fn_emit_00636ef0( fn_00636ef0_use* tree ) { tree->use( 0 ); }

// MATCH-ONLY: stands in for a use of the list's assignment (STARFLEETOP 0x00636b60, defined in
// unsorted/tQueue.h) by a function of this unit that is not written yet.
template class tQueueList<tDir>;

// MATCH-ONLY: written out, though the original's is likely the compiler's, as nothing in this unit
// emits it yet.
// FUNCTION: STARFLEETOP 0x00636b80
tgVolume &tgVolume::operator=( const tgVolume &other )
{
	f_04 = other.f_04;
	f_2c = other.f_2c;
	f_34 = other.f_34;
	return *this;
}

// MATCH-ONLY: written out, though the original's is likely the compiler's, as nothing in this unit
// emits it yet.
// FUNCTION: STARFLEETOP 0x00636bb0
tgDir &tgDir::operator=( const tgDir &other )
{
	f_04 = other.f_04;
	f_14 = other.f_14;
	f_24 = other.f_24;
	f_4c = other.f_4c;
	f_54 = other.f_54;
	return *this;
}

// MATCH-ONLY: written out, though the original's is likely the compiler's, as nothing in this unit
// emits it yet.
// FUNCTION: STARFLEETOP 0x00636c00
tgPath &tgPath::operator=( const tgPath &other )
{
	f_04 = other.f_04;
	f_14 = other.f_14;
	f_3c = other.f_3c;
	f_44 = other.f_44;
	return *this;
}

// FUNCTION: STARFLEETOP 0x00636f30
template<> int32u tValueCountMap<tVolume,twVolume,std::less<tVolume> >::count( tVolume &key )
{
	tMap::tMapPair	*pair;

	for ( pair = fMaps[key.fCookie & 0xff].fHead; pair != 0; pair = pair->fNext )
		if ( pair->fKey.fCookie == key.fCookie )
			break;
	if ( pair == 0 )
		return 0;
	return pair->fCount;
}

// FUNCTION: STARFLEETOP 0x00636f70
template<> int32u tValueCountMap<tDir,twDir,std::less<tDir> >::count( tDir &key )
{
	tMap::tMapPair	*pair;

	for ( pair = fMaps[key.fCookie & 0xff].fHead; pair != 0; pair = pair->fNext )
		if ( pair->fKey.fCookie == key.fCookie )
			break;
	if ( pair == 0 )
		return 0;
	return pair->fCount;
}

// FUNCTION: STARFLEETOP 0x00636fb0
template<> twPath &tValueCountMap<tPath,twPath,std::less<tPath> >::operator[]( tPath &key )
{
	tMap	&map = fMaps[key.fCookie & 0xff];
	return map[key];
}

// FUNCTION: STARFLEETOP 0x00636fd0
template<> int32u tValueCountMap<tPath,twPath,std::less<tPath> >::count( tPath &key )
{
	tMap::tMapPair	*pair;

	for ( pair = fMaps[key.fCookie & 0xff].fHead; pair != 0; pair = pair->fNext )
		if ( pair->fKey.fCookie == key.fCookie )
			break;
	if ( pair == 0 )
		return 0;
	return pair->fCount;
}

// MATCH-ONLY: makes VC6 emit the equal_range, which is inline as every other unit has it, out of line.
#pragma inline_depth( 0 )
void fn_emit_00636e70( const fn_00684120_tree& tree, const twQueueName& name ) { tree.equal_range( name ); }
#pragma inline_depth()
