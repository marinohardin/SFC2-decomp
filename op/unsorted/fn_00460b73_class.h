//	fn_00460b73_class.h: the vector of campaign records and its element.
// Evidence:  calls (original name and file unknown)

#ifndef fn_00460b73_class_h
#define fn_00460b73_class_h 1

#include <memory>
#include "unsorted/fn_0045e63a_record.h"

// HYPOTHESIS: 0x00460b73 is the library's vector fill constructor for 396-byte elements. The
// elements are the records 0x0046062e builds: 0x00460ede assigns them member by member
// (0x00460736, 0x0053e29e, then 20 bytes), 0x0045e63a and 0x0046146c are the compiler's
// destructor and assignment held out of line, and 0x00461406 is the library's _Construct.
class fn_00460b73_class
{
public:
#if !defined( THREAD_NO_STEPS_OR_STACK_WORK )	// MATCH-ONLY: see Common/Thread/Thread.h
    // MATCH-ONLY: the library vector's default constructor, inline; 0x005d4ee3 has it expanded.
    explicit fn_00460b73_class(const std::allocator<fn_0045e63a_record> &al = std::allocator<fn_0045e63a_record>())
        : allocator(al), _First(0), _Last(0), _End(0) {}
#endif
    fn_00460b73_class(unsigned int n, const fn_0045e63a_record &v, const std::allocator<fn_0045e63a_record> &al);
    ~fn_00460b73_class();
    fn_0045e63a_record *end();
    unsigned int size() const;
    void push_back(const fn_0045e63a_record &_X);
    void insert(fn_0045e63a_record *_P, unsigned int _M, const fn_0045e63a_record &_X);
    fn_0045e63a_record *erase(fn_0045e63a_record *_F, fn_0045e63a_record *_L);
    // HYPOTHESIS: the library's clear(), inline; 0x0045f500 has it expanded.
    void clear() { erase(_First, _Last); }
    void _Destroy(fn_0045e63a_record *_F, fn_0045e63a_record *_L);
    fn_0045e63a_record *_Ucopy(const fn_0045e63a_record *_F, const fn_0045e63a_record *_L, fn_0045e63a_record *_P);
    void _Ufill(fn_0045e63a_record *_F, unsigned int _N, const fn_0045e63a_record &_X);

    std::allocator<fn_0045e63a_record> allocator;
    fn_0045e63a_record *_First;
    fn_0045e63a_record *_Last;
    fn_0045e63a_record *_End;
};

#endif	// fn_00460b73_class_h
