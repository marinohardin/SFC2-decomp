//	c_0045dece_iterator.h: shared by unsorted/tCampaignState.h and unsorted/fn_005F745F.cpp.

#ifndef c_0045dece_iterator_h
#define c_0045dece_iterator_h 1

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

#endif	// c_0045dece_iterator_h
