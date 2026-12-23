#ifndef FN_00486000_VALUE_H
#define FN_00486000_VALUE_H

#include "Common/Database/DatabaseID.h"
#include "unsorted/c_004280f1.h"

// HYPOTHESIS: the value of the map is a 0x58-byte tStreamable that ends in a c_0045275f at +0x48
// and has an 8-byte member (the node holds it at +0x10, after the tID); the class is not recovered.
class fn_00486000_value : public nDataStore::tStreamable
{
public:
	virtual void StreamOut(nDataStore::tOutput& output) const;
	virtual void StreamIn(nDataStore::tInput& input);
	char field_0c[0x34];
	double field_40;
	c_0045275f field_48;
};

#endif // FN_00486000_VALUE_H
