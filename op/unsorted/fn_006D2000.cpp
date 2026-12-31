//	fn_006D2000.cpp
//
//	Functions at 0x006d2110 to 0x006d2e00 whose original unit is not known yet.
//
#define WONAPI_COMPLETIONBASE_EXPANDED
#define WONAPI_PARAMCOMPLETION_EXPANDED	// MATCH-ONLY: 0x006d2ad0 is the compiler's own destructor
#define FN_0046DE63_EXPANDED	// MATCH-ONLY: and it expands the release
#define FN_0046DE63_CALLED	// MATCH-ONLY: which 0x006d2110 calls
#define FN_006CE800_NOTHROW	// MATCH-ONLY: for 0x006d24f0
#include <list>
#include <set>
#include <winsock2.h>
#include <windows.h>
#include "Common/Callback.h"
#include "Common/SmartPtr.h"
#include "unsorted/fn_0060ac82_tree.h"
#include "unsorted/fn_006d3290_tree.h"
#include "unsorted/fn_006d3b10_tree.h"
#include "unsorted/sfcstreams.h"
#include "unsorted/tLanguageTag.h"
#include "unsorted/WONAPI__SocketThreadEx.h"
#include "unsorted/WONAPI__ParamCompletion.h"
#include "unsorted/fn_006cdf80_owner.h"
#include "unsorted/fn_006e7f40_ref.h"
#include "unsorted/tElement_006dbc40.h"
#include "unsorted/fn_006d2e00_tree.h"

extern const char g_00888904[];
extern char g_00c7ed82[];

class fn_006d1500_operation;	// in unsorted/fn_006D1000.cpp
bool fn_006d1500( fn_006d1500_operation* op );
char **fn_006d4050( char **node );

// HYPOTHESIS: a scoped critical-section lock that counts how often it holds the section, as
// 0x006e3000 has it.
class fn_006d2360_lock
{
public:
	fn_006d2360_lock( CRITICAL_SECTION *section )
	{
		field_0 = section;
		::EnterCriticalSection( field_0 );
		field_4 = 1;
	}
	~fn_006d2360_lock()
	{
		while ( field_4 != 0 )
		{
			::LeaveCriticalSection( field_0 );
			--field_4;
		}
	}
	void lock()
	{
		::EnterCriticalSection( field_0 );
		field_4 = 1;
	}
	void unlock()
	{
		::LeaveCriticalSection( field_0 );
		field_4 = 0;
	}

	CRITICAL_SECTION *field_0;
	int field_4;
};

// HYPOTHESIS: what the object below works on; only the value the thread's maps are keyed by is known.
struct fn_006d2360_owner
{
	int handle() const { return field_20; }

	char field_0[ 0x20 ];
	int field_20;
};

// HYPOTHESIS: the reference-counted object the thread watches (a socket, perhaps); up to three
// handles of it are in the thread's arrays.
class fn_006d2360_object
{
public:
	virtual ~fn_006d2360_object();

	long field_4;	// the reference count
	char field_8[ 0x3c - 0x08 ];
	bool field_3c;
	int field_40[ 3 ];	// its place in each of the thread's arrays, or -1
	fn_006d2360_owner *field_4c;
	bool field_50[ 3 ];	// whether it uses that array
};

// HYPOTHESIS: the smart pointer that holds one.
class fn_006d2360_pointer
{
public:
	fn_006d2360_pointer( fn_006d2360_object *p )
		: field_0( p ? ( ::InterlockedIncrement( &p->field_4 ), p ) : 0 ) {}
	~fn_006d2360_pointer()
	{
		if ( field_0 && ::InterlockedDecrement( &field_0->field_4 ) <= 0 )
			delete field_0;
	}

	fn_006d2360_object *field_0;
};

#include "unsorted/fn_006d3930_object.h"








// HYPOTHESIS: growable arrays, laid out as the one of 0x006d2a30.
struct fn_006d2360_handles
{
	void *&at( int index ) { return field_0[ index ]; }
	void remove( int index, int count ) { std::swap( at( index ), at( count - 1 ) ); }
	void drop() { field_4--; }

	void **field_0;
	int field_4;
	int field_8;
};

struct fn_006d2360_objects
{
	fn_006d2360_object *&at( int index ) { return field_0[ index ]; }
	void remove( int index, int count ) { std::swap( at( index ), at( count - 1 ) ); }
	void drop() { field_4--; }

	fn_006d2360_object **field_0;
	int field_4;
	int field_8;
};

