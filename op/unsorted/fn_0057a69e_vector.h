//	fn_0057a69e_vector.h: the vector whose push_back is 0x0057a69e.
// Evidence:  calls (original name and file unknown)

#ifndef fn_0057a69e_vector_h
#define fn_0057a69e_vector_h 1

#include "unsorted/fn_0057a66b_value.h"

// HYPOTHESIS: 0x0057a69e is a vector's push_back (insert(end(), 1, x)); last is at +8 and
// 0x0057a716 is the vector's insert(iterator, n, value). The element type is not identified.
typedef fn_0057a66b_value fn_0057a69e_value;

class fn_0057a69e_vector {
public:
    void fn_0057a69e(const fn_0057a69e_value &value);
    void fn_0057a716(fn_0057a69e_value *where, unsigned int count, const fn_0057a69e_value &value);
    unsigned int size() const { return field_4 == 0 ? 0 : field_8 - field_4; }

    int field_0;
    fn_0057a69e_value *field_4;
    fn_0057a69e_value *field_8;
    fn_0057a69e_value *field_c;
};

#endif // fn_0057a69e_vector_h
