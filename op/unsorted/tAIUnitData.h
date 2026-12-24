//	tAIUnitData.h: tAIUnitData, the AI's unit data.
// Evidence:  class name and base from the exe's RTTI (vtable 0x007b0208, base
//            tCalculationInitData); original file unknown

#ifndef tAIUnitData_h
#define tAIUnitData_h 1

#include "unsorted/tCalculationInitData.h"

// The constructor (0x00520b5e) calls tCalculationInitData's constructor with 2, builds the list
// at +0x8 (0x0052238b), clears the counts at +0xd54 and +0xe20 (stride 0xcc) and at +0x1144 and
// +0x1468 (stride 0x324), and stores 0x32 at +0x146c. The members 0x00520cba to 0x00520e5d read
// the same offsets, and 0x00522da1 calls 0x00520d69 on the object at +0x218 of its owner.
// HYPOTHESIS: size 0x1470, the end of the last member the constructor writes.
class tAIDesignateTargetsCalc;

class tAIUnitData : public tCalculationInitData
{
public:
	// HYPOTHESIS: one 0x40-byte unit record (0x00520ab2, 0x00520b1a); the name is a placeholder
	// and only the members these functions write are declared.
	class Entry
	{
	public:
		int field_0;
		int field_4;
		float field_8;
		float field_c;
		float field_10;
		float field_14;
		float field_18;
		int field_1c;
		float field_20;
		float field_24;
		int field_28;
		float field_2c;
		float field_30;
		char field_34;
		int field_38;
		int field_3c;

		Entry();
		Entry(int a, int b, int c, float d, float e, char f);
	};

	// HYPOTHESIS: the array and its count form one member at +8 (the count is addressed from the
	// array base); its constructor is 0x0052238b.
	struct tList
	{
		Entry field_0[0x32];
		int field_c80;

		tList();

		// MATCH-ONLY: inlined append helper; the original's name is unknown.
		void Append(const Entry& d)
		{
			if (field_c80 < 0x32) {
				field_0[field_c80] = d;
				field_c80++;
			}
		}
	};

	// HYPOTHESIS: per-index id lists (0x32 ids plus a count, 0xcc bytes each); the constructor
	// clears both counts.
	struct IdList
	{
		int field_0[0x32];
		int field_c8;

		IdList() { field_c8 = 0; }

		// MATCH-ONLY: inlined helpers (the count, dropping the last id); the original's names
		// are unknown.
		int Count() const { return field_c8; }
		void RemoveLast()
		{
			if (--field_c8 < 0)
				field_c8 = 0;
		}
	};

	// HYPOTHESIS: per-index command lists (0x324 bytes each); the constructor clears both counts.
	struct CommandEntry
	{
		int field_0;
		int field_4;
		int field_8;
		int field_c;
	};
	struct CommandList
	{
		CommandEntry field_0[0x32];
		int field_320;

		CommandList() { field_320 = 0; }

		// MATCH-ONLY: inlined helpers, as in IdList; the original's names are unknown.
		int Count() const { return field_320; }
		void RemoveLast()
		{
			if (--field_320 < 0)
				field_320 = 0;
		}

		// MATCH-ONLY: inlined append helper; the original's name is unknown.
		void Append(const CommandEntry& e)
		{
			if (field_320 < 0x32) {
				field_0[field_320] = e;
				field_320++;
			}
		}
	};

	tList field_8;
	IdList field_c8c[2];
	CommandList field_e24[2];
	int field_146c;

	tAIUnitData();
	// 0x00520bea builds the lists empty first, then assigns them: a written copy constructor.
	tAIUnitData(const tAIUnitData& source);

	int fn_00520cba(int a, int b, float c, char d);
	Entry* fn_00520d38(int a);
	void fn_00520d69(int a, int b);
	void fn_00520dad(int a, int b, int c, int d);
	void fn_00520e30();
	char fn_00520e5d();
	// HYPOTHESIS: makes the calculation over this data; the parameter is the constructor's.
	tAIDesignateTargetsCalc* fn_00520e90(char param_1);
};

typedef char tAIUnitData_Entry_size_check[ sizeof( tAIUnitData::Entry ) == 0x40 ? 1 : -1 ];
typedef char tAIUnitData_tList_size_check[ sizeof( tAIUnitData::tList ) == 0xc84 ? 1 : -1 ];
typedef char tAIUnitData_size_check[ sizeof( tAIUnitData ) == 0x1470 ? 1 : -1 ];

#endif // tAIUnitData_h
