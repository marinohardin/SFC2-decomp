// unsorted/fn_00460c1d_class.h

#if !defined( fn_00460c1d_class_h )
#define fn_00460c1d_class_h

#include <memory>

// HYPOTHESIS: 0x00460c1d is the library's vector destructor for 364-byte elements whose
// destructor is 0x005db882; the element type is not identified.
class fn_005db882_object
{
public:
    ~fn_005db882_object();

    char pad_000[0x16c];
};

class fn_00460c1d_class
{
public:
    // The library's default constructor, expanded in 0x005daf4f.
    explicit fn_00460c1d_class(const std::allocator<fn_005db882_object> &_Al = std::allocator<fn_005db882_object>())
        : allocator(_Al), _First(0), _Last(0), _End(0) {}
    ~fn_00460c1d_class();
    void _Destroy(fn_005db882_object *_F, fn_005db882_object *_L);

    std::allocator<fn_005db882_object> allocator;
    fn_005db882_object *_First;
    fn_005db882_object *_Last;
    fn_005db882_object *_End;
};

#endif
