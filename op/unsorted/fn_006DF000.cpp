// Unit:      unsorted/fn_006DF000.cpp
// Functions: 0x006df122 to 0x006dff00, 19 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   network-release (harness/units.json)

#define WONAPI_VFTABLES_BY_ADDRESS	// MATCH-ONLY: see WONAPI__SocketOp.h
#include <windows.h>
#include <list>
#include <map>
#include <memory>
#define WONAPI_SOCKETOP_DTOR_DECLARED
#define WONAPI_SENDMSGOP_INLINE_CONSTRUCTOR
#include "unsorted/WONAPI__SocketOp.h"
#include "unsorted/WONAPI__QueueSocket.h"
#include "unsorted/fn_006cdd20_owner.h"
#include "unsorted/fn_006cf290_object.h"
#include "unsorted/fn_006de3a0_owner.h"
#include "unsorted/fn_006de910_owner.h"
#include "unsorted/fn_006e19b0_object.h"
#include "unsorted/fn_006deec0_owner.h"
#include "unsorted/fn_006e0520_owner.h"

#include "unsorted/fn_006e7f40_ref.h"
#include "unsorted/WONAPI__BlockingSocket.h"
#include "unsorted/fn_006d4b60_owner.h"
#include "unsorted/WONAPI__AsyncOpWithTracker.h"




























#include "unsorted/fn_006e1280_owner.h"






// Connects to the next address of the list until one answers or the time is up.
// FUNCTION: STARFLEETOP 0x006df130
bool fn_006de910_owner::fn_006df130()
{
	typedef std::list< fn_006cf290_object > iAddresses;

	if (m_30 != 100000)
		return false;
	unsigned long left = 1;
	while (left > 0) {
		reinterpret_cast<fn_006e1280_owner*>(m_3c)->fn_006e1280();
		fn_vfunction6();
		fn_006e7f40_ref& socket = reinterpret_cast<fn_006e7f40_ref&>(m_80);
		if (socket.mPtr) {
			reinterpret_cast<fn_006d03e0_object*>(socket.mPtr)->vfunction2();
			socket.fn_006e7f40(0);
		}
		if (reinterpret_cast<iAddresses::iterator&>(m_a8) != reinterpret_cast<iAddresses&>(m_9c).begin() && !m_b1 && m_d0.mPtr)
			reinterpret_cast<fn_006de3a0_owner*>(m_d0.mPtr)->fn_006de710(*(const fn_006cf290_object*)m_b4);
		if (reinterpret_cast<iAddresses::iterator&>(m_a8) == reinterpret_cast<iAddresses&>(m_9c).end()) {
			((fn_006e0520_owner*)this)->fn_006e0530(0x186d1);
			return false;
		}
		socket.set(reinterpret_cast<fn_006e0520_owner*>(new WONAPI::BlockingSocket(0)));
		reinterpret_cast<fn_006cdd20_owner*>(socket.mPtr)->fn_006cdd20(m_8c);
		*(fn_006cf290_object*)m_b4 = *reinterpret_cast<iAddresses::iterator&>(m_a8);
		bool again = m_b0;
		m_b0 = false;
		m_b1 = false;
		++reinterpret_cast<iAddresses::iterator&>(m_a8);
		if (!again && m_88 == 1)
			m_ac = m_84->fn_006d54d0(m_b4).get();
		else
			m_ac = 0;
		if (m_ac.get() == 0 && m_88 != 0) {
			if (fn_006ded20())
				return true;
			if (m_30 != 100000)
				return false;
		} else if (fn_006debc0())
			return true;
		left = ((fn_006e0520_owner*)this)->fn_006e0920();
	}
	((fn_006e0520_owner*)this)->fn_006e0530(0x186a1);
	return false;
}

