//	unsorted/tMissionMatcherRelayS.h
//
//	The functions are in unsorted/tMissionMatcherRelayS.cpp.
//
#if !defined( tMissionMatcherRelayS_h )
#define tMissionMatcherRelayS_h

#include "unsorted/fn_00586198_owner.h"
#include "unsorted/tRelay.h"

class tMissionMatcherCtlrS;

// Name from the exe's RTTI (.?AVtMissionMatcherRelayS@@).
// Base tRelay from the destructor (0x0058621a), which ends in tRelay's.
// HYPOTHESIS: fn_00586198_owner is this class too: the members its constructor fills are the ones
// the destructor ends. Its claimed callers keep that name.
class tMissionMatcherRelayS : public tRelay
{
public:
	virtual ~tMissionMatcherRelayS();		// STARFLEETOP 0x0058621a

	// HYPOTHESIS: a member of this class by its place between the class's virtuals.
	void fn_005862e3();

	// 0x0058629d, in the place of tDataHandler's slot 3; calls tRelay's slot 13 under the optex.
	virtual bool	fn_slot3( void );
	// 0x00586301, in the place of tDataHandler's slot 4.
	virtual void	fn_slot4( void );

protected:
	// +0xd0: the destructor deletes it through slot 0 under the optex; the constructor
	// (0x00586198) builds it with tMissionMatcherCtlrS's (0x00582a19).
	tMissionMatcherCtlrS*	field_d0;
	// +0xd4: 0x005866b3 stores it under the optex.
	void*			field_d4;
	// +0xd8: the constructor (0x005829e7) and the destructor (0x005829f3) are all that is known.
	fn_00586198_other	field_d8;
};

#endif
