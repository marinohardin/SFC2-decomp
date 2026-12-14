//	tOscillatingAnimationIterator.h: tAnimationIterator and tOscillatingAnimationIterator, the
//	objects that step a sprite's animation frames.
// Evidence:  class (RTTI: tOscillatingAnimationIterator is a tAnimationIterator; vftables
// 0x007b4fbc and 0x007b4fb0; tAnimatingSprite (vftable 0x007b4fa8) deletes the one it holds at
// +0x30 in its destructor 0x005e1c57; original file unknown)

#ifndef tOscillatingAnimationIterator_h
#define tOscillatingAnimationIterator_h 1

// HYPOTHESIS: only the constructor and destructor of the base are declared; its other virtuals are not yet known.
class tAnimationIterator
{
public:
	tAnimationIterator();
	virtual ~tAnimationIterator();
};

typedef char tAnimationIterator_size_is_0x4[ sizeof( tAnimationIterator ) == 0x4 ? 1 : -1 ];

// HYPOTHESIS: member types and names; the constructor only shows four zeroed dwords.
class tOscillatingAnimationIterator : public tAnimationIterator
{
public:
	tOscillatingAnimationIterator();
	virtual ~tOscillatingAnimationIterator();
	void fn_005e1e97(long a, long b, long c);
	virtual void fn_005e1eb6();

	long m_04;
	long m_08;
	long m_0c;
	long m_10;
};

typedef char tOscillatingAnimationIterator_size_is_0x14[ sizeof( tOscillatingAnimationIterator ) == 0x14 ? 1 : -1 ];

#endif	// tOscillatingAnimationIterator_h