// Sends the messages that the operation's own step makes, then starts to receive the answer.
// FUNCTION: STARFLEETOP 0x006df3b0
int fn_006de910_owner::fn_006df3b0()
{
	int result = 0;
	while (result != 0x186d6) {
		result = fn_vfunction4();
		if (result != 0x186d5 && result != 0x186d6)
			return result;
		if (m_2c == 1) {
			WONAPI::SendMsgOp* op = new WONAPI::SendMsgOp(m_d4, 0);
			((fn_006deec0_owner*)this)->fn_006deec0(reinterpret_cast<int>(op), fn_006de970());
		} else {
			fn_0046de63_object* message = m_d4;
			WONAPI::BlockingSocket* socket = reinterpret_cast<WONAPI::BlockingSocket*>(m_80);
			if (socket->fn_006cedb0(message, fn_006de970()) != 0)
				return 0x186d4;
		}
	}
	if (m_2c == 1) {
		WONAPI::RecvMsgOp* op = new WONAPI::RecvMsgOp(0, 0);
		((fn_006deec0_owner*)this)->fn_006deec0(reinterpret_cast<int>(op), fn_006de9a0());
	}
	return 0x186d6;
}

// HYPOTHESIS: the data and the size of a message that may be missing, as SendBytesOp's constructor
// reads them. 0x006df560 tests the pointer again for each, which only inline calls give.
static inline const void* fn_006df560_data(const fn_0046de63_object* message)
{
	return message ? reinterpret_cast<const void*>(message->m08) : 0;
}

static inline long fn_006df560_size(const fn_0046de63_object* message)
{
	return message ? message->m0c : 0;
}

// Tells whether the message received holds the numbers 1 and 15; the operation then goes back to
// the address it has just tried.
// FUNCTION: STARFLEETOP 0x006df560
bool fn_006de910_owner::fn_006df560()
{
	if (!m_b0 || !m_d8 || (unsigned long)fn_006df560_size(m_d8) < 10)
		return false;
	try {
		WONAPI::fn_006e16c0_object reader(fn_006df560_data(m_d8), fn_006df560_size(m_d8));
		unsigned long first = reinterpret_cast<fn_006e19b0_object&>(reader).fn_006e19d0();
		unsigned long second = reinterpret_cast<fn_006e19b0_object&>(reader).fn_006e19d0();
		if (first == 1 && second == 15) {
			m_b1 = true;
			--reinterpret_cast<std::list< fn_006cf290_object >::iterator&>(m_a8);
			return true;
		}
	} catch (...) {
	}
	return false;
}

// Receives messages until the operation's own step has what it needs.
// FUNCTION: STARFLEETOP 0x006df630
int fn_006de910_owner::fn_006df630()
{
	while (true) {
		WONAPI::BlockingSocket* socket = reinterpret_cast<WONAPI::BlockingSocket*>(m_80);
		int error = socket->fn_006cee90(&m_d8, fn_006de9a0());
		if (error != 0)
			return 0x186d4;
		if (fn_006df560())
			return 0x186d7;
		try {
			int result = fn_vfunction5();
			if (result != 0x186d6)
				return result;
		} catch (...) {
			return 0x186d4;
		}
	}
}

// Runs the request: takes the addresses, connects to one after another, and sends and receives until
// the operation's own steps have ended or the time is up.
// HYPOTHESIS: this class and fn_006de910_owner are the same object; the members read here are declared
// on the second.
// FUNCTION: STARFLEETOP 0x006df6d0
void WONAPI::ServerRequestOp::fn_006df6d0()
{
	typedef std::list< fn_006cf290_object > iAddresses;

	fn_006de910_owner* owner = reinterpret_cast<fn_006de910_owner*>(this);
	owner->m_cc = 0x186a4;
	if (owner->m_d0.mPtr)
		reinterpret_cast<fn_006de3a0_owner*>(owner->m_d0.mPtr)->fn_006de4b0(reinterpret_cast<iAddresses&>(owner->m_9c));
	if (reinterpret_cast<iAddresses&>(owner->m_9c).empty()) {
		fn_006e0530(0x186d2);
		return;
	}
	reinterpret_cast<iAddresses::iterator&>(owner->m_a8) = reinterpret_cast<iAddresses&>(owner->m_9c).begin();
	owner->m_b0 = false;
	owner->m_b1 = false;
	if (owner->m_88 != 0 && !owner->m_84) {
		fn_006e0530(0x186d3);
		return;
	}
	if (m2c == 1) {
		owner->fn_006df130();
		return;
	}
	while (owner->fn_006df130()) {
		while (true) {
			int result;
			do
				result = owner->fn_006df3b0();
			while (result == 0x186d5);
			if (result == 0x186d4)
				break;
			do
				result = owner->fn_006df630();
			while (result == 0x186d6);
			if (result == 0x186d4 || result == 0x186d7)
				break;
			if (result != 0x186d5) {
				owner->fn_006deb50(result);
				return;
			}
		}
		if (fn_006e0920() <= 0) {
			fn_006e0530(0x186a1);
			return;
		}
	}
}

