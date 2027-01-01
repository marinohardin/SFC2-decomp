//	tCountMap.h: tCountMap, tValueCountMap and tCookieManager, the cookie maps of the file system.
//	tgfsys.cpp uses them and unsorted/fn_00436000.cpp defines their constructors.
//
//	HYPOTHESIS: the original's header for these classes is not recovered; this one holds the single
//	declaration both units need.

#ifndef tCountMap_h
#define tCountMap_h

#include "Tiger/tbasic.h"

namespace std
{
	template <class _Ty> struct less;
}

// HYPOTHESIS: a hash of 256 singly linked buckets keyed by the cookie's low byte; the class,
// tMapPair, iterator, operator* and operator++(int) are named by the exe. Member names, the
// bucket layout and the inline lookup and removal bodies are not recovered. The destructor is
// virtual, as the scalar deleting destructor (STARFLEETOP 0x004361cb) calls it.
template <class tKeyType, class tValueType, class tCompare>
class tCountMap
{
public:
	tCountMap();
	virtual ~tCountMap();

	class tMapPair
	{
	public:
		tMapPair( tKeyType &key, tValueType &value );
		virtual ~tMapPair();

		tKeyType	fKey;		// +0x04
		tValueType	fValue;		// +0x0c
		int32u		fCount;		// +0x68
		tMapPair	*fNext;		// +0x6c
	};

	class iterator
	{
	public:
		iterator( tMapPair *node ) { fNode = node; }
#ifdef TVALUECOUNTMAP_ITERATOR_AT	// MATCH-ONLY: begin (0x00637010) builds the argument in place, as a class with a copy constructor.
		iterator( const iterator &other ) { fNode = other.fNode; }
#endif

		tMapPair	&operator*();
		iterator	operator++( int );
		// MATCH-ONLY: operator* as tCookieManager<tVolume,twVolume>::mRemove (STARFLEETOP
		// 0x00621680) has it expanded inline, where other callers call the out-of-line copy
		// (STARFLEETOP 0x006220c0), which throws this string. After the caller's own test the
		// throw is unreachable, but the register choice of the caller depends on it.
		tMapPair	&fn_00621680_deref( void )
		{
			if ( fNode == 0 )
				throw "Access to uninitialized iterator";
			return *fNode;
		}
		// MATCH-ONLY: operator++ as tValueCountMap<tSession,tFSSession>::iterator::operator++
		// (STARFLEETOP 0x00621aa0) has it expanded inline.
		void	fn_00621aa0_next( void )
		{
			if ( fNode == 0 )
				throw "Access to uninitialized iterator";
			fNode = fNode->fNext;
		}

		tMapPair	*fNode;
	};

	iterator mFind( const tKeyType &key )
	{
		iterator	it( fHead );

		for ( ; it.fNode != 0; it++ )
			if ( (*it).fKey.fCookie == key.fCookie )
				break;
		return it;
	}

	// MATCH-ONLY: mFind as the out-of-line tCookieManager<tVolume,twVolume>::mRemove (STARFLEETOP
	// 0x00621680) has it expanded inline, with operator* expanded inline too.
	iterator fn_00621680_mFind( const tKeyType &key )
	{
		iterator	it( fHead );

		for ( ; it.fNode != 0; it++ )
			if ( it.fn_00621680_deref().fKey.fCookie == key.fCookie )
				break;
		return it;
	}

	// Out of line in the exe (STARFLEETOP 0x00621b60).
	iterator	find( tKeyType &key );
	// Out of line in the exe (STARFLEETOP 0x006220e0).
	iterator	end( void );

	tValueType	&operator[]( tKeyType &key );

	// MATCH-ONLY: operator[] as tVolume::mGetSortName (STARFLEETOP 0x0061d8b0) has it expanded
	// inline, where tVolume::mGetName calls it out of line. A found pair moves to the front of
	// its bucket; a missing key gets a new pair with a default value at the front.
	tValueType &fn_0061d8b0_index( tKeyType &key )
	{
		tMapPair	*prev = 0;
		tMapPair	*pair;

		for ( pair = fHead; pair != 0; prev = pair, pair = pair->fNext )
			if ( pair->fKey == key )
				break;

		if ( pair == 0 )
		{
			tValueType	value;

			pair = new tMapPair( key, value );
			if ( fHead != 0 )
				pair->fNext = fHead;
			else
				fTail = pair;
			fHead = pair;
		}
		else if ( prev != 0 )
		{
			prev->fNext = pair->fNext;
			pair->fNext = fHead;
			fHead = pair;
			if ( fTail == pair )
				fTail = prev;
		}
		return pair->fValue;
	}

