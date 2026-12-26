//	fn_006cdde0_owner.h: the counted critical-section lock 0x006cdde0 is claimed on.
//	Include <winsock2.h> first.

#ifndef fn_006cdde0_owner_h
#define fn_006cdde0_owner_h 1

// HYPOTHESIS: the same counted critical-section lock as fn_006e0530_lock in
// unsorted/fn_006E0000.cpp (same layout and release loop), likely its out-of-line
// destructor; kept apart until that class moves to a shared header.
class fn_006cdde0_owner
{
public:
	fn_006cdde0_owner(CRITICAL_SECTION* section);
	~fn_006cdde0_owner();
	void fn_006cdde0();

	CRITICAL_SECTION* mSection;
	unsigned int mCount;
};

inline fn_006cdde0_owner::fn_006cdde0_owner(CRITICAL_SECTION* section)
{
	mSection = section;
	::EnterCriticalSection(mSection);
	mCount = 1;
}

inline fn_006cdde0_owner::~fn_006cdde0_owner()
{
	while (mCount > 0) {
		::LeaveCriticalSection(mSection);
		--mCount;
	}
}

#endif	// fn_006cdde0_owner_h