// HYPOTHESIS: ends the request: tells the socket at +0x80 to close, then drops it and the pointer
// at +0xac. The classes they point at are those 0x006df130 gives them.
// FUNCTION: STARFLEETOP 0x006df7d0
void WONAPI::ServerRequestOp::fn_006df7d0()
{
	reinterpret_cast<WONAPI::AsyncOpWithTracker*>(this)->fn_006e1580();
	fn_006d4b60_ref<fn_006d03e0_object>& socket = reinterpret_cast<fn_006d4b60_ref<fn_006d03e0_object>&>(field_80);
	if (socket.get()) {
		socket.get()->vfunction2();
		socket.clear();
	}
	reinterpret_cast<fn_006d4b60_ref<fn_0046de63_Object>&>(field_ac).clear();
}

// The library's erase and insert (<list>), as 0x006df850 expands them.
// MATCH-ONLY: _Buynode, _Freenode and _Construct spelled out, so that VC6 expands every call.
class fn_006df850_list : public std::list< fn_006cf290_object >
{
public:
	iterator fn_erase( iterator _P )
	{
		_Nodeptr _S = (_P++)._Mynode();
		_Acc::_Next( _Acc::_Prev( _S ) ) = _Acc::_Next( _S );
		_Acc::_Prev( _Acc::_Next( _S ) ) = _Acc::_Prev( _S );
		operator delete( _S );
		--_Size;
		return ( _P );
	}
	iterator fn_erase( iterator _F, iterator _L )
	{
		while (_F != _L)
			fn_erase( _F++ );
		return ( _F );
	}
	iterator fn_insert( iterator _P, const fn_006cf290_object& _X )
	{
		_Nodeptr _S = _P._Mynode();
		_Nodeptr _Parg = _Acc::_Prev( _S );
		_Nodeptr _N = (_Nodeptr)allocator._Charalloc( 1 * sizeof( _Node ) );
		_Acc::_Next( _N ) = _S;
		_Acc::_Prev( _N ) = _Parg != 0 ? _Parg : _N;
		_Acc::_Prev( _S ) = _N;
		_S = _Acc::_Prev( _S );
		_Acc::_Next( _Acc::_Prev( _S ) ) = _S;
		new( (void*)&_Acc::_Value( _S ) ) fn_006cf290_object( _X );
		++_Size;
		return ( iterator( _S ) );
	}
	void fn_insert( iterator _P, const_iterator _F, const_iterator _L )
	{
		for (; _F != _L; ++_F)
			fn_insert( _P, *_F );
	}
};

// The library's std::list assignment, for the list of addresses.
// MATCH-ONLY: the library's body written as a specialization, so that it has source lines; the
// step of _F1 before the copy gives the original's order of loads.
// FUNCTION: STARFLEETOP 0x006df850
template<> std::list< fn_006cf290_object >& std::list< fn_006cf290_object >::operator=( const std::list< fn_006cf290_object >& _X )
{
	if (this != &_X) {
		iterator _F1 = begin();
		iterator _L1 = end();
		const_iterator _F2 = _X.begin();
		const_iterator _L2 = _X.end();
		for (; _F1 != _L1 && _F2 != _L2; ++_F2) {
			fn_006cf290_object& _V = *_F1;
			++_F1;
			_V = *_F2;
		}
		((fn_006df850_list*)this)->fn_erase( _F1, _L1 );
		((fn_006df850_list*)this)->fn_insert( _L1, _F2, _L2 );
	}
	return (*this);
}

// MATCH-ONLY: never called; taking the address makes VC6 emit the function above.
void fn_006df850_use( std::list< fn_006cf290_object >& list )
{
	std::list< fn_006cf290_object >& (std::list< fn_006cf290_object >::*p)( const std::list< fn_006cf290_object >& ) = &std::list< fn_006cf290_object >::operator=;
	(list.*p)( list );
}

