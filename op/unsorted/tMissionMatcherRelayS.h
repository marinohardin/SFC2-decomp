//	unsorted/tMissionMatcherRelayS.h
//
//	The functions are in unsorted/tMissionMatcherRelayS.cpp.
//
#if !defined( tMissionMatcherRelayS_h )
#define tMissionMatcherRelayS_h

#include "Common/Callback.h"
#include "Common/Thread/Optex.h"
#include "Switch/DataHandler.h"

namespace nSwitch { class tAsyncProcedure; }

// Name from the exe's RTTI (.?AVtMissionMatcherRelayS@@).
// HYPOTHESIS: derived from nSwitch::tDataHandler, perhaps indirectly: 0x005862e3 calls the
// virtual at +0x1c on its own object and releases the result through a tRefCount at +0xc, as
// tDataHandler's slot 7 returns it.
class tMissionMatcherRelayS : public nSwitch::tDataHandler
{
public:
	// HYPOTHESIS: a member of this class by its place between the class's virtuals.
	void fn_005862e3();

	// 0x0058629d, in the place of tDataHandler's slot 3.
	virtual bool	fn_slot3( void );
	// 0x00586301, in the place of tDataHandler's slot 4.
	virtual void	fn_slot4( void );
	// HYPOTHESIS: the table at 0x007b30f0 has three slots after the base's destructor; 0x0058629d
	// calls the last, at +0x34. 0x00586301 calls the first, at +0x2c, with an index and a
	// callback, as nSwitch::tAsyncDataHandler's slot 11 takes them. The signatures of the other
	// two are not recovered.
	virtual void	fn_slot11( int32u arg, tCallback<nSwitch::tAsyncProcedure**>* callback );
	virtual void	fn_slot12( int16 param_1 );	// the argument from 0x0057e0d4
	virtual void	fn_slot13( void );

protected:
	// +0xb4: not recovered.
	int32u			f_b4;
	// +0xb8: the optex slot 3 holds around its call.
	tOptex			f_b8;
};

#endif
