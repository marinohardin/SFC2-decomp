//	fn_00460b73_class.h: the vector of campaign records and its element.
// Evidence:  calls (original name and file unknown)

#ifndef fn_00460b73_class_h
#define fn_00460b73_class_h 1

#include <memory>
#include <string>
#include "Common/DateAndTime.h"
#include "unsorted/tCampaignInfo.h"

// HYPOTHESIS: a 20-byte value built from a text and a number; it is copied as plain data.
class fn_006cf2d0_object
{
public:
    fn_006cf2d0_object(const std::string &text, long value);

    char pad_000[0x14];
};

// HYPOTHESIS: the record built at 0x0045e5f7; its members are placed by their stack offsets.
// Named by its destructor 0x0045e63a (virtual, so the record derives from tCampaignInfo; its
// scalar deleting destructor is 0x005d426f). Neither the exe nor the SDK names the class.
class fn_0045e63a_record : public tCampaignInfo
{
public:
    fn_0045e63a_record();

    tDateAndTime m_168;
    fn_006cf2d0_object m_178;
};

// HYPOTHESIS: 0x00460b73 is the library's vector fill constructor for 396-byte elements. The
// elements are the records 0x0046062e builds: 0x00460ede assigns them member by member
// (0x00460736, 0x0053e29e, then 20 bytes), 0x0045e63a and 0x0046146c are the compiler's
// destructor and assignment held out of line, and 0x00461406 is the library's _Construct.
class fn_00460b73_class
{
public:
    fn_00460b73_class(unsigned int n, const fn_0045e63a_record &v, const std::allocator<fn_0045e63a_record> &al);
    ~fn_00460b73_class();
    fn_0045e63a_record *end();
    unsigned int size() const;
    void push_back(const fn_0045e63a_record &_X);
    void insert(fn_0045e63a_record *_P, unsigned int _M, const fn_0045e63a_record &_X);
    fn_0045e63a_record *erase(fn_0045e63a_record *_F, fn_0045e63a_record *_L);
    void _Destroy(fn_0045e63a_record *_F, fn_0045e63a_record *_L);
    fn_0045e63a_record *_Ucopy(const fn_0045e63a_record *_F, const fn_0045e63a_record *_L, fn_0045e63a_record *_P);
    void _Ufill(fn_0045e63a_record *_F, unsigned int _N, const fn_0045e63a_record &_X);

    std::allocator<fn_0045e63a_record> allocator;
    fn_0045e63a_record *_First;
    fn_0045e63a_record *_Last;
    fn_0045e63a_record *_End;
};

#endif	// fn_00460b73_class_h