// HYPOTHESIS: a library vector whose elements need no destruction; its class is not known.
class fn_006df920_vector
{
public:
	void fn_006df920();

	char	m_allocator;
	void*	m_first;
	void*	m_last;
	void*	m_end;
};

// HYPOTHESIS: the vector's release of its storage.
// FUNCTION: STARFLEETOP 0x006df920
void fn_006df920_vector::fn_006df920()
{
	operator delete(m_first);
	m_first = 0;
	m_last = 0;
	m_end = 0;
}

#include <set>

#include "unsorted/fn_006cf780_object.h"

// HYPOTHESIS: the 24-byte value that 0x006e0270 copies; it starts with the object whose six bytes
// 0x006cf780 compares. Its class is not known.
struct fn_006e0270_Value
{
	fn_006cf780_object	m_key;
	long				m_08[4];
};

// HYPOTHESIS: the library's _Construct(pointer, value) for that value.
void fn_006e0270(void* dest, const void* src);

inline bool operator<( const fn_006e0270_Value& left, const fn_006e0270_Value& right )
{
	return left.m_key.fn_006cf780( right.m_key );
}

typedef std::set<fn_006e0270_Value>::_Imp fn_006dff00_tree;

// MATCH-ONLY: declared here, because the insert below calls it before its body.
template<> fn_006dff00_tree::iterator fn_006dff00_tree::_Insert( _Nodeptr _X, _Nodeptr _Y, const fn_006e0270_Value& _V );	// 0x006dff00

#include "Common/DataStore/Streamable.h"

// MATCH-ONLY: the tree under whose name the symbol table has the node's making (0x006fa190) and the
// iterator's step back (0x006e01c0) that the original shares; declared as specializations, so that
// this unit calls them and emits no copy.
typedef std::map<const type_info*, nDataStore::tStreamable::tObjectIDInfo>::_Imp fn_006fa190_tree;
template<> fn_006fa190_tree::_Nodeptr fn_006fa190_tree::_Buynode( _Nodeptr _Parg, char _Carg );	// 0x006fa190
template<> void fn_006fa190_tree::iterator::_Dec();	// 0x006e01c0

struct fn_006fa190_open : public fn_006fa190_tree
{
	__forceinline void* fn_buyNode( void* _Parg, char _Carg ) { return ( _Buynode( (_Nodeptr)_Parg, _Carg ) ); }
};

#include "unsorted/fn_00556ae8_tree.h"
#include "unsorted/fn_00558136_tree.h"

// The library's insert of one value (<xtree>), as 0x006df940 expands it.
// MATCH-ONLY: fn_insertHere is _Insert again, with the shared copies of _Buynode and of the two
// rotations (0x00556fd0, 0x00558526) called by their names; 0x006df940 expands the first of its
// three insert steps and calls 0x006dff00 for the others.
struct fn_006df940_open : public fn_006dff00_tree
{
	// The set's own key function, which is not visible here.
	struct _Kfn
	{
		const fn_006e0270_Value& operator()( const fn_006e0270_Value& _X ) const { return ( _X ); }
	};
	__forceinline void _Lrotate( _Nodeptr _X ) { ( (fn_00556ae8_tree*)this )->fn_00556fd0( (fn_00556ae8_tree::node*)_X ); }
	__forceinline void _Rrotate( _Nodeptr _X ) { ( (fn_00558136_tree*)this )->fn_00558526( (fn_00558136_tree::node*)_X ); }
	iterator fn_insertHere(_Nodeptr _X, _Nodeptr _Y, const fn_006e0270_Value& _V )
	{
		_Nodeptr _Z = (_Nodeptr)( (fn_006fa190_open*)this )->fn_buyNode( _Y, _Red );
		_Left( _Z ) = _Nil, _Right( _Z ) = _Nil;
		fn_006e0270( &_Value( _Z ), &_V );
		++_Size;
		if ( _Y == _Head || _X != _Nil || key_compare( _Kfn()( _V ), _Key( _Y ) ) )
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
						_Lrotate( _X );
					}
					_Color( _Parent( _X ) ) = _Black;
					_Color( _Parent( _Parent( _X ) ) ) = _Red;
					_Rrotate( _Parent( _Parent( _X ) ) );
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
						_Rrotate( _X );
					}
					_Color( _Parent( _X ) ) = _Black;
					_Color( _Parent( _Parent( _X ) ) ) = _Red;
					_Lrotate( _Parent( _Parent( _X ) ) );
				}
			}
		_Color( _Root() ) = _Black;
		return ( iterator( _Z ) );
	}
	__forceinline static fn_006df940_tree::_Pairib fn_pair( const iterator& _P, bool _Ans )
	{
		return ( fn_006df940_tree::_Pairib( (const fn_006df940_tree::iterator&)_P, _Ans ) );
	}
	__forceinline fn_006df940_tree::_Pairib fn_insert( const fn_006e0270_Value& _V )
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
			return ( fn_pair( fn_insertHere( _X, _Y, _V ), true ) );
		iterator _P = iterator( _Y );
		if ( !_Ans )
			;
		else if ( _P == begin() )
			return ( fn_pair( _Insert( _X, _Y, _V ), true ) );
		else
			( (fn_006fa190_tree::iterator*)&_P )->_Dec();
		if ( key_compare( _Key( _P._Mynode() ), _Kfn()( _V ) ) )
			return ( fn_pair( _Insert( _X, _Y, _V ), true ) );
		return ( fn_pair( _P, false ) );
	}
};

