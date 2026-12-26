//	fn_00426988_Class.h: the record built by 0x00426988, its base and the object it points to.
// Evidence:  calls (original names and file unknown)

#ifndef fn_00426988_Class_h
#define fn_00426988_Class_h 1

// HYPOTHESIS: a record of 0xe8 bytes built by the function at 0x00426988: a table of 20 counters
// with one entry set from an ID, and a flag telling whether the ID is the one slot 33 of the
// object at 0x0092deb4 returns.
// HYPOTHESIS: the first 0x10 bytes are a base with a constructor and a destructor; its type is
// unknown.
class fn_00426988_Base
{
public:
	fn_00426988_Base(char aKind);
	~fn_00426988_Base();

	char m00;
	void** m04;
	void** m08;
	void** m0c;
};

inline fn_00426988_Base::fn_00426988_Base(char aKind)
{
	m00 = aKind;
	m04 = 0;
	m08 = 0;
	m0c = 0;
}

#include "unsorted/fn_005717f7_vector.h"

// HYPOTHESIS: the base is the vector of pointers destroyed through 0x00571a7a (an allocator byte,
// first, last and end pointers).
inline fn_00426988_Base::~fn_00426988_Base()
{
	((fn_005717f7_vector*)this)->~fn_005717f7_vector();
}

// HYPOTHESIS: the object mdc points to; its destructor is at 0x00524daa.
// Its declaration is shared through the header below.
#include "unsorted/fn_00524daa_Class.h"

class fn_00426988_Class : public fn_00426988_Base
{
public:
	fn_00426988_Class(int aID);
	~fn_00426988_Class();
	void fn_00603dee(void** p);
	void fn_00426aef(int aID, bool aFlag);
	void fn_00426b63(int aID);
	bool fn_00426bac(int aID);
	fn_00524daa_Class* fn_00426bcc();
	bool fn_00426c23(int aValue);
	void fn_00426c5e(int aValue);
	void fn_00426d48(int aValue);
	void fn_00426da7();
	int fn_00426e11();
	int fn_00426e18();
	void fn_00426e1f(int aValue);
	int fn_00426e2c();
	void fn_00426e40(int aIndex, int aValue);
	void fn_00426e61(int aValue, int aIndex);
	int fn_00426e7a(int aIndex);

	int m10[20];
	int m60[20];
	int mb0;
	int mb4;
	int mb8[3];
	int mc4;
	int mc8;
	int mcc;
	char md0;
	int md4;
	int md8;
	fn_00524daa_Class* mdc;
	int me0;
	int me4;
};

#endif	// fn_00426988_Class_h