// HYPOTHESIS: 0x006d2360 is a member of WONAPI::SocketThreadEx (vftable 0x007b9db0): it calls slot 2
// of its object and lies between that class's virtuals. This is a view of that class, which
// unsorted/fn_006D1000.cpp declares; the bases are kept in the unnamed bytes.
class fn_006d2360_thread
{
public:
	virtual void vfunction1();	// 0x006d27e0
	virtual ~fn_006d2360_thread();	// 0x006d1fa0
	virtual void vfunction3();	// 0x006d24d0

	void fn_006d2360( fn_006d2360_object *object, int which );

	char field_4[ 0x18 - 0x04 ];
	CRITICAL_SECTION field_18;
	fn_006d3930_object field_30[ 3 ];
	fn_006d2360_handles field_6c[ 3 ];
	fn_006d2360_objects field_90[ 3 ];
};

// HYPOTHESIS: a 4-byte value beside a counted pointer whose count is at +4; the original names of
// neither are known.
struct fn_006d29e0_counted
{
	void *field_0;
	long field_4;
};

struct fn_006d29e0_pointer
{
	fn_006d29e0_pointer( fn_006d29e0_counted *p )
		: field_0( p ? ( ::InterlockedIncrement( &p->field_4 ), p ) : 0 ) {}
	fn_006d29e0_pointer( const fn_006d29e0_pointer &other )
		: field_0( fn_006d29e0_pointer( other.field_0 ).field_0 ) {}

	fn_006d29e0_counted *field_0;
};

class fn_006d29e0_object
{
public:
	fn_006d29e0_object( const int &value, const fn_006d29e0_pointer &pointer );
	~fn_006d29e0_object() { reinterpret_cast< tElement_006dbc40 * >( &field_4 )->tElement_006dbc40::~tElement_006dbc40(); }

	int field_0;
	fn_006d29e0_pointer field_4;
};

// HYPOTHESIS: a growable array of 4-byte values; the third member is what it can hold.
class fn_006d2a30_object
{
public:
	void fn_006d2a30( int capacity );
	void add( const int &value )
	{
		if ( field_4 == field_8 )
			fn_006d2a30( field_8 * 2 < 0x20 ? 0x20 : field_8 * 2 );
		field_0[ field_4 ] = value;
		field_4++;
	}

	int *field_0;
	unsigned int field_4;
	int field_8;
};

// HYPOTHESIS: the null pointer the map's operator[] starts a new entry with.
class fn_006d2110_null
{
public:
	fn_006d2110_null( fn_006d29e0_counted *p = 0 )
	{
		field_0 = p;
		if ( field_0 )
			::InterlockedIncrement( &field_0->field_4 );
	}
	~fn_006d2110_null() { reinterpret_cast< tElement_006dbc40 * >( this )->tElement_006dbc40::~tElement_006dbc40(); }

	fn_006d29e0_counted *field_0;
};

// HYPOTHESIS: the map's pair of a handle and a counted pointer, where the original expands its
// constructor and calls the pointer's.
class fn_006d2110_value
{
public:
	fn_006d2110_value( const int &handle, const WONAPI::SmartPtr< WONAPI::RefCount > &pointer )
		: first( handle )
	{
		typedef WONAPI::SmartPtr< fn_006dbaf0_Value > fn_pointer;
		reinterpret_cast< fn_pointer * >( &second )->fn_pointer::SmartPtr(reinterpret_cast< const fn_pointer & >( pointer ) );
	}
	~fn_006d2110_value()
	{
		if ( second )
			second->fn_0046de63();
	}

	int first;
	fn_0046de63_Object *second;
};

// HYPOTHESIS: the counted pointer in an entry of the map, with the accessors the original expands.
class fn_006d2110_entry : public fn_006e7f40_ref
{
public:
	fn_006e0520_owner *operator->() const { return mPtr; }
	fn_006d2360_object *get() const { return reinterpret_cast< fn_006d2360_object * >( mPtr ); }
};

inline fn_006d2110_entry &fn_006d2110_ref( const fn_006d3290_tree::iterator &where )
{
	return reinterpret_cast< fn_006d2110_entry & >( where._Mynode()->_Value.second );
}

// The map's operator[] (<map>).
inline void *&fn_006d2110_at( fn_006d3290_tree &map, const int &handle )
{
	fn_006d3290_tree::iterator where = map.fn_006d2920( reinterpret_cast< const fn_006d3290_tree::value_type & >(
		static_cast< const fn_006d29e0_object & >( fn_006d29e0_object( handle,
			reinterpret_cast< const fn_006d29e0_pointer & >( static_cast< const fn_006d2110_null & >( fn_006d2110_null() ) ) ) ) ) ).first;
	return where._Mynode()->_Value.second;
}

