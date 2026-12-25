//	unsorted/fn_00527afe_Holder.h
//
//	The function of this class is in unsorted/fn_00527000.cpp.

#if !defined( fn_00527afe_Holder_h )
#define fn_00527afe_Holder_h

// HYPOTHESIS: the class is unknown; the symbol table says tSphere, which is declared only in
// unsorted/tSphere.cpp; only the pointer at +0x28 is used.
class fn_00527afe_Holder
{
public:
    char pad[0x28];
    void* m28;
    void* fn_00527afe();
};

#endif