// HYPOTHESIS: the insert of the map from an address to its place in the list; its tree is the one of
// 0x006dff00.
// FUNCTION: STARFLEETOP 0x006df940
fn_006df940_tree::_Pairib fn_006df940_tree::fn_006df940( const value_type& value )
{
	return ( ( (fn_006df940_open*)this )->fn_insert( (const fn_006e0270_Value&)value ) );
}

// The library's find (<xtree>) for the same tree.
struct fn_006dfb90_open : public fn_006dff00_tree
{
	typedef fn_006df940_tree::place place;
	typedef fn_006df940_tree::node node;

	place fn_end() { return ( place( (node*)_Head ) ); }
	_Nodeptr fn_lbound( const fn_006e0270_Value& _Kv ) const
	{
		_Nodeptr _X = _Root();
		_Nodeptr _Y = _Head;
		while ( _X != _Nil )
			if ( key_compare( _Key( _X ), _Kv ) )
				_X = _Right( _X );
			else
				_Y = _X, _X = _Left( _X );
		return ( _Y );
	}
	place fn_lowerBound( const fn_006e0270_Value& _Kv ) { return ( place( (node*)fn_lbound( _Kv ) ) ); }
	place fn_find( const fn_006e0270_Value& _Kv )
	{
		place _P = fn_lowerBound( _Kv );
		return ( _P._Ptr == fn_end()._Ptr || key_compare( _Kv, _Key( (_Nodeptr)_P._Ptr ) ) ? fn_end() : _P );
	}
};

// HYPOTHESIS: the find of the map from an address to its place in the list.
// FUNCTION: STARFLEETOP 0x006dfb90
fn_006df940_tree::place fn_006df940_tree::fn_006dfb90( const fn_006cf290_object& key )
{
	return ( ( (fn_006dfb90_open*)this )->fn_find( (const fn_006e0270_Value&)key ) );
}

// The class is in this header; empty lines keep the line numbers.
#include "unsorted/fn_006dfc10_vector.h"


















// HYPOTHESIS: the vector's capacity() (end - first) in the ternary form.
// FUNCTION: STARFLEETOP 0x006dfc10
int fn_006dfc10_vector::fn_006dfc10()
{
	return (m_first == 0 ? 0 : m_end - m_first);
}