// HYPOTHESIS: puts the object in the maps and arrays it uses; another object that a map has for the
// same handle is taken out first.
// FUNCTION: STARFLEETOP 0x006d2110
void WONAPI::SocketThreadEx::fn_006d2110( fn_006d2360_object* object )
{
	fn_006d2360_lock lock( &field_18.m_section );
	int handle = object->field_4c->handle();
	for ( int i = 0; i < 3; i++ )
	{
		if ( object->field_50[ i ] )
		{
			fn_006d3290_tree::_Pairib result = reinterpret_cast< fn_006d3290_tree & >( field_30[ i ] ).fn_006d3290( reinterpret_cast< const fn_006d3290_tree::value_type & >(
				static_cast< const fn_006d2110_value & >( fn_006d2110_value( handle, reinterpret_cast< WONAPI::RefCount * >( object ) ) ) ) );
			if ( !result.second )
			{
				fn_006d3290_tree::iterator where = result.first;
				fn_006d2110_ref( where )->fn_006e0520();
				reinterpret_cast< fn_006d2360_thread * >( this )->fn_006d2360( fn_006d2110_ref( where ).get(), i );
				fn_006d2110_ref( where ).fn_006e7f40( reinterpret_cast< fn_006e0520_owner * >( object ) );
			}

			// The pointer's assignment.
			void *&entry = fn_006d2110_at( reinterpret_cast< fn_006d3290_tree & >( field_30[ i ] ), handle );
			if ( entry != object )
			{
				if ( entry )
					reinterpret_cast< fn_0046de63_Object * >( entry )->fn_0046de63();
				::InterlockedIncrement( &object->field_4 );
				entry = object;
			}

			object->field_40[ i ] = field_6c[ i ].m_count;
			reinterpret_cast< fn_006d2a30_object * >( &field_6c[ i ] )->add( handle );
			reinterpret_cast< fn_006d2a30_object * >( &field_90[ i ] )->add( reinterpret_cast< int >( object ) );
		}
	}
	object->field_3c = true;
	reinterpret_cast< fn_006d2360_thread * >( this )->vfunction3();
}

// FUNCTION: STARFLEETOP 0x006d2350
void WONAPI::SocketThreadEx::fn_006d2350( fn_006d2360_object* object )
{
	reinterpret_cast< fn_006d2360_thread* >( this )->fn_006d2360( object, -1 );
}

// HYPOTHESIS: takes the object out of the arrays, moving the last entry of each to its place.
// FUNCTION: STARFLEETOP 0x006d2360
void fn_006d2360_thread::fn_006d2360( fn_006d2360_object *object, int which )
{
	fn_006d2360_lock lock( &field_18 );
	fn_006d2360_pointer hold( object );
	for ( int i = 0; i < 3; i++ )
	{
		if ( object->field_50[ i ] )
		{
			int index =object->field_40[ i ];
			if ( index >= 0 )
			{
				if ( which != i )
					field_30[ i ].fn_006d3930( &field_6c[ i ].at( index ) );
				int count = field_6c[ i ].field_4;
				if ( index != count - 1 )
				{
					field_6c[ i ].remove( index, count );
					field_90[ i ].remove( index, count );
					field_90[ i ].at( index )->field_40[ i ] = index;
				}
				field_6c[ i ].drop();
				field_90[ i ].drop();
				object->field_40[ i ] = -1;
			}
		}
	}
	object->field_3c = false;
	vfunction3();
}

// HYPOTHESIS: the member at +0xb4 is the socket 0x006ce750 sends on; one byte is sent.
// FUNCTION: STARFLEETOP 0x006d24d0
void WONAPI::SocketThreadEx::fn_006d24d0()
{
	reinterpret_cast< fn_006cdf80_owner* >( field_b4.get() )->fn_006ce750( g_00888904, 1, 0 );
}

// The library's iterator::_Inc (<xtree>) for the map of handles.
// MATCH-ONLY: twice, as the original calls the shared _Min (0x006d4050) in the postfix ++ and
// expands it in the prefix one.
inline void fn_006d24f0_climb( fn_006d3290_tree::node *&where )
{
	fn_006d3290_tree::node *parent;
	while ( where == ( parent = where->_Parent )->_Right )
		where = parent;
	if ( where->_Right != parent )
		where = parent;
}