	void mRemove( const tKeyType &key )
	{
		tMapPair	*prev = 0;
		tMapPair	*pair;

		for ( pair = fHead; pair != 0; prev = pair, pair = pair->fNext )
			if ( pair->fKey.fCookie == key.fCookie )
				break;
		if ( pair == 0 )
			throw "Couldn't find the object to delete";

		if ( --pair->fCount == 0 )
		{
			tMapPair	*head = fHead;

			if ( pair == head )
				fHead = head->fNext;
			else if ( pair == fTail )
			{
				fTail = prev;
				prev->fNext = 0;
			}
			else
				prev->fNext = pair->fNext;

			delete pair;

			if ( fHead == 0 )
				fTail = 0;
		}
	}

	// MATCH-ONLY: mRemove as the out-of-line tCookieManager<tVolume,twVolume>::mRemove (STARFLEETOP
	// 0x00621680) has it expanded inline: the keys are compared through their virtual operator==,
	// where tFileSession::~tFileSession (STARFLEETOP 0x0061bdd0) is exact with the cookie words
	// compared.
	void fn_00621680_mRemove( tKeyType &key )
	{
		tMapPair	*prev = 0;
		tMapPair	*pair;

		for ( pair = fHead; pair != 0; prev = pair, pair = pair->fNext )
			if ( pair->fKey == key )
				break;
		if ( pair == 0 )
			throw "Couldn't find the object to delete";

		if ( --pair->fCount == 0 )
		{
			if ( pair == fHead )
				fHead = fHead->fNext;
			else if ( pair == fTail )
			{
				fTail = prev;
				prev->fNext = 0;
			}
			else
				prev->fNext = pair->fNext;

			delete pair;

			if ( fHead == 0 )
				fTail = 0;
		}
	}

	tMapPair	*fHead;		// +0x04
	tMapPair	*fTail;		// +0x08
};

// HYPOTHESIS: the 256 count maps the cookie manager hashes its cookies over, by the cookie's low
// byte; the class and mResolve are named by the exe, which calls mResolve (STARFLEETOP
// 0x00637570) out of line to pick a cookie's map. The destructor is virtual, as the cookie
// manager's constructors (STARFLEETOP 0x004361e7) store its vtable at +0x00.
template <class tKeyType, class tValueType, class tCompare>
class tValueCountMap
{
public:
	tValueCountMap() {}
	virtual ~tValueCountMap();

	typedef tCountMap<tKeyType,tValueType,tCompare>	tMap;

	// HYPOTHESIS: a position in the maps, 12 bytes cleared by the constructor, as
	// tCookieManager<tSession,tFSSession>::mMake (STARFLEETOP 0x00621250) builds and copies it: the
	// maps, the index of one and the pair it stands on, as operator++ (STARFLEETOP 0x006370a0) steps
	// them. The class and its operators are named by the exe; the members' names are not recovered.
	class iterator
	{
	public:
		iterator(): f_00( 0 ), f_04( 0 ), f_08( 0 ) {}
#ifdef TVALUECOUNTMAP_ITERATOR_COPY
		// MATCH-ONLY: the copy word by word, as operator++ (STARFLEETOP 0x00621aa0) has it, stored
		// through pointers, which keeps the stores in order; only unsorted/twPath.cpp sets the
		// switch.
		iterator( const iterator &other )
		{
			tCountMap<tKeyType,tValueType,tCompare>				**maps = &f_00;
			int32u												*index = &f_04;
			tCountMap<tKeyType,tValueType,tCompare>::tMapPair	**pair = &f_08;

			*maps = other.f_00;
			*index = other.f_04;
			*pair = other.f_08;
		}
#endif
#ifdef TVALUECOUNTMAP_ITERATOR_AT	// MATCH-ONLY: seen by the unit of begin (0x00637010) alone; the SDK's symbols name it.
		iterator( tCountMap<tKeyType,tValueType,tCompare> *maps, int32u index, tCountMap<tKeyType,tValueType,tCompare>::iterator position );
#endif

