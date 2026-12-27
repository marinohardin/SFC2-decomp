// Unit:      unsorted/fn_006DF000.cpp
// Functions: 0x006df122 to 0x006dff00, 19 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <windows.h>
#include <list>

#define WONAPI_SENDMSGOP_INLINE_CONSTRUCTOR
#include "unsorted/WONAPI__SocketOp.h"
#include "unsorted/WONAPI__QueueSocket.h"
#include "unsorted/fn_006cdd20_owner.h"
#include "unsorted/fn_006cf290_object.h"
#include "unsorted/fn_006de3a0_owner.h"
#include "unsorted/fn_006de910_owner.h"
#include "unsorted/fn_006deec0_owner.h"
#include "unsorted/fn_006e0520_owner.h"

// Name from the symbol evidence for 0x006ce990; 0x006df130 allocates 0x70 bytes.
// HYPOTHESIS: the base, as QueueSocket's, the parameter's type and that 0x006cedb0 is a member.
namespace WONAPI { class BlockingSocket : public fn_0046de63_object
	{
	public:
		BlockingSocket( long param_1 );	// 0x006ce990
		int fn_006cedb0( fn_0046de63_object* message, unsigned int timeout );	// 0 when it succeeds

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
