//	fn_006ed560_object.h: the keyed object that runs over a byte buffer, and the counted pointers it
//	returns.
// Evidence:  calls (original names and file unknown)

#ifndef fn_006ed560_object_h
#define fn_006ed560_object_h 1

#include <string>
#include "unsorted/fn_0046de63_Object.h"
#include "unsorted/fn_005d913f_object.h"

// HYPOTHESIS: the object 0x006ee3d0 returns by value: a counted pointer to an
// fn_0046de63_object, cleared when empty and released by its inlined destructor (0x005d9f33).
class fn_006ee3d0_result
{
public:
    fn_006ee3d0_result() : m00(0) {}
    ~fn_006ee3d0_result();
#ifdef FN_006EE3D0_RESULT_EXPANDED
    static void release(fn_0046de63_object *object)
    {
        if (::InterlockedDecrement(&object->m04) <= 0)
            delete (fn_0046de63_Object *)object;
    }
#endif

    fn_0046de63_object *m00;
};

inline fn_006ee3d0_result::~fn_006ee3d0_result()
{
    if (m00)
#ifdef FN_006EE3D0_RESULT_EXPANDED	// MATCH-ONLY: for the unit whose original expands the release
        release(m00);
#else
        ((fn_0046de63_Object *)m00)->fn_0046de63();
#endif
}

// HYPOTHESIS: the object 0x006ee740 returns by value: a counted pointer to an
// fn_0046de63_object, released by its inlined destructor. It may be the same type as
// fn_006ee3d0_result.
class fn_006ee740_result
{
public:
    ~fn_006ee740_result();

    fn_0046de63_object *m00;
};

inline fn_006ee740_result::~fn_006ee740_result()
{
    if (m00)
#ifdef FN_006EE3D0_RESULT_EXPANDED	// MATCH-ONLY: for the unit whose original expands the release
        fn_006ee3d0_result::release(m00);
#else
        m00->FUN_0046de63();
#endif
}

// HYPOTHESIS: an object 0x006ed560 (763 bytes, in the SDK's code) fills from a byte buffer
// and its length; 0x10b4 bytes, built by 0x006ed510, run over a buffer by 0x006ee3d0 and
// destroyed by 0x005d9e48. Its name and purpose are not known.
class fn_006ed560_object
{
public:
    fn_006ed560_object();
    ~fn_006ed560_object();
    bool fn_006ed560(const unsigned char *data, unsigned int size);
    void fn_006eead0(int size);	// HYPOTHESIS: makes a new key of that many bytes
    fn_006ee3d0_result fn_006ee3d0(long data, long size);
    fn_006ee740_result fn_006ee740(const unsigned char *data, unsigned int size);

    char m_0x00[0x1048];
    // HYPOTHESIS: two strings, destroyed by 0x005d9e48 through 0x005da20a (std::string's _Tidy).
    std::string m1048;
    std::string m1058;
    char m_0x1068[0x4c];
};

#endif	// fn_006ed560_object_h
