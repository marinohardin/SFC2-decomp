#include <vector>

#include "Common/Thread/Optex.h"
#include "unsorted/tNetControl.h"
#include "unsorted/tObject_0090b730.h"

#include <stdlib.h>

#include "Tiger/tvectormath.h"

void fn_004bd431();

// HYPOTHESIS: the exit registration VC6 writes for a global object with an empty destructor
// (the lone `ret` at 0x004bd431). Written as a function: the object's empty initializer has no
// address of its own, so the definition cannot carry the claim.
// FUNCTION: STARFLEETOP 0x00430954
void fn_00430954()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: a global matrix at 0x008fe8f0; its name is not known.
// FUNCTION: STARFLEETOP 0x00430965
tMatrix g_008fe8f0;

// HYPOTHESIS: a global at 0x008fe8d8; its name is not known.
// FUNCTION: STARFLEETOP 0x004309a3
// FUNCTION: STARFLEETOP 0x00430997
// FUNCTION: STARFLEETOP 0x00430981
tOptex g_008fe8d8;
// HYPOTHESIS: probably the constructor of an unidentified class (this in ecx, returned in eax);
// written __fastcall with byte offsets. The widths of the stores are the original's, the member
// meanings are unknown.
// FUNCTION: STARFLEETOP 0x004309ad
void* __fastcall fn_004309ad( void* object )
{
	char* p = (char*)object;
	*(short*)p = 0;
	p[2] = 0;
	p[3] = 0;
	p[4] = 0;
	*(short*)(p + 6) = 0;
	p[8] = gObject_0090b730.fn_0060ca7d();
	p[9] = 0;
	return object;
}

// HYPOTHESIS: a global at 0x008f5b98; its name is not known.
// FUNCTION: STARFLEETOP 0x004309f8
// FUNCTION: STARFLEETOP 0x004309ec
// FUNCTION: STARFLEETOP 0x004309e2
tNetControl g_008f5b98;
#include "unsorted/fn_0060f640_str.h"

// HYPOTHESIS: a player's packet queue, two pointers. It has a destructor: the owner's
// destructor (0x00430a2c) destroys one at +0x38, an array of six at +0x40 and one
// more object at +0x70, taken to be a queue as well.
void __fastcall fn_00430922( void** head );

class fn_00430ae7_Queue
{
public:
	// MATCH-ONLY: the original calls 0x00430922, claimed as a free fastcall function.
	~fn_00430ae7_Queue() { fn_00430922( &m_0 ); }

	void	*m_0;
	void	*m_4;
};

// HYPOTHESIS: the network settings, the object at 0x008f5b08, whose constructor is at 0x00430ae7;
// no vtable or symbol names its class. The other units declare its members as globals of their
// own (g_008f5b14 to g_008f5b91); the meanings below follow their use there.
class fn_00430ae7_Object
{
public:
	fn_00430ae7_Object();
	~fn_00430ae7_Object();

	fn_0060f640_str	field_00;	// the player's name
	fn_0060f640_str	field_0c;	// the session type
	fn_0060f640_str	field_18;	// the session's name
	fn_0060f640_str	field_24;	// the session's password
	int	field_30;
	int	field_34;	// the network mode
	fn_00430ae7_Queue	field_38;	// the queue that belongs to no player
	fn_00430ae7_Queue	field_40[6];	// the players' queues
	fn_00430ae7_Queue	field_70;
	int	field_78;	// a set of flags
	int	field_7c;	// the local player's id
	bool	field_80;
	bool	field_81;	// set when a player's node changes
	int	field_84;
	bool	field_88;
	bool	field_89;
};
// FUNCTION: STARFLEETOP 0x00430a22
// FUNCTION: STARFLEETOP 0x00430a16
// FUNCTION: STARFLEETOP 0x00430a0c
fn_00430ae7_Object g_008f5b08;

// FUNCTION: STARFLEETOP 0x00430a2c
fn_00430ae7_Object::~fn_00430ae7_Object()
{
}

#include "unsorted/c_tNetControl_8CC4_entry.h"
// HYPOTHESIS: a global std::vector. Its atexit destructor jumps to 0x0043458a, so its element is
// the one of tNetControl's vector at +0x8cc4.
// FUNCTION: STARFLEETOP 0x00430add
// FUNCTION: STARFLEETOP 0x00430ad1
// FUNCTION: STARFLEETOP 0x00430ab4
std::vector< c_tNetControl_8CC4_entry > g_008f5af8;

// FUNCTION: STARFLEETOP 0x00430ae7
fn_00430ae7_Object::fn_00430ae7_Object()
{
	field_80 = false;
	field_0c.fn_0060f810( "Starfleet" );
	field_78 = 0;
	field_7c = -1;
	field_18.fn_0060f810( "" );
	field_84 = -1;
	field_81 = false;
	field_88 = false;
	field_34 = 0;
	field_89 = false;
}

#include "unsorted/tSFCCallback.h"
// The class is in unsorted/tSFCCallback.h; empty lines keep the line numbers.






// FUNCTION: STARFLEETOP 0x00430b87
tSFCCallback g_008f5ac0;