inline fn_006d3290_tree::iterator fn_006d24f0_postfix( fn_006d3290_tree::iterator &where )
{
	fn_006d3290_tree::iterator old = where;
	if ( !where._Ptr->_Right->_Isnil )
		where._Ptr = reinterpret_cast< fn_006d3290_tree::node * >( fn_006d4050( reinterpret_cast< char ** >( where._Ptr->_Right ) ) );
	else
		fn_006d24f0_climb( where._Ptr );
	return old;
}

inline void fn_006d24f0_prefix( fn_006d3290_tree::iterator &where )
{
	if ( !where._Ptr->_Right->_Isnil )
	{
		where._Ptr = where._Ptr->_Right;
		while ( !where._Ptr->_Left->_Isnil )
			where._Ptr = where._Ptr->_Left;
	}
	else
		fn_006d24f0_climb( where._Ptr );
}

inline bool fn_006d24f0_done( const fn_006d3290_tree::iterator &where )
{
	return fn_006d1500( reinterpret_cast< fn_006d1500_operation * >( fn_006d2110_ref( where ).get() ) );
}

// The map's find (<map>), which returns the tree's.
inline fn_006d3290_tree::iterator fn_006d24f0_find( fn_006d3290_tree &map, const unsigned int &handle )
{
	return map.fn_006d3a60( reinterpret_cast< const unsigned long & >( handle ) );
}

// The map's erase of one element (0x006d34a0).
inline void fn_006d24f0_erase( fn_006d3290_tree &map, fn_006d3290_tree::iterator where )
{
	reinterpret_cast< fn_006d34a0_Tree & >( map ).fn_006d34a0(
		fn_006d34a0_Tree::iterator( reinterpret_cast< fn_006d34a0_Tree::_Nodeptr >( where._Ptr ) ) );
}

// Waits at most timeout milliseconds for one of the sockets, and takes out the operations that have
// ended; when the wait fails every operation is asked.
// FUNCTION: STARFLEETOP 0x006d24f0
void WONAPI::SocketThreadEx::fn_006d24f0( unsigned long timeout )
{
	fn_006d2360_lock lock( &field_18.m_section );
	int i;
	for ( i = 0; i < 3; i++ )
		field_b8[ i ].assign( field_6c[ i ] );
	lock.unlock();

	timeval wait;
	wait.tv_sec = timeout / 1000;
	wait.tv_usec = ( timeout % 1000 ) * 1000;
	int ready = ::select( 0, field_b8[ 0 ].m_set, field_b8[ 1 ].m_set, field_b8[ 2 ].m_set, &wait );
	if ( ready > 0 )
	{
		lock.lock();
		for ( i = 0; i < 3; i++ )
		{
			fd_set *set = field_b8[ i ].m_set;
			fn_006d3290_tree &map = reinterpret_cast< fn_006d3290_tree & >( field_30[ i ] );
			for ( unsigned int j = 0; j < set->fd_count; j++ )
			{
				fn_006d3290_tree::iterator where;
				where = fn_006d24f0_find( map, set->fd_array[ j ] );
				if ( !( where == map.end() ) && fn_006d24f0_done( where ) )
				{
					reinterpret_cast< fn_006d2360_thread * >( this )->fn_006d2360( fn_006d2110_ref( where ).get(), i );
					fn_006d24f0_erase( map, where );
				}
			}
		}
		lock.unlock();

		// Empties the socket that 0x006d24d0 wakes the thread with.
		while ( reinterpret_cast< fn_006cdf80_owner * >( field_b4.get() )->fn_006ce800( g_00c7ed82, 1, 0 ) == 0 )
			;
	}
	else if ( ready < 0 )
	{
		lock.lock();
		for ( i = 0; i < 3; i++ )
		{
			fn_006d3290_tree &map = reinterpret_cast< fn_006d3290_tree & >( field_30[ i ] );
			fn_006d3290_tree::iterator where = map.begin();
			while ( !( where == map.end() ) )
			{
				if ( fn_006d24f0_done( where ) )
				{
					reinterpret_cast< fn_006d2360_thread * >( this )->fn_006d2360( fn_006d2110_ref( where ).get(), i );
					fn_006d24f0_erase( map, fn_006d24f0_postfix( where ) );
				}
				else
					fn_006d24f0_prefix( where );
			}
		}
		lock.unlock();
	}
}

// Waits in slices until the thread is told to stop.
// FUNCTION: STARFLEETOP 0x006d27e0
void WONAPI::SocketThreadEx::fn_006d27e0()
{
	while( !m_stopped )
		fn_vfunction5( 1000 );
}

