//	fn_006d0110_owner.h: the socket that starts an operation.
// Evidence:  calls (original name and file unknown)

#ifndef fn_006d0110_owner_h
#define fn_006d0110_owner_h 1

namespace WONAPI { class CryptTransform; }
class fn_006cf290_object;

#ifdef FN_006D0110_OWNER_MEMBERS	// MATCH-ONLY: the units that only call it do not see the members
#include <windows.h>
#include <list>
#include "Common/Callback.h"
#include "unsorted/WONAPI__SocketOp.h"
#endif

// HYPOTHESIS: the class held at 0x80 is unknown; the call shape is the only evidence. Its callers
// hold a WONAPI::QueueSocket, whose 0x70 bytes the members below fill.
class fn_006d0110_owner
{
public:
	// HYPOTHESIS: 0x006e7910 calls slot 3 of its vtable, without an argument, before it lets the
	// socket go; the first three slots are not known.
	virtual ~fn_006d0110_owner();
	virtual void fn_vfunction1();
	virtual void fn_vfunction2();
	virtual void fn_vfunction3();
	void fn_006d0110(int a1, int a2);
#ifdef FN_006D0110_OWNER_MEMBERS
	void fn_006d0270();

	// HYPOTHESIS: the members' types and meaning, from the two functions above.
	LONG	field_04;			// the reference count
	CRITICAL_SECTION	field_08;
	char	pad20[0x4c - 0x20];
	fn_0046de63_object*	field_4c;	// the completion an operation without one gets
	fn_005d91cc_object	field_50;	// the running operation's own completion
	char	pad54[0x60 - 0x54];
	WONAPI::AsyncOp*	field_60;	// the running operation
	std::list< tCallback< long >* >	field_64;	// the waiting operations, counted pointers
#endif
	// HYPOTHESIS: connects to the address within the time; returns an error, or 0.
	int fn_006ceb80(const fn_006cf290_object& address, unsigned long time);
	void fn_006cdd40(WONAPI::CryptTransform* a1);
};

#endif
