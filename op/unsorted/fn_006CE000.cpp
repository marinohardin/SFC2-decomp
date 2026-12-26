// Unit:      unsorted/fn_006CE000.cpp
// Functions: 0x006ce010 to 0x006cefc0, 22 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <winsock2.h>
#include <string.h>
#define WONAPI__SocketOp_LIBRARY_CONSTRUCTORS	// MATCH-ONLY: see WONAPI__SocketOp.h
#include "unsorted/WONAPI__SocketOp.h"
#include "unsorted/fn_006cdde0_owner.h"
#include "unsorted/fn_006cdf80_owner.h"
#include "unsorted/fn_006e0520_owner.h"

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

// HYPOTHESIS: the caller's counted pointer that receives the data.
// MATCH-ONLY: two classes for what is surely one: 0x006cee90 expands the release of the old object
// and 0x006cefc0 calls it (0x0046de63, whose body is in another unit).
class fn_006cee90_ref
{
public:
	fn_006cee90_ref& operator=(fn_0046de63_Object* object)
	{
		if (mPtr != object)
		{
			if (mPtr)
				WONAPI::SmartPtr< fn_0046de63_Object >::fn_release(mPtr);
			mPtr = object ? (::InterlockedIncrement(reinterpret_cast<LONG*>(object) + 1), object) : 0;
		}
		return *this;
	}

	fn_0046de63_Object* mPtr;
};

class fn_006cefc0_ref
{
public:
	fn_006cefc0_ref& operator=(fn_0046de63_Object* object)
	{
		if (mPtr != object)
		{
			if (mPtr)
				mPtr->fn_0046de63();
			mPtr = object ? (::InterlockedIncrement(reinterpret_cast<LONG*>(object) + 1), object) : 0;
		}
		return *this;
	}

	fn_0046de63_Object* mPtr;
};

// HYPOTHESIS: the socket that runs the operations; its class is unknown, and it is counted, since
// the operations hold a counted pointer to it.
class fn_006ceb80_owner : public fn_0046de63_Object
{
public:
	int fn_006ceb80(const fn_006cf290_object& address, int a2);
	int fn_006cec70(fn_0046de63_object* data, int a2);
	int fn_006cedb0(fn_0046de63_object* data, int a2);
	int fn_006cee90(fn_006cee90_ref& data, int a2);
	int fn_006cefc0(fn_006cefc0_ref& data, int a2);
};

// HYPOTHESIS: connects to the address and gives the operation's result. The operation
// (WONAPI::AsyncOp) and fn_006e0520_owner are one class under two names.
// HYPOTHESIS: not exact: the original pushes the operation's size before it copies this to esi,
// VC6 here after, as at 0x006d3b10. The same with this in a local, with the constructor's
// parameters the other way round and with an inline operator new of the class.
// FUNCTION: STARFLEETOP 0x006ceb80
int fn_006ceb80_owner::fn_006ceb80(const fn_006cf290_object& address, int a2)
{
	fn_006ceb80_ref op(reinterpret_cast<fn_006e0520_owner*>(new WONAPI::ConnectOp(address, this)));
	op->fn_006e0900(a2);
	return op->m30;
}

// HYPOTHESIS: sends the data and gives the operation's result.
// HYPOTHESIS: not exact: the size is pushed before this goes to edi, here after, as 0x006ceb80.
// FUNCTION: STARFLEETOP 0x006cec70
int fn_006ceb80_owner::fn_006cec70(fn_0046de63_object* data, int a2)
{
	fn_006ceb80_ref op(reinterpret_cast<fn_006e0520_owner*>(new WONAPI::SendBytesOp(data, this)));
	op->fn_006e0900(a2);
	return op->m30;
}

// HYPOTHESIS: the owner's class and the pointed-at class are unknown; the object is counted at +4.
class fn_006ced70_owner
{
public:
	WONAPI::SmartPtr< fn_0046de63_Object > fn_006ced70();

	char pad_00[0x68];
	fn_0046de63_Object* field_68;
};

// FUNCTION: STARFLEETOP 0x006ced70
WONAPI::SmartPtr< fn_0046de63_Object > fn_006ced70_owner::fn_006ced70()
{
	return field_68;
}

// HYPOTHESIS: sends the data as a message and gives the operation's result.
// HYPOTHESIS: not exact: the size is pushed before this goes to edi, here after, as 0x006ceb80. The
// same with operator new declared throw().
// FUNCTION: STARFLEETOP 0x006cedb0
int fn_006ceb80_owner::fn_006cedb0(fn_0046de63_object* data, int a2)
{
	fn_006ceb80_ref op(reinterpret_cast<fn_006e0520_owner*>(new WONAPI::SendMsgOp(data, this)));
	op->fn_006e0900(a2);
	return op->m30;
}

// HYPOTHESIS: receives a message into data and gives the operation's result.
// HYPOTHESIS: not exact: the size is pushed before this goes to edi, here after, as 0x006cedb0.
// FUNCTION: STARFLEETOP 0x006cee90
int fn_006ceb80_owner::fn_006cee90(fn_006cee90_ref& data, int a2)
{
	fn_006ceb80_ref op(reinterpret_cast<fn_006e0520_owner*>(new WONAPI::RecvMsgOp(0, this)));
	if ((unsigned char)op->fn_006e0900(a2))
		data = reinterpret_cast<WONAPI::RecvMsgOp*>(op.mPtr)->fn_005d86d8().get();
	return op->m30;
}

// HYPOTHESIS: as 0x006cee90, with the operation RecvCRMsgOp, which fn_006ced70_owner is.
// HYPOTHESIS: not exact: the size is pushed before this goes to edi, here after, as 0x006cedb0.
// FUNCTION: STARFLEETOP 0x006cefc0
int fn_006ceb80_owner::fn_006cefc0(fn_006cefc0_ref& data, int a2)
{
	fn_006ceb80_ref op(reinterpret_cast<fn_006e0520_owner*>(new WONAPI::RecvCRMsgOp(this)));
	if ((unsigned char)op->fn_006e0900(a2))
		data = reinterpret_cast<fn_006ced70_owner*>(op.mPtr)->fn_006ced70().get();
	return op->m30;
}