		iTruth	operator==( const iterator &other );
		// HYPOTHESIS: inline, as the exe holds operator== only.
		iTruth	operator!=( const iterator &other )	{ return !( *this == other ); }
		tCountMap<tKeyType,tValueType,tCompare>::tMapPair	&operator*();
		iterator	operator++( int );

		// The maps, the index of the current one and its current pair, as operator++ (STARFLEETOP
		// 0x00621aa0) steps through them.
		tCountMap<tKeyType,tValueType,tCompare>				*f_00;
		int32u												f_04;
#ifdef TVALUECOUNTMAP_ITERATOR_AT	// MATCH-ONLY: 0x006367b0 is exact only with the bare pointer, as its unit copies the position.
		tCountMap<tKeyType,tValueType,tCompare>::iterator	f_08;
#else
		tCountMap<tKeyType,tValueType,tCompare>::tMapPair	*f_08;
#endif
	};

	iterator	begin( void );
	iterator	end( void );

	// HYPOTHESIS: the two searches by value tCookieManager<tSession,tFSSession>::mMake (STARFLEETOP
	// 0x00621250) has expanded inline, each with its own iterator in the same stack slot: the count
	// of the pair holding the value, zero without one, and one more use of that pair, giving its
	// key. Their names are not recovered.
	int32u fn_00621250_count( tValueType &value )
	{
		iterator	it;

		for ( it = begin(); it != end(); it++ )
			if ( (*it).fValue == value )
				break;
		return it != end() ? (*it).fCount : 0;
	}

	tKeyType &fn_00621250_addUse( tValueType &value )
	{
		iterator	it;

		for ( it = begin(); it != end(); it++ )
			if ( (*it).fValue == value )
				break;
		if ( it == end() )
			throw "cannot dereference a non-existant item.";

		tCountMap<tKeyType,tValueType,tCompare>::tMapPair	&pair = *it;

		pair.fCount++;
		return pair.fKey;
	}

	tMap	&mResolve( tKeyType &key );
	// Out of line in the exe (STARFLEETOP 0x00636fd0 and 0x00636fb0), named by its symbols.
	int32u		count( tKeyType &key );
	tValueType	&operator[]( tKeyType &key );

	tMap	fMaps[256];		// +0x04
	// MATCH-ONLY: fn_0061d8b0_index of the key's map, reached through forwarding calls: the
	// functions that expand it call the destructor of the new value out of line, which the
	// compiler does past its eight levels of inline expansion.
	tValueType &fn_0061d8b0_index( tKeyType &key ) { return fn_0061d8b0_index2( key ); }
	tValueType &fn_0061d8b0_index2( tKeyType &key ) { return fn_0061d8b0_index3( key ); }
	tValueType &fn_0061d8b0_index3( tKeyType &key ) { return fn_0061d8b0_index4( key ); }
	tValueType &fn_0061d8b0_index4( tKeyType &key ) { return fn_0061d8b0_index5( key ); }
	tValueType &fn_0061d8b0_index5( tKeyType &key ) { return fn_0061d8b0_index6( key ); }
	tValueType &fn_0061d8b0_index6( tKeyType &key ) { return fMaps[key.fCookie & 0xff].fn_0061d8b0_index( key ); }
};

// Inline, as the cookie managers' destructors (STARFLEETOP 0x00435de7 and the six like it) have it
// expanded; the body is empty and only destroys the 256 maps.
template <class tKeyType, class tValueType, class tCompare>
inline tValueCountMap<tKeyType,tValueType,tCompare>::~tValueCountMap()
{
}

// HYPOTHESIS: the cookie manager hashes its cookies over 256 count maps by the cookie's low byte;
// operator[] being called on one 12-byte map (STARFLEETOP 0x00621ba0) shows the maps are the
// buckets. The leading word is not recovered; the constructors (STARFLEETOP 0x004361e7 and the
// six after it) clear it.
template <class tCookieType, class tObjectType>
class tCookieManager
{
public:
	tCookieManager();