// MATCH-ONLY: the library functions the insert below calls, by the names the symbol table has for the
// copies the original shares; whole-class specializations that only declare, as in
// unsorted/fn_0067aef0_vector.h, so that VC6 calls them and emits none.
class tCoopThread;
namespace CryptoPP { struct EC2NPoint; }
namespace std
{
template<> class vector< CryptoPP::EC2NPoint > { public: unsigned int size() const; };	// 0x0067c710
template<> class vector< fn_006cf290_object >
{
public:
	typedef fn_006cf290_object* iterator;
	typedef unsigned int size_type;

	iterator insert( iterator _P, const fn_006cf290_object& _X );	// 0x006dfc40

protected:
	void _Ufill( iterator _F, size_type _N, const fn_006cf290_object& _X );	// 0x006e0220
};
template<> class vector< tCoopThread* >
{
public:
	typedef tCoopThread** iterator;

protected:
	void _Destroy( iterator _F, iterator _L );	// 0x006dfe40
};
template<> void _Construct( fn_006cf290_object* _P, const fn_006cf290_object& _V );	// 0x006e0250
}
typedef std::vector< fn_006cf290_object > fn_006dfc40_addresses;
typedef std::vector< tCoopThread* > fn_006dfc40_pointers;

struct fn_006dfc40_fill : public fn_006dfc40_addresses
{
	void fillRange( void* _F, unsigned int _N, const void* _X ) { _Ufill( (iterator)_F, _N, *(const fn_006cf290_object*)_X ); }
};
struct fn_006dfc40_destroy : public fn_006dfc40_pointers
{
	void destroyRange( void* _F, void* _L ) { _Destroy( (iterator)_F, (iterator)_L ); }
};

// The library's insert of one value and of _M values (<vector>), as 0x006dfc40 expands them.
// MATCH-ONLY: on the vector of 0x14-byte elements by which the unit knows its copy of a range
// (0x006dfe50). The first _Ucopy, the first _Ufill and all but the last size() are expanded.
struct fn_006dfc40_open : public fn_006dfc10_vector
{
	typedef fn_006dfc10_elem* iterator;
	typedef unsigned int size_type;

	__forceinline size_type fn_size() const { return ( m_first == 0 ? 0 : m_last - m_first ); }
	__forceinline static void fn_construct( iterator _P, const fn_006dfc10_elem& _X )
	{
		std::_Construct( (fn_006cf290_object*)_P, (const fn_006cf290_object&)_X );
	}
	__forceinline static iterator fn_ucopy( iterator _F, iterator _L, iterator _P )
	{
		for ( ; _F != _L; ++_P, ++_F )
			fn_construct( _P, *_F );
		return ( _P );
	}
	__forceinline static void fn_ufill( iterator _F, size_type _N, const fn_006dfc10_elem& _X )
	{
		for ( ; 0 < _N; --_N, ++_F )
			fn_construct( _F, _X );
	}
	__forceinline void fn_insert( iterator _P, size_type _M, const fn_006dfc10_elem& _X )
	{
		if ( m_end - m_last < _M )
		{
			size_type _N = fn_size() + ( _M < fn_size() ? fn_size() : _M );
			iterator _S = std::_Allocate( (ptrdiff_t)_N, (fn_006dfc10_elem*)0 );
			iterator _Q = fn_ucopy( m_first, _P, _S );
			fn_ufill( _Q, _M, _X );
			fn_006dfe50( _P, m_last, _Q + _M );
			( (fn_006dfc40_destroy*)this )->destroyRange( m_first, m_last );
			operator delete( m_first );
			m_end = _S + _N;
			m_last = _S + ( (std::vector< CryptoPP::EC2NPoint >*)this )->size() + _M;
			m_first = _S;
		}
		else if ( m_last - _P < _M )
		{
			fn_006dfe50( _P, m_last, _P + _M );
			( (fn_006dfc40_fill*)this )->fillRange( m_last, _M - ( m_last - _P ), &_X );
			std::fill( _P, m_last, _X );
			m_last += _M;
		}
		else if ( 0 < _M )
		{
			fn_006dfe50( m_last - _M, m_last, m_last );
			std::copy_backward( _P, m_last - _M, m_last );
			std::fill( _P, _P + _M, _X );
			m_last += _M;
		}
	}
	__forceinline iterator fn_insert( iterator _P, const fn_006dfc10_elem& _X )
	{
		size_type _O = _P - m_first;
		fn_insert( _P, 1, _X );
		return ( m_first + _O );
	}
};

