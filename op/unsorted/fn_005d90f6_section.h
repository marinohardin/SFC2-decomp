//	fn_005d90f6_section.h: a critical section that deletes itself.
// Evidence:  the destructors that expand it (0x005d90f6, 0x006e4af0)

#ifndef fn_005d90f6_section_h
#define fn_005d90f6_section_h 1

#include <windows.h>

// HYPOTHESIS: a critical section that deletes itself; its name is not known.
class fn_005d90f6_section
{
public:
#ifdef WONAPI_SERVERREQUESTOP_EXPANDED	// MATCH-ONLY: for unsorted/fn_006E4000.cpp alone, which makes one
	fn_005d90f6_section() { ::InitializeCriticalSection( &field_00 ); }
#endif
	~fn_005d90f6_section() { ::DeleteCriticalSection( &field_00 ); }

	CRITICAL_SECTION field_00;
};

#endif	// fn_005d90f6_section_h
