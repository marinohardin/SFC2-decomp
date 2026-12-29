//	fn_0057a66b_vector.h: the vector whose destructor is 0x0057a66b.
// Evidence:  calls (original name and file unknown)

#ifndef fn_0057a66b_vector_h
#define fn_0057a66b_vector_h 1

#include <memory>

class fn_0057a66b_value;

// HYPOTHESIS: a library vector (first +4, last +8, end +0xc) over 0x4c-byte elements.
class fn_0057a66b_vector {
public:
    // MATCH-ONLY: the library vector's default constructor, inline (0x0057727b expands it).
    explicit fn_0057a66b_vector(const std::allocator<char>& al = std::allocator<char>())
        : field_0(al), field_4(0), field_8(0), field_c(0) {}
    void fn_0057a66b();
    // MATCH-ONLY: serves 0x005776a5, whose member destruction calls 0x0057a66b directly; the
    // function is claimed under its placeholder name, so the destructor forwards to it.
    ~fn_0057a66b_vector() { fn_0057a66b(); }
    fn_0057a66b_value *fn_0057a6af(fn_0057a66b_value *first, fn_0057a66b_value *last);
    // HYPOTHESIS: the library's clear(), inlined: an erase of the whole range (0x005794ec).
    fn_0057a66b_value *begin() { return field_4; }
    fn_0057a66b_value *end() { return field_8; }
    void clear() { fn_0057a6af(begin(), end()); }

    std::allocator<char> field_0;
    fn_0057a66b_value *field_4;
    fn_0057a66b_value *field_8;
    fn_0057a66b_value *field_c;
};

#endif // fn_0057a66b_vector_h
