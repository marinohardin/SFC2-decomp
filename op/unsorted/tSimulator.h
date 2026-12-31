//	tSimulator.h: used by Common/Simulator/Simulator.cpp, Switch/SwitchDirectory.cpp and unsorted/fn_006E5000.cpp.

#if !defined( tSimulator_h )
#define tSimulator_h

namespace nTestSim
{

class tSimulator
{
public:
    tSimulator();
    // MATCH-ONLY: SIMULATOR_AS_POINTER is for the unit that has the constructor as an empty smart
    // pointer's, which the linker shares (0x00720540); SIMULATOR_AS_DOWNLOAD is the same for
    // unsorted/fn_006E5000.cpp (0x006e5440), whose pointer has another destructor: protected, so that
    // its symbol is not the other's.
#ifdef SIMULATOR_AS_DOWNLOAD
protected:
    friend class WONAPI::GetMOTDOp;
#endif
#if defined( SIMULATOR_AS_POINTER ) || defined( SIMULATOR_AS_DOWNLOAD )
    __forceinline ~tSimulator();
#endif

private:
    void*	fReserved;	// HYPOTHESIS: one pointer-sized member at +0x0, cleared by the constructor
};

} // namespace nTestSim

#endif
