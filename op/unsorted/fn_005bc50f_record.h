//	fn_005bc50f_record.h: the record 0x005bc50f copies.
// Evidence:  its own functions (original class unknown)

#ifndef fn_005bc50f_record_h
#define fn_005bc50f_record_h 1

#include "Common/Database/DatabaseID.h"
#include "unsorted/tHexPoint.h"

// HYPOTHESIS: a 0x2c-byte record of a database id, a hex position and two
// ints; 0x005bc50f is its member-wise copy constructor.
struct fn_005bc50f_record
{
	nDatabase::tID m00;
	tHexPoint m10;
	int m24;
	int m28;

	// 0x005bbd62 builds an empty record: only m28 is set.
	fn_005bc50f_record() : m28(1) {}
	fn_005bc50f_record(const fn_005bc50f_record &other);
};

#endif // fn_005bc50f_record_h