	typedef tCountMap<tCookieType,tObjectType,std::less<tCookieType> >	tMap;

	tCookieType	mMake( tObjectType &object );

	void	mRemove( tCookieType &cookie );

	// HYPOTHESIS: whether the cookie names a live item, as tVolume::mValid (STARFLEETOP
	// 0x0061d200) has it expanded inline; the search and the declaration of the iterator before
	// it are those of mRemove (STARFLEETOP 0x00621680). Its name is not recovered.
	iTruth fn_0061d200_mValid( tCookieType &cookie )
	{
		tMap::iterator it( 0 );
		it = fValues.fMaps[cookie.fCookie & 0xff].fn_00621680_mFind( cookie );
		return it.fNode != 0 && it.fNode->fCount != 0;
	}

#ifndef TCOOKIEMANAGER_OUT_OF_LINE_RESOLVE
	// The search is written out here rather than through mFind: tVolume::mGetName (STARFLEETOP
	// 0x0061d7a0) keeps the iterator in this function's scope, where an inlined mFind's local
	// would share its slot with the thrown string.
	tObjectType &mResolve( tCookieType &cookie )
	{
		tMap::iterator it( fValues.fMaps[cookie.fCookie & 0xff].fHead );

		for ( ; it.fNode != 0; it++ )
			if ( (*it).fKey.fCookie == cookie.fCookie )
				break;
		if ( it.fNode == 0 || it.fNode->fCount == 0 )
			throw "Use of invalid cookie to resolve an item";
		return fValues.fMaps[cookie.fCookie & 0xff][cookie];
	}
#endif
	// MATCH-ONLY: mResolve as tVolume::mGetSortName (STARFLEETOP 0x0061d8b0) has it, with the
	// bucket index held in a local for the search (the original folds the index's increment into
	// the lea), the comparison taken as a truth value and operator[] expanded inline. It is in two
	// halves the function calls directly, the search as the other's argument: only that gives the
	// thrown string and operator++'s result separate stack slots, with the new pair in the string's.
	// Defined in Tiger/tgfsys.cpp, their only user: unsorted/twPath.cpp instantiates the class, and
	// these bodies would need a default twPath and emit a second ~tPath there.
	tMap::iterator	fn_0061d8b0_mFind( tCookieType &cookie );
	tObjectType &fn_0061d8b0_mCheckedIndex( tMap::iterator it, tCookieType &cookie );

	// MATCH-ONLY: mResolve as tFileSession::mGetAppPath (STARFLEETOP 0x0061c070) has it, calling
	// the out-of-line tCountMap::find where tFileSession::mGetNamedVolume has the search expanded
	// inline. The original has one resolve; why the two expand differently is not recovered.
	tObjectType &fn_0061c070_mResolve( tCookieType &cookie )
	{
		tMap::iterator it = fValues.fMaps[cookie.fCookie & 0xff].find( cookie );

		if ( it.fNode == 0 || (*it).fCount == 0 )
			throw "Use of invalid cookie to resolve an item";
		return fValues.fMaps[cookie.fCookie & 0xff][cookie];
	}

	// MATCH-ONLY: mResolve as tPathIterator::mAdd (STARFLEETOP 0x0061f910) has it: the form
	// tPathIterator::mNext has, below, with the throw in a helper of its own, which gives the thrown
	// string a stack slot beside the end iterator's.
	// HYPOTHESIS: the helper; its name is not recovered.
	void fn_0061f910_throw( void )	{ throw "Use of invalid cookie to resolve an item"; }
	tObjectType &fn_0061f910_mResolve( tCookieType &cookie )
	{
		tValueCountMap<tCookieType,tObjectType,std::less<tCookieType> >	&values = fValues;
		tMap::iterator it = values.fMaps[cookie.fCookie & 0xff].find( cookie );
		if ( it.fNode == values.mResolve( cookie ).end().fNode || (*it).fCount == 0 )
			fn_0061f910_throw();
		tMap	&map = values.mResolve( cookie );
		return map[cookie];
	}

