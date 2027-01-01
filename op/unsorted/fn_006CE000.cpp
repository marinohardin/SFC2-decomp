// Unit:      unsorted/fn_006CE000.cpp
// Functions: 0x006ce010 to 0x006cefc0, 22 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   network-release (harness/units.json)

#define WONAPI_RECVCRMSGOP_DTOR_DECLARED	// MATCH-ONLY: no copy of RecvCRMsgOp's destructor (0x006cf1c0) from here
#define WONAPI_VFTABLES_BY_ADDRESS	// MATCH-ONLY: see WONAPI__SocketOp.h
#include <winsock2.h>
#include <string.h>
#define WONAPI__SocketOp_LIBRARY_CONSTRUCTORS	// MATCH-ONLY: see WONAPI__SocketOp.h
#include "unsorted/WONAPI__RecvCRMsgOp.h"
#include "unsorted/fn_006cdde0_owner.h"
#include "unsorted/fn_006cdf80_owner.h"
#include "unsorted/fn_006e0520_owner.h"
#include "unsorted/WONAPI__AsyncSocket.h"
#define WONAPI_QUEUESOCKET_POLYMORPHIC	// MATCH-ONLY: see WONAPI__QueueSocket.h
#include "unsorted/WONAPI__BlockingSocket.h"
// HYPOTHESIS: ends a connection: a datagram socket is connected to the null address, and any
// other one, or one for which that fails, is closed (slot 1).
// FUNCTION: STARFLEETOP 0x006ce8c0
void fn_006cdf80_owner::fn_006ce8c0()
{
	fn_006cdde0_owner lock(&m_08);
	if (m_24 == 0)
	{
		fn_vfunction1();
	}
	else
	{
		sockaddr address;
		memset(&address, 0, sizeof(address));
		if (::connect(m_20, &address, sizeof(address)) != 0)
			fn_vfunction1();
	}
}

// HYPOTHESIS: closes the socket and forgets the connection.
// FUNCTION: STARFLEETOP 0x006ce960
void WONAPI::AsyncSocket::fn_006ce960()
{
	if (reinterpret_cast<fn_006cdf80_owner*>(this)->fn_006cdf80())
		::closesocket(field_20);
	field_20 = INVALID_SOCKET;
	field_3d = false;
}

// FUNCTION: STARFLEETOP 0x006ce990
WONAPI::BlockingSocket::BlockingSocket( long param_1 ) : WONAPI::QueueSocket( param_1 )
{
}

// MATCH-ONLY: not a function of the original, as fn_emit_006cdbe0 in unsorted/fn_006CDB50.cpp: the
// constructor makes VC6 emit the destructors of the headers here, and a function of this file after
// them puts the file's name back in the compiler's listing, by which the harness finds 0x006ce9b0.
void fn_emit_006ce9b0() {}

// FUNCTION: STARFLEETOP 0x006ce9b0
WONAPI::BlockingSocket* WONAPI::BlockingSocket::fn_006ce9b0()
{
	return new WONAPI::BlockingSocket( field_24 );
}

// FUNCTION: STARFLEETOP 0x006cea10 ??_GBlockingSocket@WONAPI@@UAEPAXI@Z

// FUNCTION: STARFLEETOP 0x006cea30 ??1BlockingSocket@WONAPI@@UAE@XZ

// MATCH-ONLY: an operation seen through slot 0 of its vftable, the deleting destructor. The
// original calls it with 1 and no test for null, which this compiler adds to a delete here.
class fn_006ceb80_slot
{
public:
	virtual void* fn_vfunction0(unsigned int flags);
};

// HYPOTHESIS: the reference that keeps an operation alive while it runs.
class fn_006ceb80_ref
{
public:
	fn_006ceb80_ref(fn_006e0520_owner* object)
	{
		// MATCH-ONLY: the local; without it the member is stored once on each path.
		fn_006e0520_owner* held = object ? (::InterlockedIncrement(&object->mRefCount), object) : 0;
		mPtr = held;
	}
	~fn_006ceb80_ref()
	{
		if (::InterlockedDecrement(&mPtr->mRefCount) <= 0)
			reinterpret_cast<fn_006ceb80_slot*>(mPtr)->fn_vfunction0(1);
	}
	fn_006e0520_owner* operator->() const { return mPtr; }

	fn_006e0520_owner* mPtr;
};

#include "unsorted/fn_006cee90_ref.h"
// The class is in the header above; empty lines keep the line numbers.


















#include "unsorted/fn_006cefc0_ref.h"
// The class is in the header above; empty lines keep the line numbers.















#include "unsorted/fn_006ceb80_owner.h"
// The class is in the header above; empty lines keep the line numbers.










// HYPOTHESIS: connects to the address and gives the operation's result. The operation
// (WONAPI::AsyncOp) and fn_006e0520_owner are one class under two names.
// FUNCTION: STARFLEETOP 0x006ceb80
int fn_006ceb80_owner::fn_006ceb80(const fn_006cf290_object& address, int a2)
{
	fn_006ceb80_ref op(reinterpret_cast<fn_006e0520_owner*>(new WONAPI::ConnectOp(address, this)));
	op->fn_006e0900(a2);
	return op->m30;
}

// HYPOTHESIS: sends the data and gives the operation's result.
// FUNCTION: STARFLEETOP 0x006cec70
int fn_006ceb80_owner::fn_006cec70(fn_0046de63_object* data, int a2)
{
	fn_006ceb80_ref op(reinterpret_cast<fn_006e0520_owner*>(new WONAPI::SendBytesOp(data, this)));
	op->fn_006e0900(a2);
	return op->m30;
}

#include "unsorted/fn_006ced70_owner.h"
// The class is in the header above; empty lines keep the line numbers.








// FUNCTION: STARFLEETOP 0x006ced70
WONAPI::SmartPtr< fn_0046de63_Object > fn_006ced70_owner::fn_006ced70()
{
	return field_68;
}

// HYPOTHESIS: sends the data as a message and gives the operation's result.
// FUNCTION: STARFLEETOP 0x006cedb0
int fn_006ceb80_owner::fn_006cedb0(fn_0046de63_object* data, int a2)
{
	fn_006ceb80_ref op(reinterpret_cast<fn_006e0520_owner*>(new WONAPI::SendMsgOp(data, this)));
	op->fn_006e0900(a2);
	return op->m30;
}

// HYPOTHESIS: receives a message into data and gives the operation's result.
// FUNCTION: STARFLEETOP 0x006cee90
int fn_006ceb80_owner::fn_006cee90(fn_006cee90_ref& data, int a2)
{
	fn_006ceb80_ref op(reinterpret_cast<fn_006e0520_owner*>(new WONAPI::RecvMsgOp(0, this)));
	if ((unsigned char)op->fn_006e0900(a2))
		data = reinterpret_cast<WONAPI::RecvMsgOp*>(op.mPtr)->fn_005d86d8().get();
	return op->m30;
}

// HYPOTHESIS: as 0x006cee90, with the operation RecvCRMsgOp, which fn_006ced70_owner is.
// FUNCTION: STARFLEETOP 0x006cefc0
int fn_006ceb80_owner::fn_006cefc0(fn_006cefc0_ref& data, int a2)
{
	fn_006ceb80_ref op(reinterpret_cast<fn_006e0520_owner*>(new WONAPI::RecvCRMsgOp(reinterpret_cast<long>(this))));
	if ((unsigned char)op->fn_006e0900(a2))
		data = reinterpret_cast<fn_006ced70_owner*>(op.mPtr)->fn_006ced70().get();
	return op->m30;
}
