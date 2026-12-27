//	fn_006e0530_lock.h: the counted critical-section lock of fn_006E0000.cpp and fn_006D0000.cpp.
// Evidence:  calls (original name and file unknown)

#ifndef fn_006e0530_lock_h
#define fn_006e0530_lock_h 1

#include <windows.h>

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

#endif	// fn_006e0530_lock_h
