#if !defined( fn_00402cf9_Vec_h )
#define fn_00402cf9_Vec_h

#include <memory>

// HYPOTHESIS: container clear of 0xb8-byte elements with a virtual destructor; names are placeholders.
class fn_00402cf9_Elem
{
public:
    virtual ~fn_00402cf9_Elem();
    char pad[0xb4];
};
class fn_00402cf9_Vec
{
public:
    // HYPOTHESIS: the layout is a std::vector; its constructor and destructor are inline.
    fn_00402cf9_Vec(const std::allocator<fn_00402cf9_Elem>& a = std::allocator<fn_00402cf9_Elem>())
        : m0(a), m4(0), m8(0), mc(0) {}
    ~fn_00402cf9_Vec() { fn_00402cf9(); }
    void fn_00402cf9();
    std::allocator<fn_00402cf9_Elem> m0;
    fn_00402cf9_Elem* m4;
    fn_00402cf9_Elem* m8;
    fn_00402cf9_Elem* mc;
};

#endif
