#ifndef fn_00461875_Iterator_h
#define fn_00461875_Iterator_h 1

// HYPOTHESIS: an output iterator of the library's uninitialized-copy helper: a polymorphic
// object whose second virtual constructs one element, carrying two words of state.
class fn_00461875_Iterator
{
public:
    virtual void fn_vfunction0();
    virtual void fn_vfunction1();
    virtual void fn_vfunction2(void* _P);
    // HYPOTHESIS: an empty inline destructor; the original's frame unwinds the by-value copy.
    ~fn_00461875_Iterator() {}
    int _A;
    int _B;
};

#endif
