//	tSimulator.h: used by Common/Simulator/Simulator.cpp and Switch/SwitchDirectory.cpp.

#if !defined( tSimulator_h )
#define tSimulator_h

namespace nTestSim
{

class tSimulator
{
public:
    tSimulator();
#ifdef SIMULATOR_AS_POINTER	// MATCH-ONLY: for the unit that has the constructor as an empty smart pointer's, which the linker shares (0x00720540)
    __forceinline ~tSimulator();
#endif

private:
    void*	fReserved;	// HYPOTHESIS: one pointer-sized member at +0x0, cleared by the constructor
};

} // namespace nTestSim

#endif