// FUNCTION: STARFLEETOP 0x006d2800
int tSFCStream::mGetVersionNumber()
{
	return fVersionNumber;
}

// The library's list destructor (<list>) for the list of threads.
class tThread;
// FUNCTION: STARFLEETOP 0x006d2810
template<> inline std::list< tThread* >::~list()
{
	erase( begin(), end() );
	_Freenode( _Head );
	_Head = 0, _Size = 0;
}

// MATCH-ONLY: never called; makes VC6 emit the destructor above.
typedef std::list< tThread* > fn_006d2810_list;
#pragma inline_depth( 0 )
void fn_emit_006d2810( fn_006d2810_list* value )
{
	value->~fn_006d2810_list();
}
#pragma inline_depth()

inline fn_006d3290_tree::_Pairib fn_006d3290_tree::insert(const value_type& _V)
{
	node *_X = _Root();
	node *_Y = _Head;
	bool _Ans = true;
	while (_X != _Nil)
	{
		_Y = _X;
		_Ans = key_compare(_Kfn()(_V), _Key(_X));
		_X = _Ans ? _Left(_X) : _Right(_X);
	}
	if (_Multi)
		return (_Pairib(fn_006d3e00(_X, _Y, _V), true));
	iterator _P = iterator(_Y);
	if (!_Ans)
		;
	else if (_P == begin())
		return (_Pairib(fn_006d3e00(_X, _Y, _V), true));
	else
		--_P;
	if (key_compare(_Key(_P._Mynode()), _Kfn()(_V)))
		return (_Pairib(fn_006d3e00(_X, _Y, _V), true));
	return (_Pairib(_P, false));
}

// MATCH-ONLY: never called; makes VC6 emit the library's ~RefCount (unsorted/tWONMemberCallback.h).
#pragma inline_depth( 0 )
void fn_emit_006d2860( WONAPI::RefCount* value )
{
	value->RefCount::~RefCount();
}
#pragma inline_depth()

// Passes the result and the parameter on to the handler.
// MATCH-ONLY: each pointer under the type whose copy the original uses: the parameter's is expanded,
// the result's is the call of 0x006dbaf0.
// FUNCTION: STARFLEETOP 0x006d2870
template< class tnResult, class tnParam > void WONAPI::ParamCompletion< tnResult, tnParam >::vfunction2( tnResult result )
{
	typedef void (*fn_handler)( WONAPI::SmartPtr< fn_006dbaf0_Value >, WONAPI::SmartPtr< WONAPI::AsyncOp > );
	reinterpret_cast< fn_handler >( m_handler )( reinterpret_cast< const WONAPI::SmartPtr< fn_006dbaf0_Value >& >( result ),
		reinterpret_cast< WONAPI::AsyncOp*& >( m_param ) );
}

// HYPOTHESIS: the map's insert(const value_type&) (<map>), with the tree's expanded.
// FUNCTION: STARFLEETOP 0x006d2920
fn_006d3290_tree::_Pairib fn_006d3290_tree::fn_006d2920(const value_type& _V)
{
	_Pairib _Ans = insert(_V);
	return (_Pairib(_Ans.first, _Ans.second));
}

// FUNCTION: STARFLEETOP 0x006d29e0
fn_006d29e0_object::fn_006d29e0_object( const int &value, const fn_006d29e0_pointer &pointer )
	: field_0( value ), field_4( pointer )
{
}

// FUNCTION: STARFLEETOP 0x006d2a20
template<> fn_006d1e50_array< unsigned int >::~fn_006d1e50_array()
{
	delete[] m_data;
}

// FUNCTION: STARFLEETOP 0x006d2a30
void fn_006d2a30_object::fn_006d2a30( int capacity )
{
	if ( capacity > field_8 )
	{
		int *old = field_0;
		field_0 = new int[capacity];
		if ( field_4 )
			memcpy( field_0, old, field_4 * sizeof( int ) );
		delete[] old;
		field_8 = capacity;
	}
}

// The table has 0x006d2ad0 as RefCount's destructor; it ends the parameter first.
// FUNCTION: STARFLEETOP 0x006d2aa0 ??_G?$ParamCompletion@V?$SmartPtr@VAsyncOp@WONAPI@@@WONAPI@@V?$SmartPtr@VRefCount@WONAPI@@@2@@WONAPI@@UAEPAXI@Z

