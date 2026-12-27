//	tObject_006e3240.h: a growable buffer, the byte block it hands out and the pointer that holds it.
// Evidence:  calls (original names and file unknown)

#if !defined( tObject_006e3240_h )
#define tObject_006e3240_h

#include <string>
#include "unsorted/fn_0046de63_Object.h"

class tRef_006e15b0;

// HYPOTHESIS: a growable buffer; m10 is the block, m08 its capacity and m0c
// the bytes in use.
class tObject_006e3240
{
public:
	void FUN_006e3240();
	void FUN_006e3270();
	void FUN_006e32f0(int param_1);
	void FUN_006e3320(unsigned long param_1);
	void FUN_006e3370(unsigned long param_1);
	void FUN_006e3390(int param_1);
	void FUN_006e33b0(const void* param_1, int param_2);
	void FUN_006e33f0(unsigned char param_1);
	void FUN_006e3400(bool param_1);
	void FUN_006e3420(unsigned short param_1);
	void FUN_006e3430(unsigned long param_1);
	void FUN_006e3440(unsigned long param_1, unsigned char param_2);
	// HYPOTHESIS: the string is VC6's std::string (data at +4, length at +8,
	// c_str falling back to the shared empty string).
	void FUN_006e3480(const std::string& param_1, unsigned char param_2);
	// HYPOTHESIS: the wide form of FUN_006e3480 (std::wstring, two bytes per
	// character).
	void FUN_006e34c0(const std::wstring& param_1, unsigned char param_2);
	void FUN_006e3500(int param_1, const void* param_2, int param_3);
	void FUN_006e3530(int param_1, unsigned char param_2);
	void FUN_006e3550(int param_1, unsigned short param_2);
	tRef_006e15b0 FUN_006e3570();

	char m00[0x4];
	unsigned char m04;
	char m05[0x3];
	unsigned long m08;
	unsigned long m0c;
	char* m10;
};

// HYPOTHESIS: the reference-counted byte block FUN_006e3570 hands out; its
// constructor at 0x006e15b0 takes the data, the length and an ownership flag.
class tObject_006e15b0
{
public:
	tObject_006e15b0(const void* data, unsigned long length, bool owned);
	tObject_006e15b0* fn_addref();

	char m00[0x4];
	long mRefCount;
	const void* m08;	// HYPOTHESIS: the data
	unsigned long m0c;	// HYPOTHESIS: its length
};

// HYPOTHESIS: the smart pointer returned by value; the exe inlines its
// constructor.
class tRef_006e15b0
{
public:
	// HYPOTHESIS: inline; 0x006e5790 stores a null pointer where it has no block to return.
	tRef_006e15b0() : mPtr( 0 ) {}
	tRef_006e15b0(tObject_006e15b0* object);
	~tRef_006e15b0();
	// HYPOTHESIS: inline; 0x005d887a loads the pointer before it pushes the argument after it.
	tObject_006e15b0* get() const { return mPtr; }
#ifdef TREF_006E15B0_EXPANDED	// MATCH-ONLY: for the units whose original expands the release
	tRef_006e15b0& operator=(tObject_006e15b0* object)
	{
		if (mPtr != object) {
			if (mPtr)
				release(mPtr);
			mPtr = object ? (::InterlockedIncrement(&object->mRefCount), object) : 0;
		}
		return *this;
	}
	tRef_006e15b0& operator=(const tRef_006e15b0& other) { return operator=(other.mPtr); }
	static void release(tObject_006e15b0* object)
	{
		if (::InterlockedDecrement(&object->mRefCount) <= 0)
			delete reinterpret_cast<fn_0046de63_Object*>(object);
	}
#endif

	tObject_006e15b0* mPtr;
};

// HYPOTHESIS: inline; 0x005d870f, 0x005d887a and 0x005d8940 expand it.
inline tRef_006e15b0::~tRef_006e15b0()
{
	if (mPtr)
#ifdef TREF_006E15B0_EXPANDED
		release(mPtr);
#else
		reinterpret_cast<fn_0046de63_Object*>(mPtr)->fn_0046de63();
#endif
}

#ifdef tRef_006e15b0_CONSTRUCTOR	// MATCH-ONLY: for the units that make such a pointer; windows.h comes first
// HYPOTHESIS: the add half of the reference count; the exe inlines it.
inline tObject_006e15b0* tObject_006e15b0::fn_addref()
{
	::InterlockedIncrement(&mRefCount);
	return this;
}

inline tRef_006e15b0::tRef_006e15b0(tObject_006e15b0* object)
{
	mPtr = object ? object->fn_addref() : 0;
}
#endif

#endif
