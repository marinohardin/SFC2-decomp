//	tCampaignState.h: tCampaignState, the base of the campaign game states.
// Evidence:  class (RTTI; original file unknown)

#ifndef tCampaignState_h
#define tCampaignState_h 1

#include "unsorted/tGameState.h"
#include "unsorted/c_0046aa10_msg.h"
#include "unsorted/tShipUI.h"

// HYPOTHESIS: an empty allocator, copied from a default one (an uninitialized stack byte).
struct c_0045dece_allocator {};
// HYPOTHESIS: the object at tCampaignState+0x1114 (0x14 bytes, up to the state's end): a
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
	// The operators the library's copy and copy_backward (0x0045e38f, 0x0045e34c) use.
	const char *&operator*() { return *fn_005f7efa(); }
	c_0045dece_iterator &operator++() { ++m_pos; return *this; }
	c_0045dece_iterator &operator--() { --m_pos; return *this; }
	// The arithmetic the queue's range erase (0x0045df74) uses.
	c_0045dece_iterator &operator+=(int n) { m_pos += n; return *this; }
	c_0045dece_iterator operator+(int n) const { c_0045dece_iterator tmp = *this; return tmp += n; }
	int operator-(const c_0045dece_iterator &x) const { return m_pos - x.m_pos; }
	bool operator==(const c_0045dece_iterator &x) const { return m_owner == x.m_owner && m_pos == x.m_pos; }
	bool operator!=(const c_0045dece_iterator &x) const { return !(*this == x); }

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
	// HYPOTHESIS: the word at +0x18 is tState_Campaign's m_112c, past the end of this object:
	// tState_RunCampaign (0x00479bbe) has a member of its own at that offset.
	// MATCH-ONLY: a property, so that 0x0045dd02 still reads it as m_1114.m_18.
	const char *get_m18() const { return ((const char *const *)this)[6]; }
	__declspec(property(get = get_m18)) const char *m_18;
};

typedef char c_0045dece_size_is_0x14[sizeof(c_0045dece) == 0x14 ? 1 : -1];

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
};

// 0x1128: tState_RunCampaign's own members follow (its flag at +0x1128 and the object at +0x112c,
// which its destructor, 0x00479bbe, destroys before it calls this class's).
typedef char tCampaignState_size_is_0x1128[sizeof(tCampaignState) == 0x1128 ? 1 : -1];

#endif	// tCampaignState_h
