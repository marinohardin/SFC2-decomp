//	unsorted/tShipRelayS.h
//
//	The functions of this class are in unsorted/tShipRelayS.cpp.

#if !defined( tShipRelayS_h )
#define tShipRelayS_h

#include "Common/Thread/Optex.h"
#include "Switch/AsyncDataHandler.h"

// Name from the exe's RTTI (.?AVtShipRelayS@@).
// HYPOTHESIS: derived from nSwitch::tAsyncDataHandler, through tRelay: the table at 0x007b3344 keeps
// tAsyncDataHandler's slots 5, 11 and 12 and tRelay's slot 13 (0x005d3c14). tRelay's members are
// still written out here, under the names the functions below use.
// The type of what lies at +0x160 is not known; int is a stand-in for it.
class tShipRelayS : public nSwitch::tAsyncDataHandler
{
public:
	// HYPOTHESIS: a member of this class by its place between the class's virtuals.
	int& fn_0058dbc3();

	// 0x0058db7d, in the place of tDataHandler's slot 3.
	virtual bool	fn_slot3( void );
	// 0x0058dbe6, in the place of tDataHandler's slot 4.
	virtual void	fn_slot4( void );
	// HYPOTHESIS: 0x0058db7d calls the slot at +0x34; its signature is not recovered.
	virtual void	fn_slot13( void );

	tOptex	m_b8;
	char	padcc[0x160 - 0xb8 - sizeof(tOptex)];
	int		m_160;
};

#endif
