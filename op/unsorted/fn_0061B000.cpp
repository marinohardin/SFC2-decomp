// Unit:      unsorted/fn_0061B000.cpp
// Functions: 0x0061b050 to 0x0061b7f0, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <windows.h>
#include <malloc.h>
#include <string.h>

#define XTREE_OUT_OF_LINE_ERASE	// MATCH-ONLY: the single-element erase (0x00612e70) is never emitted here
#define fn_006141b0_class_RECORD	// MATCH-ONLY: for 0x0061b050
#include "unsorted/fn_0060fd00_tree.h"
#define fn_00432c88_Object_INLINE_TWIN	// MATCH-ONLY: for 0x0061b050
#define fn_00612a20_class_CONSTRUCTOR	// MATCH-ONLY: for 0x0061b050
#define fn_00612a20_class_DEFAULT_CONSTRUCTOR	// MATCH-ONLY: for 0x0061b050
#define fn_00612a20_class_INLINE_DESTRUCTOR	// MATCH-ONLY: for 0x0061b050
#include "unsorted/fn_00612a20_class.h"
#include "unsorted/fn_0060f950_Object.h"
#include "unsorted/fn_00610860_Object.h"
#include "unsorted/fn_00614330_Owner.h"
#include "unsorted/fn_00616000_DirectPlayHolder.h"
#include "unsorted/fn_00616d30_Data.h"
#include "unsorted/fn_006724f0_pair.h"
#include "unsorted/fn_00617e60_owner.h"

void fn_006123b0( const char* pText );
// MATCH-ONLY: the log function takes printf's arguments, but is claimed with its first one only.
typedef void (*fn_0061b050_Print)( const char* pText, ... );

// The insert the original calls for the map at +0x11c (0x0061b7f0); defined below.
#define fn_0061b7f0_tree_LIBRARY
#include "unsorted/fn_0061b7f0_tree.h"
template<> fn_0061b7f0_tree::_Pairib fn_0061b7f0_tree::insert( const value_type& _V );

// HYPOTHESIS: the map at +0x11c holds the time a message takes to each player, by its id.
// MATCH-ONLY: map's operator[] and insert, with the pair's constructor by its shared name.
class fn_0061b050_times : public std::map<long, unsigned long>::_Imp
{
public:
	__forceinline fn_006724f0_pair	insertValue( const value_type& value )
	{
		fn_0061b7f0_tree::_Pairib result = ( (fn_0061b7f0_tree *)this )->insert( *(const fn_0061b7f0_tree::value_type *)&value );
		return fn_006724f0_pair( *(fn_006dc5c0_tree::iterator *)&result.first, result.second );
	}
	__forceinline unsigned long&	operator[]( const long& key )
	{
		return ( **(iterator *)&insertValue( value_type( key, (unsigned long)0 ) ).first ).second;
	}
};

// HYPOTHESIS: the messages between players: a type, then what the type needs.
struct fn_0061b050_Data	// type 1
{
	long			fType;
	unsigned long	fSize;
	char			fData[4];
};

struct fn_0061b050_Time	// types 2 and 3: 0x006143c0 sends the first, type 3 is the answer
{
	long			fType;
	long			f4;
	unsigned long	fSent;
	long			fReceived;
	long			fCount;
};

struct fn_0061b050_Change	// type 4
{
	long	fType;
	long	f4;
	long	fPlayer;
	long	fNumber;
};

