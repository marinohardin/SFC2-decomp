//	tObject_004cf9b3.h: a view of the sets of tSFCPlayer, also the class of 0x00599af1.

#ifndef tObject_004cf9b3_h
#define tObject_004cf9b3_h 1

#include "unsorted/tListIterator_004cf9b3.h"

// HYPOTHESIS: a node of the list a 0x14-byte element holds; the value is at +0xc.
struct tListNode_004cf9b3
{
	tListNode_004cf9b3 *fpNext;
	char pad_04[8];
	char *fpValue;
};

// MATCH-ONLY: a view of one of those sets, kept from before they were known to be sets, so
// that tSFCPlayer::vfunction2, vfunction108, vfunction109, vfunction69 and vfunction72 keep
// their bytes and their callees' symbols: they reach the tree's head at +0x4 and its count at
// +0x10 through the inline accessors in unsorted/tSFCPlayer.cpp and call the tree's members
// (0x004d1c60, 0x004d1bcf) through stand-in declarations. The set's own members are not tried
// in their place yet.
class tObject_004cf9b3
{
	public:
		void fn_004d1c60(tListIterator_004cf9b3 *result, tListIterator_004cf9b3 first, tListIterator_004cf9b3 last);
		void fn_004d1bcf(tListIterator_004cf9b3 *result, tListIterator_004cf9b3 position, char **value);
		void fn_00599af1(tListIterator_004cf9b3 *result, char *const &key);
		int size();
		tListIterator_004cf9b3 begin();
		tListIterator_004cf9b3 end();

	public:
		char m_00[4];
		tListNode_004cf9b3 *m_04;
		char m_08[8];
		int m_10;
};

inline tListIterator_004cf9b3 tObject_004cf9b3::end()
{
	tListIterator_004cf9b3 i;
	i.fpNode = m_04;
	return i;
}

#endif
