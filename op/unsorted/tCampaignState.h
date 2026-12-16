//	tCampaignState.h: tCampaignState, the base of the campaign game states.
// Evidence:  class (RTTI; original file unknown)

#ifndef tCampaignState_h
#define tCampaignState_h 1

#include "unsorted/tGameState.h"
#include "unsorted/c_0046aa10_msg.h"
#include "unsorted/tShipUI.h"

// HYPOTHESIS: an empty allocator, copied from a default one (an uninitialized stack byte).
struct c_0045dece_allocator {};
// HYPOTHESIS: the object at tCampaignState+0x1114 (0x1c bytes, up to the flag at +0x1130): a
// double-ended queue of names in blocks of 0x400 (0x0045dece pushes, 0x0045df4b pops, at the front).
class c_0045dece;

// HYPOTHESIS: an 8-byte iterator over c_0045dece: a position and its owner. fn_005f7efa
// is taken to return the entry before the position (the top of the stack).
class c_0045dece_iterator
{
public:
	c_0045dece_iterator(c_0045dece *owner);
	c_0045dece_iterator(int pos, c_0045dece *owner) : m_pos(pos), m_owner(owner) {}
	const char **fn_005f7efa();

	int m_pos;
	c_0045dece *m_owner;
};

class c_0045dece
{
public:
	c_0045dece(const c_0045dece_allocator &al = c_0045dece_allocator())
		: m_00(al), m_04(0), m_08(0), m_0c(0), m_10(0) {}
	// HYPOTHESIS: the destructor at 0x005d97a8; tCampaignState's destructor calls it.
	~c_0045dece();
	void fn_0045dece(const char **name);
	void fn_0045df4b();
	c_0045dece_iterator mBegin() { return c_0045dece_iterator(m_0c, this); }
	c_0045dece_iterator mEnd() { return c_0045dece_iterator(m_10 + m_0c, this); }
	// HYPOTHESIS: erases a range (0x0045df74); tState_Campaign::vfunction4 passes the whole queue.
	c_0045dece_iterator fn_0045df74(c_0045dece_iterator first, c_0045dece_iterator last);

	c_0045dece_allocator m_00;
	// HYPOTHESIS: the block map, its size, the first entry's position and the entry count.
	void **m_04;
	int m_08;
	int m_0c;
	int m_10;
	char m_pad_14[0x4];
	// HYPOTHESIS: the name compared against the top of the stack (the bottom entry).
	const char *m_18;
};

typedef char c_0045dece_size_is_0x1c[sizeof(c_0045dece) == 0x1c ? 1 : -1];

// The base of tState_Campaign: tState_Campaign's constructor (0x0045dde5) calls this class's
// constructor (0x0045de5a) before it stores its own vtable.
// HYPOTHESIS: the members live here, not in tState_Campaign: vfunction4 reads +0x1110 and
// tState_Campaign's constructor constructs nothing of its own.
// The base at offset 0 is tGameState: tCampaignState's constructor calls its constructor first
// and its destructor calls its destructor last. The object at +0xc is a tShipUI; the id at
// +0x1110 follows it.
class tCampaignState : public tGameState {
public:
	tCampaignState();
	// HYPOTHESIS: the original declares no destructor. The compiler-generated one (code at
	// 0x0045ddf7, which the analysis export splits at 0x0045de01) stores no vtable; an
	// implicit destructor builds byte for byte, but the harness cannot claim a function with
	// no source line, so this declared one (which stores the vtable) stands in for it.
	virtual ~tCampaignState();
	tCampaignState *scalar_deleting_destructor(unsigned char flags);
	// 0x0045da31, slot 3. Slot 14 (0x0045dc2b) is this class's too: both vtables hold it.
	virtual bool vfunction4();
	virtual void vfunction15(c_0046aa10_message *msg);

	tShipUI m_0c; int m_1110;
	c_0045dece m_1114;
	// HYPOTHESIS: set once the player's name has been sent.
	bool m_1130;
};

// HYPOTHESIS: 0x1134, the end of the last member the functions read; no allocation confirms it.
typedef char tCampaignState_size_is_0x1134[sizeof(tCampaignState) == 0x1134 ? 1 : -1];

#endif	// tCampaignState_h