// FUNCTION: STARFLEETOP 0x006d2ad0 ??1?$ParamCompletion@V?$SmartPtr@VAsyncOp@WONAPI@@@WONAPI@@V?$SmartPtr@VRefCount@WONAPI@@@2@@WONAPI@@UAE@XZ

// MATCH-ONLY: never called; makes VC6 emit the vftable, and with it the two destructors.
#pragma inline_depth( 0 )
void fn_emit_006d2ad0( const WONAPI::SmartPtr< WONAPI::RefCount >& param )
{
	new WONAPI::ParamCompletion< WONAPI::SmartPtr< WONAPI::AsyncOp >, WONAPI::SmartPtr< WONAPI::RefCount > >( 0, param );
}
#pragma inline_depth()

// MATCH-ONLY: never called; makes VC6 emit the template's constructor (unsorted/WONAPI__ParamCompletion.h).
struct fn_emit_006d2ac0_use : public WONAPI::CompletionBase< WONAPI::SmartPtr< WONAPI::AsyncOp > >
{
	virtual void vfunction2( WONAPI::SmartPtr< WONAPI::AsyncOp > result );
};

#pragma inline_depth( 0 )
void fn_emit_006d2ac0()
{
	fn_emit_006d2ac0_use value;
}
#pragma inline_depth()

// HYPOTHESIS: a std::list and the member of its owner that erases one entry and returns the
// next, as 0x006e3750 does. Only the element's destructor (0x006dbc40) is known.
#include "unsorted/tElement_006dbc40.h"





#include "unsorted/tObject_006d2b30.h"





// The class is in the header above; empty lines keep the line numbers.

// FUNCTION: STARFLEETOP 0x006d2b30
std::list<tElement_006dbc40>::iterator tObject_006d2b30::fn_006d2b30( std::list<tElement_006dbc40>::iterator where )
{
	mList.erase( where++ );
	return where;
}

// HYPOTHESIS: the range erase of the list above.
// FUNCTION: STARFLEETOP 0x006d2b70
template<> std::list<tElement_006dbc40>::iterator std::list<tElement_006dbc40>::erase( iterator _F, iterator _L )
{
	while ( _F != _L )
		erase( _F++ );
	return ( _F );
}

// The library's list::_Buynode (<list>), under the list of callbacks the symbol table has for it
// (nSwitch::tSwitchDirectory holds one).
// FUNCTION: STARFLEETOP 0x006d2bc0
template<> inline std::list< tCallback<long>* >::_Nodeptr std::list< tCallback<long>* >::_Buynode( _Nodeptr _Narg, _Nodeptr _Parg )
{
	_Nodeptr _S = (_Nodeptr)allocator._Charalloc( 1 * sizeof( _Node ) );
	_Acc::_Next( _S ) = _Narg != 0 ? _Narg : _S;
	_Acc::_Prev( _S ) = _Parg != 0 ? _Parg : _S;
	return ( _S );
}

// MATCH-ONLY: never called; makes VC6 emit the two members above.
#pragma inline_depth( 0 )
struct fn_006d2bc0_use : public std::list< tCallback<long>* >
{
	void fn_006d2bc0_call() { _Buynode( 0, 0 ); }
};

void fn_006d2bc0_emit( fn_006d2bc0_use &list, std::list<tElement_006dbc40> &elements )
{
	elements.erase( elements.begin(), elements.end() );
	list.fn_006d2bc0_call();
}
#pragma inline_depth()

// The set whose iterator's _Inc (0x006dc680) the original shares between its trees.
typedef std::set< tSmartPtr<tLanguageTag> >::_Imp fn_006dc680_tree;
template<> void fn_006dc680_tree::iterator::_Inc();

// The members the linker shares between the trees with 4-byte values (_Buynode, the iterator's
// _Dec) and between all trees (the two rotations), by the names the symbol table has.
template<> fn_006dc680_tree::_Nodeptr fn_006dc680_tree::_Buynode( _Nodeptr _Parg, char _Carg );
template<> void fn_006dc680_tree::iterator::_Dec();
template<> void tTree_00613bc0::_Lrotate( _Nodeptr _X );
template<> void tTree_00613bc0::_Rrotate( _Nodeptr _X );

// MATCH-ONLY: these reach the library trees' protected members.
struct fn_00687790_access : public fn_006dc680_tree
{
	void *fn_00687790( void *_Parg, char _Carg ) { return ( _Buynode( (_Nodeptr)_Parg, _Carg ) ); }
};

struct fn_00613b70_access : public tTree_00613bc0
{
	void fn_00613b70( void *_X ) { _Lrotate( (_Nodeptr)_X ); }
	void fn_006d3d60( void *_X ) { _Rrotate( (_Nodeptr)_X ); }
};

