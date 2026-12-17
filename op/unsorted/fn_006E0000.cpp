// Unit:      unsorted/fn_006E0000.cpp
// Functions: 0x006e0150 to 0x006e0fd0, 39 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <windows.h>
#include <string.h>

// HYPOTHESIS: a scoped critical-section lock that counts how often it holds the
// section; the destructor leaves it once per count.
class fn_006e0530_lock
{
public:
	fn_006e0530_lock(CRITICAL_SECTION* section);
	~fn_006e0530_lock();
	void fn_unlock();

	CRITICAL_SECTION* mSection;
	int mCount;
};

inline fn_006e0530_lock::fn_006e0530_lock(CRITICAL_SECTION* section)
{
	mSection = section;
	::EnterCriticalSection(mSection);
	mCount = 1;
}

inline fn_006e0530_lock::~fn_006e0530_lock()
{
	while (mCount != 0) {
		::LeaveCriticalSection(mSection);
		--mCount;
	}
}

inline void fn_006e0530_lock::fn_unlock()
{
	::LeaveCriticalSection(mSection);
	mCount = 0;
}

class fn_006e0520_owner;

// HYPOTHESIS: a smart pointer that holds a reference on a fn_006e0520_owner.
class fn_006e0700_ref
{
public:
	fn_006e0700_ref& operator=(fn_006e0520_owner* object);

	fn_006e0520_owner* mPtr;
};

// HYPOTHESIS: the owner is an interlocked reference-counted object (count at +4)
// that guards its state with the critical section at +8; the rest is unknown.
class fn_006e0520_owner
{
public:
	virtual ~fn_006e0520_owner();
	virtual void fn_vfunction1();
	virtual void fn_vfunction2();
	void fn_006e04e0(int a1);
	void fn_006e0500(DWORD a1);
	void fn_006e0520();
	void fn_006e0530(int);
	void fn_006e05d0();
	void fn_006e0700();
	fn_006e0520_owner* fn_addref();
	void fn_release();
	int fn_006e07f0(int, int);
	int fn_006e0900(int a1);
	DWORD fn_006e0920();
	int body_006e08f0(int a1);

	LONG mRefCount;
	CRITICAL_SECTION mSection;
	void* m20;
	DWORD m24;
	DWORD m28;
	int m2c;
	int m30;
	bool m34;
	fn_006e0700_ref m38;
};

// HYPOTHESIS: the add half of the reference count; the exe inlines it.
inline fn_006e0520_owner* fn_006e0520_owner::fn_addref()
{
	::InterlockedIncrement(&mRefCount);
	return this;
}

// HYPOTHESIS: the release half of the reference count; the exe inlines it.
inline void fn_006e0520_owner::fn_release()
{
	if (::InterlockedDecrement(&mRefCount) <= 0)
		delete this;
}

inline fn_006e0700_ref& fn_006e0700_ref::operator=(fn_006e0520_owner* object)
{
	if (mPtr != object) {
		if (mPtr)
			mPtr->fn_release();
		mPtr = object ? object->fn_addref() : 0;
	}
	return *this;
}

// HYPOTHESIS: the 0x40-byte object 0x006e0700 makes; 0x006e0950 is its constructor.
class fn_006e0700_elem : public fn_006e0520_owner
{
public:
	fn_006e0700_elem(fn_006e0520_owner* owner);

	fn_006e0520_owner* m3c;
};

void fn_006e0f90(fn_006e0520_owner*);
void fn_006e2760(fn_006e0520_owner*, DWORD);

// HYPOTHESIS: a container's construct step for a 24-byte element (a copy guarded by
// a null test); the element type is unknown.
// FUNCTION: STARFLEETOP 0x006e0270
void fn_006e0270(void* dest, const void* src)
{
	if (dest)
		memcpy(dest, src, 24);
}

