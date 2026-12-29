//	fn_006db040_owner.h: shared by fn_006DB000.cpp and fn_006DA000.cpp.
// Evidence:  calls (original name and file unknown)

#ifndef fn_006db040_owner_h
#define fn_006db040_owner_h 1

#include "unsorted/WONAPI__SocketOp.h"
#include "unsorted/fn_006deec0_owner.h"

// HYPOTHESIS: the object at +0x84, which starts an operation as fn_006d0110_owner does.
class fn_006d5090_owner
{
public:
	void fn_006d5090( int a1, int a2 );
};

// The object at +0xb4; its member tests a time in seconds.
#include "unsorted/fn_006d7360_owner.h"

// HYPOTHESIS: the object at +0xb8; its member returns a counted object.
class fn_006da560_owner
{
public:
	WONAPI::SmartPtr< fn_0046de63_Object > fn_006da560( fn_006d7360_owner* a1, int a2, bool a3 );
};

// HYPOTHESIS: the class (its neighbours are WONAPI::PeerAuthOp's) and the members' meaning; only
// the offsets are recovered.
class fn_006db040_owner : public fn_006deec0_owner
{
public:
	void fn_006dae70();
	void fn_006daf10( fn_0046de63_Object* a1 );
	void fn_006db040();
	void fn_006db110();
	void fn_006db260();

	fn_006d5090_owner*	m_84;
	int	m_88;
	bool	m_8c;
	char	pad8d[0x9c - 0x8d];
	fn_006cf290_object	m_9c;
	int	m_b0;
	fn_006d7360_owner*	m_b4;
	fn_006da560_owner	m_b8;
};

#endif	// fn_006db040_owner_h
