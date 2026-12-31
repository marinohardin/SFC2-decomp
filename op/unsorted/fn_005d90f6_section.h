//	fn_005d90f6_section.h: a critical section that deletes itself.
// Evidence:  the destructors that expand it (0x005d90f6, 0x006e4af0)

#ifndef fn_005d90f6_section_h
#define fn_005d90f6_section_h 1

#include <windows.h>

// HYPOTHESIS: a critical section that deletes itself; its name is not known.
class fn_005d90f6_section
{
public:
#ifdef FN_005D9200_OBJECT_CONSTRUCTOR	// MATCH-ONLY: for the unit of 0x006de820, which expands it
	fn_005d90f6_section() { ::InitializeCriticalSection( &field_00 ); }
#endif
	~fn_005d90f6_section() { ::DeleteCriticalSection( &field_00 ); }

	CRITICAL_SECTION field_00;
};

#endif	// fn_005d90f6_section_h