// FUNCTION: STARFLEETOP 0x006dfc40
template<> inline std::vector< fn_006cf290_object >::iterator std::vector< fn_006cf290_object >::insert( iterator _P, const fn_006cf290_object& _X )
{
	return ( (iterator)( (fn_006dfc40_open*)this )->fn_insert( (fn_006dfc10_elem*)_P, (const fn_006dfc10_elem&)_X ) );
}

// The library's _Destroy (<vector>), which does nothing for plain values: one body for every such
// vector.
// MATCH-ONLY: written as a specialization so that the claim has a line in this unit.
namespace std
{
template<> inline void vector< unsigned short >::_Destroy( iterator _F, iterator _L );

// FUNCTION: STARFLEETOP 0x006dfe40
template<> inline void vector< unsigned short >::_Destroy( iterator _F, iterator _L )
{
	for (; _F != _L; ++_F)
		allocator.destroy(_F);
}
}

// MATCH-ONLY: never called; makes VC6 emit the member above.
struct fn_006dfe40_words : public std::vector< unsigned short >
{
	static void fn_emit_006dfe40( std::vector< unsigned short >* words );
};

void fn_006dfe40_words::fn_emit_006dfe40( std::vector< unsigned short >* words )
{
	void (std::vector< unsigned short >::*destroy)( unsigned short*, unsigned short* ) = &fn_006dfe40_words::_Destroy;

	( words->*destroy )( 0, 0 );
}

// HYPOTHESIS: the same vector's copy of a range into raw storage (the library's _Ucopy), which
// returns the end of what it made: the original holds dest in eax, the return register.
// FUNCTION: STARFLEETOP 0x006dfe50
fn_006dfc10_elem* fn_006dfc10_vector::fn_006dfe50(const fn_006dfc10_elem* first, const fn_006dfc10_elem* last,
	fn_006dfc10_elem* dest)
{
	for (; first != last; ++dest, ++first)
		std::_Construct(dest, *first);
	return dest;
}

#include "unsorted/fn_006dfe90_map.h"

// FUNCTION: STARFLEETOP 0x006dfe90
fn_006dfe90_map::fn_006dfe90_map(const std::less<unsigned long>& pred, const std::allocator<unsigned long>& al)
	: fn_006dfe90_base(pred, false, al)
{
}

// The library's tree insert step (link and rebalance, <xtree>).
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x006dff00
template<> fn_006dff00_tree::iterator fn_006dff00_tree::_Insert( _Nodeptr _X, _Nodeptr _Y, const fn_006e0270_Value& _V )
{
	_Nodeptr _Z = _Buynode( _Y, _Red );
	_Left( _Z ) = _Nil, _Right( _Z ) = _Nil;
	fn_006e0270( &_Value( _Z ), &_V );
	++_Size;
	if ( _Y == _Head || _X != _Nil || key_compare( _Kfn()( _V ), _Key( _Y ) ) )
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
					_Lrotate( _X );
				}
				_Color( _Parent( _X ) ) = _Black;
				_Color( _Parent( _Parent( _X ) ) ) = _Red;
				_Rrotate( _Parent( _Parent( _X ) ) );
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
					_Rrotate( _X );
				}
				_Color( _Parent( _X ) ) = _Black;
				_Color( _Parent( _Parent( _X ) ) ) = _Red;
				_Lrotate( _Parent( _Parent( _X ) ) );
			}
		}
	_Color( _Root() ) = _Black;
	return ( iterator( _Z ) );
}

// MATCH-ONLY: never called; makes VC6 emit the specialization above out of line.
struct fn_006dff00_open : public fn_006dff00_tree
{
	void fn_006dff00_use( const fn_006e0270_Value& value );
};

#pragma inline_depth( 0 )
void fn_006dff00_open::fn_006dff00_use( const fn_006e0270_Value& value )
{
	_Insert( _Nil, _Head, value );
}
#pragma inline_depth()

// MATCH-ONLY: makes VC6 emit the insert, which is inline as every other unit has it, out of line.
#pragma inline_depth( 0 )
void fn_emit_006dfc40( std::vector< fn_006cf290_object >& addresses, const fn_006cf290_object& address ) { addresses.insert( 0, address ); }
#pragma inline_depth()