// Handles a message from another player: data, a question for the time, its answer, or a new number
// for a player.
// FUNCTION: STARFLEETOP 0x0061b050
void fn_00616000_DirectPlayHolder::fn_0061b050( void* pData, long from, long to, unsigned long size )
{
	fn_0060f950_Object* self = (fn_0060f950_Object *)this;
	long type = *(long *)pData;
	if ( f150 == 0 && f154 == 0 )
		f154 = g_00c3b62c->fn_00614330();
	f150 += size;
	switch ( type )
	{
	case 1:
		{
			fn_0061b050_Data* pMsg = (fn_0061b050_Data *)pData;
			fn_00617e60_Block* pBlock = (fn_00617e60_Block *)malloc( size + sizeof( fn_00617e60_Block ) );
			pBlock->f0 = from;
			pBlock->f4 = to;
			memcpy( pBlock->fData, pMsg->fData, pMsg->fSize );
			pBlock->fSize = pMsg->fSize;
			( (fn_00617e60_owner *)this )->fn_006184f0( pBlock );
		}
		break;
	case 2:
		{
			long* pMsg = (long *)( (char *)pData + 8 );
			int time = 0;
			if ( self->fn_vtbl_40() )
				self->fn_vtbl_24( 0, &time );
			pMsg[1] = time;
			pMsg[2]--;
			fn_006161f0( from, to, pMsg, size, 0, 3 );
		}
		break;
	case 3:
		{
			fn_0061b050_Time* pMsg = (fn_0061b050_Time *)pData;
			unsigned long now = g_00c3b62c->fn_00614330();
			unsigned long time = ( now - pMsg->fSent ) / 2;
			unsigned long last = ( *(fn_0061b050_times *)&self->field_11c )[ from ];
			time = ( time + last ) / 2;
			( *(fn_0061b050_times *)&self->field_11c )[ from ] = time;
			self->field_130 = false;
			if ( ( (fn_0061b050_times *)&self->field_11c )->size() != 0 )
			{
				// MATCH-ONLY: the increment is the shared _Inc the original calls (0x00613c70).
				for ( fn_0061b050_times::iterator it = ( (fn_0061b050_times *)&self->field_11c )->begin();
					it != ( (fn_0061b050_times *)&self->field_11c )->end(); ( (fn_00613c70_tree::iterator *)&it )->_Inc() )
				{
					if ( ( *it ).first != self->field_d8.m00 && ( *it ).second == 0 )
					{
						self->field_130 = true;
						self->field_134 = 0;
					}
				}
			}
			fn_006141b0_class_record info;
			fn_00616d30( from, (fn_00616d30_Data *)&info );
			if ( pMsg->fReceived != 0 && info.m04 )
			{
				long offset = now - time / 2 - pMsg->fReceived;
				g_00c3b62c->fn_006143a0( offset );
			}
			if ( self->field_bc )
				( (fn_00610860_Object *)self->field_bc )->v1( 0x138c, &fn_00612a20_class() );
			if ( pMsg->fCount > 0 )
				g_00c3b62c->fn_006143c0( self->field_d8.m00, from, pMsg->fCount );
		}
		break;
	case 4:
		{
			fn_0061b050_Change* pMsg = (fn_0061b050_Change *)pData;
			if ( self->field_d8.m00 == pMsg->fPlayer && self->field_d8.m20.m00 != pMsg->fNumber )
			{
				fn_006141b0_class_record info;
				fn_00616d30( self->field_d8.m00, (fn_00616d30_Data *)&info );
				info.m00 = pMsg->fNumber;
				fn_00616e30( self->field_d8.m00, (fn_00616d30_Data *)&info );
				( (fn_0061b050_Print)fn_006123b0 )( "Change assign ID to %d from %d", pMsg->fNumber, self->field_d8.m20.m00 );
				self->field_d8.m20.m00 = pMsg->fNumber;
			}
			if ( self->field_bc )
				( (fn_00610860_Object *)self->field_bc )->v1( 0x138d, &fn_00612a20_class( (unsigned long)pMsg->fPlayer, (const char *)0, (const char *)0,
					0, 0, pMsg->fNumber, false, fn_00432c88_Object( fn_kInlineTwin ), 0, 0, 0 ) );
		}
		break;
	}
}

// MATCH-ONLY: the library's members that the original shares between its trees with 8-byte values,
// by the names their addresses have; declared as specializations, so that VC6 calls them and emits
// no copy of them.
typedef std::map<char, long>::_Imp fn_0061b7f0_charTree;
template<> fn_0061b7f0_charTree::_Nodeptr fn_0061b7f0_charTree::_Buynode( _Nodeptr _Parg, char _Carg );	// 0x00613bc0
template<> void fn_0061b7f0_charTree::_Lrotate( _Nodeptr _X );	// 0x00613b70
template<> void fn_0061b7f0_charTree::_Rrotate( _Nodeptr _X );	// 0x006d3d60
template<> void fn_0061b7f0_charTree::iterator::_Dec();	// 0x006d40d0
namespace std {
template<> void _Construct( pair<const long, long>* _P, const pair<const long, long>& _V );	// 0x00692790
}

// MATCH-ONLY: these members are protected, hence the class.
class fn_0061b7f0_shared : public fn_0061b7f0_charTree
{
public:
	void*	buynode( void* parent, char color ) { return _Buynode( (_Nodeptr)parent, color ); }
	void	lrotate( void* node ) { _Lrotate( (_Nodeptr)node ); }
	void	rrotate( void* node ) { _Rrotate( (_Nodeptr)node ); }
};

