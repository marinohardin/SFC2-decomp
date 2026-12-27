//	fn_005d913f_object.h: a string with a counted pointer, and the object it points to.
// Evidence:  calls (original names and files unknown)

#ifndef fn_005d913f_object_h
#define fn_005d913f_object_h 1

// MATCH-ONLY: the switch of unsorted/fn_006ed560_object.h, for the same string members.
#ifdef FN_006ED560_OBJECT_FN_005DA180_STRING
#include "unsorted/fn_005da180_string.h"
#else
#include <string>
#endif

// HYPOTHESIS: 0x0046de63 is a non-virtual member called on a held pointer (a release
// or close); its class is not known yet.
class fn_0046de63_object
{
public:
    fn_0046de63_object(const char *data, unsigned long size, int param_3);
    void FUN_0046de63();

    long m00;
    long m04; // HYPOTHESIS: a reference count, raised with InterlockedIncrement on copy
    long m08;
    long m0c;
};

// HYPOTHESIS: an object holding a std::string at +0x00 (its destructor is the inlined
// _Tidy(true) at the end) and a pointer at +0x10.
class fn_005d913f_object
{
public:
    fn_005d913f_object(const fn_005d913f_object &other);
    ~fn_005d913f_object();

    std::string m00;
    fn_0046de63_object *m10;
};

#endif