	// MATCH-ONLY: mResolve as tPathIterator::mNext (STARFLEETOP 0x0061fb60) has it, searching with
	// the out-of-line tCountMap::find and testing the result against the end of the map
	// tValueCountMap::mResolve picks, which also gives operator[] its map. Why it expands
	// differently from fn_0061c070_mResolve is not recovered.
	tObjectType &fn_0061fb60_mResolve( tCookieType &cookie )
	{
		tValueCountMap<tCookieType,tObjectType,std::less<tCookieType> >	&values = fValues;	tMap::iterator it = values.fMaps[cookie.fCookie & 0xff].find( cookie );
		if ( it.fNode == values.mResolve( cookie ).end().fNode || (*it).fCount == 0 )
			throw "Use of invalid cookie to resolve an item";
		tMap	&map = values.mResolve( cookie );	return map[cookie];
	}

	// MATCH-ONLY: mResolve as twDir::mMakeFullPath (STARFLEETOP 0x006315d0) has it, with the
	// bucket index held in a local for the search, the comparison taken as a truth value, the
	// found iterator copied before it is tested and operator[] out of line.
	tObjectType &fn_006315d0_mResolve( tCookieType &cookie )
	{
		int32u	index = cookie.fCookie & 0xff;
		tMap::iterator it( fValues.fMaps[index].fHead );
		for ( ; it.fNode != 0; it++ )
			if ( !( (*it).fKey != cookie ) )
				break;
		tMap::iterator found = it;
		if ( found.fNode == 0 || (*found).fCount == 0 )
			throw "Use of invalid cookie to resolve an item";
		tMap	&map = fValues.fMaps[cookie.fCookie & 0xff];
		return map[cookie];
	}

	// MATCH-ONLY: mResolve as twIORequest::mProcessRequest (STARFLEETOP 0x006340b0) has it for a
	// read, with the value map's out-of-line count and operator[].
	tObjectType &fn_006340b0_mResolve( tCookieType &cookie )
	{
		if ( fValues.count( cookie ) != 0 )
			return fValues[cookie];
		throw "Use of invalid cookie to resolve an item";
	}

	// MATCH-ONLY: mResolve as twFileSystemPart::mGetNamedVolume (STARFLEETOP 0x0062e7c0) has it:
	// the value map's out-of-line count and mResolve, with the throw last.
	tObjectType &fn_0062e7c0_mResolve( tCookieType &cookie )
	{
		if ( fValues.count( cookie ) != 0 )
		{
			tMap	&map = fValues.mResolve( cookie );
			return map[cookie];
		}
		throw "Use of invalid cookie to resolve an item";
	}

	// MATCH-ONLY: mResolve as twFileSystemPart::mDuplicatePath (STARFLEETOP 0x0062f920) has it:
	// fn_0061f910_mResolve's calls, with the test in a helper as in fn_0061ed50_mCheck, which gives
	// the thrown string a stack slot of its own beside the end iterator's.
	// HYPOTHESIS: the helper takes both iterators by reference; its name is not recovered.
	void fn_0062f920_mCheck( tMap::iterator &it, const tMap::iterator &end )
	{
		if ( it.fNode == end.fNode || (*it).fCount == 0 )
			throw "Use of invalid cookie to resolve an item";
	}
	tObjectType &fn_0062f920_mResolve( tCookieType &cookie )
	{
		tValueCountMap<tCookieType,tObjectType,std::less<tCookieType> >	&values = fValues;
		tMap::iterator	it = values.fMaps[cookie.fCookie & 0xff].find( cookie );
		fn_0062f920_mCheck( it, values.mResolve( cookie ).end() );
		tMap	&map = values.mResolve( cookie );
		return map[cookie];
	}

#ifdef TCOOKIEMANAGER_OUT_OF_LINE_RESOLVE	// MATCH-ONLY: a unit whose original calls 0x00636ad0 defines it.
	// The exe's symbol for the out-of-line instance returns a pointer.
	tObjectType	*mResolve( tCookieType &cookie );
#endif
	// MATCH-ONLY: mResolve as tDir::mGetPathIterator (STARFLEETOP 0x0061e160) has it, with the
	// cookie's map held in a local for operator[].
	tObjectType &fn_0061e160_mResolve( tCookieType &cookie )
	{
		tMap::iterator it( fValues.fMaps[cookie.fCookie & 0xff].fHead );
		for ( ; it.fNode != 0; it++ )
			if ( (*it).fKey.fCookie == cookie.fCookie )
				break;
		if ( it.fNode == 0 || it.fNode->fCount == 0 )
			throw "Use of invalid cookie to resolve an item";
		tMap	&map = fValues.fMaps[cookie.fCookie & 0xff];	return map[cookie];
	}

