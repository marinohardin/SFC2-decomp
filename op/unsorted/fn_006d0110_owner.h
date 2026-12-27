//	fn_006d0110_owner.h: the socket that starts an operation.
// Evidence:  calls (original name and file unknown)

#ifndef fn_006d0110_owner_h
#define fn_006d0110_owner_h 1

class fn_006cf290_object;

// HYPOTHESIS: the class held at 0x80 is unknown; the call shape is the only evidence.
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
	// HYPOTHESIS: connects to the address within the time; returns an error, or 0.
	int fn_006ceb80(const fn_006cf290_object& address, unsigned long time);
};

#endif
