//	fn_00618f70_owner.h: the provider object of the serial connection.
// Evidence:  calls (original name and file unknown)

#ifndef fn_00618f70_owner_h
#define fn_00618f70_owner_h 1

#include <vector>

#include "unsorted/fn_00618850_owner.h"
#include "unsorted/fn_00619a00_owner.h"

// HYPOTHESIS: the kind of 0x00618850's class with the number 4; its list holds the serial ports
// 0x00619080 finds.
class fn_00618f70_owner : public fn_00618850_owner
{
public:
	fn_00618f70_owner( const fn_00618850_elem* a1, int a2, const void* a3 );
	void fn_00619080();

	char fPad[0x4c];
	std::vector< fn_00619a00_owner > m_70;
};

#endif	// fn_00618f70_owner_h
