//	tAIData.h: the class whose constructor sits at 0x00520966.
// Evidence:  the analysis names 0x00520966 tAIData::tAIData (original file unknown)

#ifndef tAIData_h
#define tAIData_h 1

#include "unsorted/tETrait.h"

// 0x20 bytes (0x0052327e allocates that much). The vtable is at 0x007b018c; its slots 1, 3, 4, 6
// and 7 are the tETrait ones (0x00520990, 0x004bd431, 0x0052099d, 0x00436663, 0x0043666d), and the
// destructor 0x005209e1 stores the tETrait vtable 0x007b01b0 last: the class derives from tETrait.
class tAIData : public tETrait
{
public:
	// HYPOTHESIS: the char is the slot 0x00523370 returns, the int an entity ID.
	tAIData(char param_1, int param_2);

	virtual ~tAIData();                    // slot 0, 0x005209a3 (scalar deleting destructor)
	virtual void vfunction3(void *a);      // 0x005209bf: when the global byte at 0x0096ea16 is set and the pointer at +0x18 is non-zero, calls 0x0052893f with the argument
	virtual const char *vfunction6();      // 0x005209db, returns the string "AIData"

	// HYPOTHESIS: the slot of this AI's 12-byte entry in the table at +0x16dc of its owner.
	unsigned char m_10;                    // +0x10, the constructor's char; the destructor passes it to 0x00523344
	int field_14;                          // +0x14, the constructor's int
	void *field_18;                        // +0x18, cleared by the constructor
	char field_1c;                         // +0x1c, cleared by the constructor
};

// Last in the file: a typedef between declarations once changed another function's score.
typedef char tAIData_size_is_0x20[ sizeof( tAIData ) == 0x20 ? 1 : -1 ];

#endif // tAIData_h