struct fn_006d2bf0_access : public fn_006d3b10_tree
{
	node *_Buynode( node *_Parg, char _Carg )
		{ return ( (node *)( (fn_00687790_access *)this )->fn_00687790( _Parg, _Carg ) ); }
	void _Lrotate( node *_X ) { ( (fn_00613b70_access *)this )->fn_00613b70( _X ); }
	void _Rrotate( node *_X ) { ( (fn_00613b70_access *)this )->fn_006d3d60( _X ); }
};

// HYPOTHESIS: the library's insert(const value_type&) (<xtree>), with the first _Insert expanded.
// FUNCTION: STARFLEETOP 0x006d2bf0
fn_006d3b10_tree::_Pairib fn_006d3b10_tree::fn_006d2bf0(const value_type& _V)
{
	node *_X = _Root();
	node *_Y = _Head;
	bool _Ans = true;
	while (_X != _Nil)
	{
		_Y = _X;
		_Ans = key_compare(_Kfn()(_V), _Key(_X));
		_X = _Ans ? _Left(_X) : _Right(_X);
	}
	if (_Multi)
	{
		// MATCH-ONLY: _Insert(_X, _Y, _V) written out; the original expanded this call alone.
		node *_Z = ((fn_006d2bf0_access *)this)->_Buynode(_Y, _Red);
		_Left(_Z) = _Nil, _Right(_Z) = _Nil;
		fn_006d4130(&_Value(_Z), _V);
		++_Size;
		if (_Y == _Head || _X != _Nil || key_compare(_Kfn()(_V), _Key(_Y)))
		{
			_Left(_Y) = _Z;
			if (_Y == _Head)
			{
				_Root() = _Z;
				_Rmost() = _Z;
			}
			else if (_Y == _Lmost())
				_Lmost() = _Z;
		}
		else
		{
			_Right(_Y) = _Z;
			if (_Y == _Rmost())
				_Rmost() = _Z;
		}
		for (_X = _Z; _X != _Root() && _Color(_Parent(_X)) == _Red; )
			if (_Parent(_X) == _Left(_Parent(_Parent(_X))))
			{
				_Y = _Right(_Parent(_Parent(_X)));
				if (_Color(_Y) == _Red)
				{
					_Color(_Parent(_X)) = _Black;
					_Color(_Y) = _Black;
					_Color(_Parent(_Parent(_X))) = _Red;
					_X = _Parent(_Parent(_X));
				}
				else
				{
					if (_X == _Right(_Parent(_X)))
					{
						_X = _Parent(_X);
						((fn_006d2bf0_access *)this)->_Lrotate(_X);
					}
					_Color(_Parent(_X)) = _Black;
					_Color(_Parent(_Parent(_X))) = _Red;
					((fn_006d2bf0_access *)this)->_Rrotate(_Parent(_Parent(_X)));
				}
			}
			else
			{
				_Y = _Left(_Parent(_Parent(_X)));
				if (_Color(_Y) == _Red)
				{
					_Color(_Parent(_X)) = _Black;
					_Color(_Y) = _Black;
					_Color(_Parent(_Parent(_X))) = _Red;
					_X = _Parent(_Parent(_X));
				}
				else
				{
					if (_X == _Left(_Parent(_X)))
					{
						_X = _Parent(_X);
						((fn_006d2bf0_access *)this)->_Rrotate(_X);
					}
					_Color(_Parent(_X)) = _Black;
					_Color(_Parent(_Parent(_X))) = _Red;
					((fn_006d2bf0_access *)this)->_Lrotate(_Parent(_Parent(_X)));
				}
			}
		_Color(_Root()) = _Black;
		return (_Pairib(iterator(_Z), true));
	}
	iterator _P = iterator(_Y);
	if (!_Ans)
		;
	else if (_P == begin())
		return (_Pairib(fn_006d3b10(_X, _Y, _V), true));
	else
		((fn_006dc680_tree::iterator *)&_P)->_Dec();
	if (key_compare(_Key(_P._Mynode()), _Kfn()(_V)))
		return (_Pairib(fn_006d3b10(_X, _Y, _V), true));
	return (_Pairib(_P, false));
}

// HYPOTHESIS: the library's single-element tree erase, for a set of the element above; the
// original's key and compare are not shown by the erase.
#include "unsorted/fn_006d2e00_tree.h"







