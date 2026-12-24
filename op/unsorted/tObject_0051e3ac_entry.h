//	tObject_0051e3ac_entry.h: the entry of the captains' and the admiral's target vectors.
// Evidence:  0x0051e3ac and 0x0051c6fc (original name and file unknown)

#ifndef tObject_0051e3ac_entry_h
#define tObject_0051e3ac_entry_h 1

// HYPOTHESIS: an entry of the vector at 0x3a34 of tAICaptain, 0x10 bytes, as 0x0051e3ac builds
// it: an ID, the value 0x0042750a returns for it (-1 until then), a value, and a flag.
struct tObject_0051e3ac_entry
{
	tObject_0051e3ac_entry(int aID, int aValue);
	tObject_0051e3ac_entry(int aID);
	tObject_0051e3ac_entry();

	int fID;                                // +0x0
	int fRelation;                          // +0x4
	int fValue;                             // +0x8
	bool fFlag;                             // +0xc
};

inline tObject_0051e3ac_entry::tObject_0051e3ac_entry(int aID, int aValue)
{
	fRelation = -1;
	fFlag = false;
	fID = aID;
	fValue = aValue;
}

// HYPOTHESIS: an entry without a value yet, as 0x0051c6fc builds it.
inline tObject_0051e3ac_entry::tObject_0051e3ac_entry(int aID)
{
	fRelation = -1;
	fValue = 0;
	fFlag = false;
	fID = aID;
}

// HYPOTHESIS: an entry that names no ship, as 0x0051c81f starts its locals.
inline tObject_0051e3ac_entry::tObject_0051e3ac_entry()
{
	fID = -1;
	fRelation = -1;
	fValue = 0;
	fFlag = false;
}

#endif	// tObject_0051e3ac_entry_h
