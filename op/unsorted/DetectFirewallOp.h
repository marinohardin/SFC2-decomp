//	DetectFirewallOp.h: WONAPI::DetectFirewallOp.
// Evidence:  class (RTTI; original file unknown)

#ifndef DetectFirewallOp_h
#define DetectFirewallOp_h 1

// MATCH-ONLY: the unit of the class's members (unsorted/fn_006E4000.cpp) sees the base its
// constructor calls; WonLogon.cpp, which makes the operation, sees AsyncOpWithTracker.
#ifdef DETECTFIREWALLOP_MEMBERS
#include "unsorted/fn_006d4b60_owner.h"
#define DETECTFIREWALLOP_BASE WONAPI::ServerRequestOp
#else
#include "unsorted/WONAPI__AsyncOpWithTracker.h"
#define DETECTFIREWALLOP_BASE WONAPI::AsyncOpWithTracker
#endif

class fn_0046de63_object;
#ifdef DETECTFIREWALLOP_MEMBERS
// HYPOTHESIS: the counted pointer of fn_006d4b60_owner.h.
struct fn_006e4900_ref
{
	fn_006e4900_ref() : m_00( 0 ) {}
	~fn_006e4900_ref()
	{
		if( m_00 )
			fn_006d4b60_ref< fn_006e0520_owner >::release( m_00 );
	}
	fn_006e0520_owner* m_00;
};
#endif

// Name from the exe's RTTI; 0x005d6258 allocates 0xec bytes. As with GetDirOp, the bases in between
// are kept in the unnamed bytes.
// HYPOTHESIS: the parameter's type, and the meaning of the members.
namespace WONAPI { class DetectFirewallOp : public DETECTFIREWALLOP_BASE
	{
	public:
		DetectFirewallOp( fn_0046de63_object* servers );	// 0x006e4900
#ifdef DETECTFIREWALLOP_MEMBERS
		void fn_006e4bc0();
		void fn_006e4ce0();
		int fn_006e4d30();
		int fn_006e4e70();
#else

	private:
		char field_80[ 0xdc - 0x80 ];
#endif

	public:
		unsigned short field_dc;	// the port to test
		long field_e0;	// HYPOTHESIS: a time in seconds

#ifdef DETECTFIREWALLOP_MEMBERS
		fn_006e4900_ref field_e4;	// HYPOTHESIS: a counted operation it has started
#else
	private:
		char field_e4[ 0xe8 - 0xe4 ];
#endif

	public:
		bool field_e8;
	};
}

#endif	// DetectFirewallOp_h
