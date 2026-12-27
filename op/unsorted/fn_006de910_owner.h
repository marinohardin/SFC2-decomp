//	fn_006de910_owner.h: an operation with three time limits.
// Evidence:  calls (original name and file unknown)

#ifndef fn_006de910_owner_h
#define fn_006de910_owner_h 1

#include <windows.h>

class fn_006d0110_owner;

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

// HYPOTHESIS: the callee of 0x006deb50 and the class it is on.
class fn_006d5300_owner
{
public:
	void fn_006d5300(void* a1, fn_006deaf0_object* a2);
};

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_006de910_owner
{
public:
	void fn_006de910(int a1, int a2, int a3);
	unsigned int fn_006de940();
	unsigned int fn_006de970();
	unsigned int fn_006de9a0();
	void fn_006de9d0(fn_006de910_owner* other);
	void fn_006dea00();
	void fn_006deaf0(fn_006deaf0_object* object);
	void fn_006deb50(int a1);
	bool fn_006debc0();
	void fn_006df3b0();

	char	pad00[0x2c];
	int	m_2c;
	char	pad30[0x50];
	fn_006d0110_owner*	m_80;	// HYPOTHESIS: from 0x006debc0, as fn_006deec0_owner's
	// HYPOTHESIS: these members, from 0x006dea00, 0x006deaf0 and 0x006deb50, taken to be of
	// the same class by the offsets alone
	fn_006d5300_owner*	m_84;
	int	m_88;
	unsigned char	m_8c;
	char	pad8d[0x3];
	// HYPOTHESIS: unsigned, from the compare in 0x006de940 and 0x006de970
	unsigned int	m_90;
	unsigned int	m_94;
	int	m_98;
	char	pad9c[0x10];
	fn_006deaf0_ref	m_ac;
	bool	m_b0;
	char	padb1[0x3];
	char	m_b4[0x14];
	bool	m_c8;
	char	padc9[0x3];
	int	m_cc;
	fn_006deaf0_ref	m_d0;
};

#endif
