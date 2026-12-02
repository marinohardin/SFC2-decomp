// Unit:      unsorted/fn_00527000.cpp
// Functions: 0x00527908 to 0x00527c83, 16 in op/UNITS.tsv

// HYPOTHESIS: the class is unknown; the callee works on this and the address of the member at +0x48 is returned.
class fn_00527958_Holder
{
public:
    char pad[0x48];
    int m48;
    void fn_00527972();
    int* fn_00527958();
};

// FUNCTION: STARFLEETOP 0x00527958
int* fn_00527958_Holder::fn_00527958()
{
    fn_00527972();
    return &m48;
}
