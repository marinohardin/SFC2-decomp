//	fn_006de910_owner.h: an operation with three time limits.
// Evidence:  calls (original name and file unknown)

#ifndef fn_006de910_owner_h
#define fn_006de910_owner_h 1

#include <windows.h>

class fn_006d0110_owner;
class fn_0046de63_object;

// HYPOTHESIS: an interlocked reference-counted object with a virtual destructor (count at +4); its
// class is not known. 0x006de0c0, 0x006deaf0 and 0x006deb50 show this much of it.
class fn_006deaf0_object
{
public:
	virtual ~fn_006deaf0_object();

	fn_006deaf0_object* fn_addref()
	{
		::InterlockedIncrement(&mRefCount);
		return this;
	}
	void fn_release()
	{
		if (::InterlockedDecrement(&mRefCount) <= 0)
			delete this;
	}

	LONG mRefCount;
};

// HYPOTHESIS: a smart pointer that holds a reference on a fn_006deaf0_object.
class fn_006deaf0_ref
{
public:
	fn_006deaf0_ref& operator=(fn_006deaf0_object* object)
	{
		if (mPtr != object) {
			if (mPtr)
				mPtr->fn_release();
			mPtr = object ? object->fn_addref() : 0;
		}
		return *this;
	}
	fn_006deaf0_object* get() const { return mPtr; }

	fn_006deaf0_object* mPtr;
};

// HYPOTHESIS: the same pointer as 0x006d54d0 returns it; the caller, 0x006df130, releases it.
class fn_006d54d0_ref : public fn_006deaf0_ref
{
public:
	~fn_006d54d0_ref()
	{
		if (mPtr)
			mPtr->fn_release();
	}
};

// HYPOTHESIS: fn_006d5300_owner of unsorted/fn_006D5000.cpp as 0x006deb50 and 0x006df130 call it, a
// view without members: they expand the release that the counted pointer returned there calls.
class fn_006d5300_store
{
public:
	fn_006d54d0_ref fn_006d54d0(const void* a1);
	void fn_006d5300(void* a1, fn_006deaf0_object* a2);
};

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_006de910_owner
{
public:
	// HYPOTHESIS: only slots 4, 5 and 6 are known, from the calls in 0x006df3b0, 0x006df630
	// and 0x006df130.
	virtual ~fn_006de910_owner();
	virtual void fn_vfunction1();
	virtual void fn_vfunction2();
	virtual void fn_vfunction3();
	virtual int fn_vfunction4();
	virtual int fn_vfunction5();
	virtual void fn_vfunction6();
	void fn_006de910(int a1, int a2, int a3);
	unsigned int fn_006de940();
	unsigned int fn_006de970();
	unsigned int fn_006de9a0();
	void fn_006de9d0(fn_006de910_owner* other);
	void fn_006dea00();
	void fn_006deaf0(fn_006deaf0_object* object);
	void fn_006deb50(int a1);
	bool fn_006debc0();
	bool fn_006ded20();
	bool fn_006df130();
	int fn_006df3b0();
	bool fn_006df560();
	int fn_006df630();

	char	pad04[0x28];
	int	m_2c;
	int	m_30;
	char	pad34[0x8];
	char	m_3c[0x44];	// HYPOTHESIS: the object 0x006e1280 is called on
	fn_006d0110_owner*	m_80;	// HYPOTHESIS: from 0x006debc0, as fn_006deec0_owner's
	// HYPOTHESIS: these members, from 0x006dea00, 0x006deaf0 and 0x006deb50, taken to be of
	// the same class by the offsets alone
	fn_006d5300_store*	m_84;
	int	m_88;
	unsigned char	m_8c;
	char	pad8d[0x3];
	// HYPOTHESIS: unsigned, from the compare in 0x006de940 and 0x006de970
	unsigned int	m_90;
	unsigned int	m_94;
	int	m_98;
	char	m_9c[0xc];	// HYPOTHESIS: a std::list of addresses, from 0x006df130
	void*	m_a8;	// HYPOTHESIS: an iterator of that list
	fn_006deaf0_ref	m_ac;
	bool	m_b0;
	bool	m_b1;
	char	padb2[0x2];
	char	m_b4[0x14];
	bool	m_c8;
	char	padc9[0x3];
	int	m_cc;
	fn_006deaf0_ref	m_d0;
	fn_0046de63_object*	m_d4;	// HYPOTHESIS: the message 0x006df3b0 sends
	fn_0046de63_object*	m_d8;	// HYPOTHESIS: the message 0x006df630 receives
};

#endif
