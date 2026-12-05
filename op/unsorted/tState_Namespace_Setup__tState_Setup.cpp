// Unit:      unsorted/tState_Namespace_Setup__tState_Setup.cpp
// Functions: 0x0047bc96 to 0x0047c155, 10 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: tState_Namespace_Setup is a namespace; only the members the global's
// initializer needs are declared.
namespace tState_Namespace_Setup
{
    class tState_Setup
    {
    public:
        tState_Setup();
        virtual ~tState_Setup();
    };
}

// FUNCTION: STARFLEETOP 0x0047c100
tState_Namespace_Setup::tState_Setup g_009132a8;
