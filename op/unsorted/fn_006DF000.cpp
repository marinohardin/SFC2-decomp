// Unit:      unsorted/fn_006DF000.cpp
// Functions: 0x006df122 to 0x006dff00, 19 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <windows.h>
#include <list>
#include <map>
#include <memory>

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

// Name from the symbol evidence for 0x006ce990; 0x006df130 allocates 0x70 bytes.
// HYPOTHESIS: the base, as QueueSocket's, the parameter's type and that 0x006cedb0 is a member.
namespace WONAPI { class BlockingSocket : public fn_0046de63_object
	{
	public:
		BlockingSocket( long param_1 );	// 0x006ce990
		int fn_006cedb0( fn_0046de63_object* message, unsigned int timeout );	// 0 when it succeeds
		int fn_006cee90( fn_0046de63_object** message, unsigned int timeout );	// 0 when it succeeds

	private:
		char field_10[ 0x70 - 0x10 ];
	};
}

// HYPOTHESIS: the operation's counted pointer to its socket. 0x006df130 calls the assignment at
// 0x006e7f40 to clear it and expands the same body to set it.
class fn_006e7f40_ref
{
public:
	void fn_006e7f40( WONAPI::BlockingSocket* socket );
	void set( WONAPI::BlockingSocket* socket )
	{
		if( mPtr != socket )
		{
			if( mPtr )
				reinterpret_cast< fn_0046de63_Object* >( mPtr )->fn_0046de63();
			mPtr = socket ? ( ::InterlockedIncrement( &socket->m04 ), socket ) : 0;
		}
	}

	WONAPI::BlockingSocket* mPtr;
};

// HYPOTHESIS: the object at +0x3c of the operation; only the call is known.
class fn_006e1280_owner
{
public:
	void fn_006e1280();
};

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
		socket.set(new WONAPI::BlockingSocket(0));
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
// HYPOTHESIS: the same instructions; not exact only because the original loads the argument before
// it saves ebx and this build after.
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

// HYPOTHESIS: a library vector of 0x14-byte elements; the element is not known.
class fn_006dfc10_elem
{
public:
	char	pad00[0x14];
};

class fn_006dfc10_vector
{
public:
	int fn_006dfc10();
	void fn_006dfe50(const fn_006dfc10_elem* first, const fn_006dfc10_elem* last,
		fn_006dfc10_elem* dest);

	char				m_allocator;
	fn_006dfc10_elem*	m_first;
	fn_006dfc10_elem*	m_last;
	fn_006dfc10_elem*	m_end;
};

// HYPOTHESIS: the vector's capacity() (end - first) in the ternary form.
// FUNCTION: STARFLEETOP 0x006dfc10
int fn_006dfc10_vector::fn_006dfc10()
{
	return (m_first == 0 ? 0 : m_end - m_first);
}

// HYPOTHESIS: the same vector's copy of a range into raw storage (the library's _Ucopy). Not exact:
// the original keeps the first source pointer in edx and loads dest into eax before it saves ebx.
// FUNCTION: STARFLEETOP 0x006dfe50
void fn_006dfc10_vector::fn_006dfe50(const fn_006dfc10_elem* first, const fn_006dfc10_elem* last,
	fn_006dfc10_elem* dest)
{
	for (; first != last; ++dest, ++first)
		std::_Construct(dest, *first);
}

// HYPOTHESIS: the constructor of a std::map with 8-byte values; its key and value types are not
// known, so it is written on a stand-in's map.
// HYPOTHESIS: not exact only because the original saves edi one instruction later.
typedef std::map<unsigned long, unsigned long>::_Imp fn_006dfe90_base;

class fn_006dfe90_map : public fn_006dfe90_base
{
public:
	fn_006dfe90_map(const std::less<unsigned long>& pred, const std::allocator<unsigned long>& al);
};

// FUNCTION: STARFLEETOP 0x006dfe90
fn_006dfe90_map::fn_006dfe90_map(const std::less<unsigned long>& pred, const std::allocator<unsigned long>& al)
	: fn_006dfe90_base(pred, false, al)
{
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

// The library's tree insert step (link and rebalance, <xtree>).
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// HYPOTHESIS: not exact in one place only, as 0x006dd980 and 0x006ddbd0: the original pushes the
// node size before it copies this to esi, VC6 here after. The same with a plain operator new, as an
// inline specialization and as a member of a class template.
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