// FUNCTION: STARFLEETOP 0x006d2e00
fn_006d2e00_Tree::iterator fn_006d2e00_Tree::fn_006d2e00( iterator _P )
{
	_Nodeptr _X;
	_Nodeptr _Y = ( _P++ )._Mynode();
	_Nodeptr _Z = _Y;
	if ( _Left( _Y ) == _Nil )
		_X = _Right( _Y );
	else if ( _Right( _Y ) == _Nil )
		_X = _Left( _Y );
	else
		_Y = _Min( _Right( _Y ) ), _X = _Right( _Y );
	if ( _Y != _Z )
	{
		_Parent( _Left( _Z ) ) = _Y;
		_Left( _Y ) = _Left( _Z );
		if ( _Y == _Right( _Z ) )
			_Parent( _X ) = _Y;
		else
		{
			_Parent( _X ) = _Parent( _Y );
			_Left( _Parent( _Y ) ) = _X;
			_Right( _Y ) = _Right( _Z );
			_Parent( _Right( _Z ) ) = _Y;
		}
		if ( _Root() == _Z )
			_Root() = _Y;
		else if ( _Left( _Parent( _Z ) ) == _Z )
			_Left( _Parent( _Z ) ) = _Y;
		else
			_Right( _Parent( _Z ) ) = _Y;
		_Parent( _Y ) = _Parent( _Z );
		std::swap( _Color( _Y ), _Color( _Z ) );
		_Y = _Z;
	}
	else
	{
		_Parent( _X ) = _Parent( _Y );
		if ( _Root() == _Z )
			_Root() = _X;
		else if ( _Left( _Parent( _Z ) ) == _Z )
			_Left( _Parent( _Z ) ) = _X;
		else
			_Right( _Parent( _Z ) ) = _X;
		if ( _Lmost() != _Z )
			;
		else if ( _Right( _Z ) == _Nil )
			_Lmost() = _Parent( _Z );
		else
			_Lmost() = _Min( _X );
		if ( _Rmost() != _Z )
			;
		else if ( _Left( _Z ) == _Nil )
			_Rmost() = _Parent( _Z );
		else
			_Rmost() = _Max( _X );
	}
	if ( _Color( _Y ) == _Black )
	{
		for ( ; _X != _Root() && _Color( _X ) == _Black; )
			if ( _X == _Left( _Parent( _X ) ) )
			{
				_Nodeptr _W = _Right( _Parent( _X ) );
				if ( _Color( _W ) == _Red )
				{
					_Color( _W ) = _Black;
					_Color( _Parent( _X ) ) = _Red;
					_Lrotate( _Parent( _X ) );
					_W = _Right( _Parent( _X ) );
				}
				if ( _Color( _Left( _W ) ) == _Black && _Color( _Right( _W ) ) == _Black )
				{
					_Color( _W ) = _Red;
					_X = _Parent( _X );
				}
				else
				{
					if ( _Color( _Right( _W ) ) == _Black )
					{
						_Color( _Left( _W ) ) = _Black;
						_Color( _W ) = _Red;
						_Rrotate( _W );
						_W = _Right( _Parent( _X ) );
					}
					_Color( _W ) = _Color( _Parent( _X ) );
					_Color( _Parent( _X ) ) = _Black;
					_Color( _Right( _W ) ) = _Black;
					_Lrotate( _Parent( _X ) );
					break;
				}
			}
			else
			{
				_Nodeptr _W = _Left( _Parent( _X ) );
				if ( _Color( _W ) == _Red )
				{
					_Color( _W ) = _Black;
					_Color( _Parent( _X ) ) = _Red;
					_Rrotate( _Parent( _X ) );
					_W = _Left( _Parent( _X ) );
				}
				if ( _Color( _Right( _W ) ) == _Black && _Color( _Left( _W ) ) == _Black )
				{
					_Color( _W ) = _Red;
					_X = _Parent( _X );
				}
				else
				{
					if ( _Color( _Left( _W ) ) == _Black )
					{
						_Color( _Right( _W ) ) = _Black;
						_Color( _W ) = _Red;
						_Lrotate( _W );
						_W = _Left( _Parent( _X ) );
					}
					_Color( _W ) = _Color( _Parent( _X ) );
					_Color( _Parent( _X ) ) = _Black;
					_Color( _Left( _W ) ) = _Black;
					_Rrotate( _Parent( _X ) );
					break;
				}
			}
		_Color( _X ) = _Black;
	}
	_Destval( &_Value( _Y ) );
	_Freenode( _Y );
	--_Size;
	return ( _P );
}