	// HYPOTHESIS: the validity test as a helper taking the found iterator by value, with the
	// search an inlined mFind in its argument. tPath::mDelete (STARFLEETOP 0x0061ed50) gives the
	// thrown string its own stack slot ahead of the search's temporary, which this order of
	// expansion reproduces. The helper's name is not recovered.
	void fn_0061ed50_mCheck( tMap::iterator it )
	{
		if ( it.fNode == 0 || it.fNode->fCount == 0 )
			throw "Use of invalid cookie to resolve an item";
	}

	// MATCH-ONLY: mResolve as tPath::mDelete (STARFLEETOP 0x0061ed50) has it, through the helper
	// above; the original has one resolve, and this form may be the one behind the others.
	tObjectType &fn_0061ed50_mResolve( tCookieType &cookie )
	{
		fn_0061ed50_mCheck( fValues.fMaps[cookie.fCookie & 0xff].mFind( cookie ) );
		return fValues.fMaps[cookie.fCookie & 0xff][cookie];
	}

	// MATCH-ONLY: mResolve as tFileSystemCookieManager::mResolve (STARFLEETOP 0x00620320) has it
	// expanded inline, with operator* expanded inline too.
	tObjectType &fn_00620320_mResolve( tCookieType &cookie )
	{
		int32u	index = cookie.fCookie & 0xff;
		tMap::iterator it( fValues.fMaps[index].fHead );
		for ( ; it.fNode != 0; it++ )
			if ( it.fn_00621680_deref().fKey.fCookie == cookie.fCookie )
				break;
		if ( it.fNode == 0 || it.fNode->fCount == 0 )
			throw "Use of invalid cookie to resolve an item";
		return fValues.fMaps[cookie.fCookie & 0xff][cookie];
	}

	int32u											f_00;
	tValueCountMap<tCookieType,tObjectType,std::less<tCookieType> >	fValues;	// +0x04
};

// The exe holds these four instances out of line; unsorted/fn_006214F0.cpp instantiates the first
// and unsorted/twPath.cpp the other three.
// HYPOTHESIS: the iterator is declared first and the search assigned to it, as the original frame
// has a slot for the returned iterator that initializing from the search does not give.
// FUNCTION: STARFLEETOP 0x006214f0
// FUNCTION: STARFLEETOP 0x00621680
// FUNCTION: STARFLEETOP 0x00621820
// FUNCTION: STARFLEETOP 0x00621940
template <class tCookieType, class tObjectType>
inline void tCookieManager<tCookieType,tObjectType>::mRemove( tCookieType &cookie )
{
	tMap::iterator it( 0 );
	it = fValues.fMaps[cookie.fCookie & 0xff].fn_00621680_mFind( cookie );

	if ( it.fNode == 0 || it.fn_00621680_deref().fCount == 0 )
		throw "Use of invalid cookie to remove an item";
	fValues.fMaps[cookie.fCookie & 0xff].fn_00621680_mRemove( cookie );
}

class tSession;
class tFSSession;

// MATCH-ONLY: the session's instance as tFileSession::~tFileSession (STARFLEETOP 0x0061bdd0) has
// it expanded inline, with operator* out of line and the cookie words compared.
template <>
inline void tCookieManager<tSession,tFSSession>::mRemove( tSession &cookie )
{
	tMap::iterator it = fValues.fMaps[cookie.fCookie & 0xff].mFind( cookie );

	if ( it.fNode == 0 || it.fNode->fCount == 0 )
		throw "Use of invalid cookie to remove an item";
	fValues.fMaps[cookie.fCookie & 0xff].mRemove( cookie );
}

#endif
