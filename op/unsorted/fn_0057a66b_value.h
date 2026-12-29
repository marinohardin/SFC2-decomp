//	fn_0057a66b_value.h: the element of the vector whose destructor is 0x0057a66b.
// Evidence:  calls (original name and file unknown)

#ifndef fn_0057a66b_value_h
#define fn_0057a66b_value_h 1

// HYPOTHESIS: 0x0057a66b is a vector's tidy (first +4, last +8, end +0xc) over 0x4c-byte
// elements whose destructor is 0x00579ad8; the element type is not identified yet. The element
// is a 0x48-byte part whose assignment is 0x00716ff0, then a dword at +0x48 (from 0x0057a6af).
class fn_0057a66b_part {
public:
    fn_0057a66b_part(const fn_0057a66b_part &other);
    fn_0057a66b_part &operator=(const fn_0057a66b_part &other);

    char field_0[0x48];
};

class fn_0057a66b_value {
public:
    ~fn_0057a66b_value();

    fn_0057a66b_part field_0;
    int field_48;
};

#endif // fn_0057a66b_value_h