// The _Insert at 0x00674d90, by the name of the tree 0x00674a30 calls it for.
// MATCH-ONLY: the two classes are specialized with declared members only. With the library's own
// body in sight, VC6 expands it here, where the original calls it.
class tNotifiee;
namespace std {
template<> class multimap<unsigned int, tNotifiee *, less<unsigned int>, allocator<tNotifiee *> >
{
public:
	struct _Kfn;
};
template<> class _Tree<unsigned int, pair<const unsigned int, tNotifiee *>, multimap<unsigned int, tNotifiee *>::_Kfn, less<unsigned int>, allocator<tNotifiee *> >
{
public:
	typedef pair<const unsigned int, tNotifiee *>	value_type;
protected:
	struct _Node;
	typedef _Node*	_Nodeptr;
public:
	class iterator;
	friend class iterator;
protected:
	iterator	_Insert( _Nodeptr _X, _Nodeptr _Y, const value_type& _V );
};
}
typedef std::_Tree<unsigned int, std::pair<const unsigned int, tNotifiee *>, std::multimap<unsigned int, tNotifiee *>::_Kfn,
	std::less<unsigned int>, std::allocator<tNotifiee *> > fn_0061b7f0_notifieeTree;
class fn_0061b7f0_notifieeTree::iterator
{
public:
	iterator() {}
	iterator( const iterator& _X ) : _Ptr( _X._Ptr ) {}
protected:
	_Nodeptr	_Ptr;
};

// MATCH-ONLY: that member is protected, hence the class.
class fn_0061b7f0_sharedInsert : public fn_0061b7f0_notifieeTree
{
public:
	typedef _Nodeptr	nodeptr;
	using fn_0061b7f0_notifieeTree::_Insert;
};

// MATCH-ONLY: the library's insert and, for the multi flag, its _Insert (<xtree>) written out, with
// the shared members above.
// HYPOTHESIS: the original's key is an unsigned long, as its compares show; the callers name the
// tree of a long, and the key is compared unsigned here.
// HYPOTHESIS: 99.95%; the instructions are the original's, only the name of _Insert (0x00674d90)
// differs: functions.csv has the name of a tree with 24-byte values there, and this one's have 8.
// FUNCTION: STARFLEETOP 0x0061b7f0
template<> fn_0061b7f0_tree::_Pairib fn_0061b7f0_tree::insert( const value_type& _V )
{
	std::less<unsigned long> compare;
	_Nodeptr _X = _Root();
	_Nodeptr _Y = _Head;
	bool _Ans = true;
	while ( _X != _Nil )
	{
		_Y = _X;
		_Ans = compare( (const unsigned long&)_V.first, (const unsigned long&)_Key( _X ) );
		_X = _Ans ? _Left( _X ) : _Right( _X );
	}
	if ( _Multi )
	{
		_Nodeptr _Z = (_Nodeptr)( (fn_0061b7f0_shared *)this )->buynode( _Y, _Red );
		_Left( _Z ) = _Nil, _Right( _Z ) = _Nil;
		std::_Construct( (std::pair<const long, long> *)&_Value( _Z ), *(const std::pair<const long, long> *)&_V );
		++_Size;
		if ( _Y == _Head || _X != _Nil || compare( (const unsigned long&)_V.first, (const unsigned long&)_Key( _Y ) ) )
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
						( (fn_0061b7f0_shared *)this )->lrotate( _X );
					}
					_Color( _Parent( _X ) ) = _Black;
					_Color( _Parent( _Parent( _X ) ) ) = _Red;
					( (fn_0061b7f0_shared *)this )->rrotate( _Parent( _Parent( _X ) ) );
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
						( (fn_0061b7f0_shared *)this )->rrotate( _X );
					}
					_Color( _Parent( _X ) ) = _Black;
					_Color( _Parent( _Parent( _X ) ) ) = _Red;
					( (fn_0061b7f0_shared *)this )->lrotate( _Parent( _Parent( _X ) ) );
				}
			}
		_Color( _Root() ) = _Black;
		return _Pairib( iterator( _Z ), true );
	}
	iterator _P = iterator( _Y );
	if ( !_Ans )
		;
	else if ( _P == begin() )
		return _Pairib( (const iterator&)( (fn_0061b7f0_sharedInsert *)this )->_Insert( (fn_0061b7f0_sharedInsert::nodeptr)_X,
			(fn_0061b7f0_sharedInsert::nodeptr)_Y, *(const fn_0061b7f0_sharedInsert::value_type *)&_V ), true );
	else
		( (fn_0061b7f0_charTree::iterator *)&_P )->_Dec();
	if ( compare( (const unsigned long&)_Key( _P._Mynode() ), (const unsigned long&)_V.first ) )
		return _Pairib( (const iterator&)( (fn_0061b7f0_sharedInsert *)this )->_Insert( (fn_0061b7f0_sharedInsert::nodeptr)_X,
			(fn_0061b7f0_sharedInsert::nodeptr)_Y, *(const fn_0061b7f0_sharedInsert::value_type *)&_V ), true );
	return _Pairib( _P, false );
}

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose destructor is empty (0x004bd431); neither
// the global nor its class is identified.
// FUNCTION: STARFLEETOP 0x0061ba40
void fn_0061ba40()
{
	atexit( fn_004bd431 );
}