// FUNCTION: STARFLEETOP 0x006e04e0
void fn_006e0520_owner::fn_006e04e0(int a1)
{
	if (m30 != 0x186a0)
		m2c = a1;
}

// FUNCTION: STARFLEETOP 0x006e0500
void fn_006e0520_owner::fn_006e0500(DWORD a1)
{
	if (m30 != 0x186a0)
		m28 = a1;
}

// FUNCTION: STARFLEETOP 0x006e0520
void fn_006e0520_owner::fn_006e0520()
{
	fn_006e0530(0x186a2);
}

// FUNCTION: STARFLEETOP 0x006e0530
void fn_006e0520_owner::fn_006e0530(int a1)
{
	fn_006e0530_lock lock(&mSection);
	if (m34)
		return;
	m30 = a1;
	m34 = true;
	lock.fn_unlock();
	switch (m2c) {
	case 1:
		fn_006e0f90(this);
		break;
	}
}

// FUNCTION: STARFLEETOP 0x006e0700
void fn_006e0520_owner::fn_006e0700()
{
	fn_vfunction1();
	if (m30 == 0x186a0) {
		if (m28 > 0) {
			if (m28 != 0xffffffff) {
				m38 = new fn_006e0700_elem(this);
				fn_006e2760(m38.mPtr, m28);
			}
		} else {
			fn_006e0530(0x186a1);
		}
	}
}

// FUNCTION: STARFLEETOP 0x006e07f0
int fn_006e0520_owner::fn_006e07f0(int a1, int a2)
{
	fn_006e0530_lock lock(&mSection);
	if (m30 == 0x186a0)
		return 0x186a0;
	if (m34)
		return 0x186a5;
	m30 = 0x186a0;
	lock.fn_unlock();
	m24 = ::GetTickCount();
	m28 = a2;
	m2c = a1;
	if (a1 == 1) {
		fn_006e0f90(this);
	} else {
		fn_vfunction1();
		fn_006e05d0();
	}
	return m30;
}

inline int fn_006e0520_owner::body_006e08f0(int a1)
{
	return fn_006e07f0(1, a1);
}

#include "unsorted/tObject_006e3000_shared.h"

// FUNCTION: STARFLEETOP 0x006e08f0
void tObject_006e3000_shared::fn_006e08f0(long value)
{
	((fn_006e0520_owner *)this)->body_006e08f0(value);
}

// FUNCTION: STARFLEETOP 0x006e0900
int fn_006e0520_owner::fn_006e0900(int a1)
{
	return fn_006e07f0(2, a1) == 0;
}

// FUNCTION: STARFLEETOP 0x006e0920
DWORD fn_006e0520_owner::fn_006e0920()
{
	if (m2c == 1)
		return 0;
	DWORD elapsed = ::GetTickCount() - m24;
	if (elapsed >= m28)
		return 0;
	return m28 - elapsed;
}

// HYPOTHESIS: the class of the global object at 0x00c7ef58 is unknown; it has a
// virtual destructor and takes the objects passed to 0x006e0f90 and 0x006e0fb0.
class fn_006e0cd0_owner
{
public:
	virtual ~fn_006e0cd0_owner();
	void fn_006e0cd0(fn_006e0520_owner* object);
	void fn_006e0de0(fn_006e0520_owner* object);
};

extern fn_006e0cd0_owner* g_00c7ef58;

// FUNCTION: STARFLEETOP 0x006e0f70
void fn_006e0f70()
{
	delete g_00c7ef58;
	g_00c7ef58 = 0;
}

// FUNCTION: STARFLEETOP 0x006e0f90
void fn_006e0f90(fn_006e0520_owner* object)
{
	g_00c7ef58->fn_006e0cd0(object);
}

// HYPOTHESIS: the argument has the same type as in 0x006e0f90
// FUNCTION: STARFLEETOP 0x006e0fb0
void fn_006e0fb0(fn_006e0520_owner* object)
{
	g_00c7ef58->fn_006e0de0(object);
}
