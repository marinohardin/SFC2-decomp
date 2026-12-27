//	tLock_006e3000.h: the counted critical-section lock of the timer functions.
// Evidence:  calls (original name and file unknown)

#if !defined( tLock_006e3000_h )
#define tLock_006e3000_h

#include <windows.h>

// HYPOTHESIS: a scoped critical-section lock that counts how often it holds the
// section; the destructor leaves it once per count.
class tLock_006e3000
{
public:
	tLock_006e3000(CRITICAL_SECTION* section);
	~tLock_006e3000();

	CRITICAL_SECTION* mSection;
	int mCount;
};

inline tLock_006e3000::tLock_006e3000(CRITICAL_SECTION* section)
{
	mSection = section;
	::EnterCriticalSection(mSection);
	mCount = 1;
}

inline tLock_006e3000::~tLock_006e3000()
{
	while (mCount != 0) {
		::LeaveCriticalSection(mSection);
		--mCount;
	}
}

#endif // tLock_006e3000_h
