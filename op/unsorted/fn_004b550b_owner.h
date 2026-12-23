//	fn_004b550b_owner.h: the tactical interface object built on a tState_Tactical.
// Evidence:  page (no RTTI: the class has no vtable; original name and file unknown)

#ifndef fn_004b550b_owner_h
#define fn_004b550b_owner_h 1

#include "Tiger/tstring.h"
#include "unsorted/tReconnector.h"
#include "unsorted/tState_Tactical.h"
#include "unsorted/tValueI.h"

// HYPOTHESIS: 0x004b550b and the constructor 0x004b4046 are members of one class: both write the
// byte at +0x1f6, and they lie next to each other. The layout is what the constructor stores; the
// three value objects are bound to the names in the comments.
class fn_004b550b_owner
{
public:
	fn_004b550b_owner( tState_Namespace_Tactical::tState_Tactical *state );
	void fn_004b550b();
	// MATCH-ONLY: the constructor needs about three small inline calls after its value objects are
	// built for VC6 to leave the first one's constructor out of line, as the original does. Which
	// calls the original made is not known; here the three doubles are set through this one.
	void SetDouble( double *value, double newValue ) { *value = newValue; }

	char	pad00[0x4];
	bool	m_04;
	char	pad05[0x3];
	int		m_08;
	int		m_0c;
	int		m_10;
	int		m_14;
	bool	m_18;
	char	pad19[0x4f];
	int		m_68;
	tReconnector	m_6c;
	char	pada8[0x9];
	bool	m_b1;
	char	padb2[0x2];
	int		m_b4;
	double	m_b8;
	double	m_c0;
	char	padc8[0x8];
	double	m_d0;
	int		m_d8;
	int		m_dc;
	int		m_e0;
	int		m_e4;
	int		m_e8;
	int		m_ec;
	int		m_f0;
	int		m_f4;
	int		m_f8;
	// HYPOTHESIS: volatile, as m_10c: the constructor clears these two with a plain store, in
	// order, and every other flag with a read-modify-write.
	volatile bool	m_fc;
	bool	m_fd;
	char	padfe[0xa];
	int		m_108;
	volatile bool	m_10c;
	char	pad10d[0x3];
	int		m_110;
	char	pad114[0x10];
	int		m_124;
	tValueI<tString>	m_128;	// "PlayerGameTime"
	tValueI<tString>	m_168;	// "PlayerEventTime"
	tValueI<tString>	m_1a8;	// "TacticalChatText"
	bool	m_1e8;
	char	pad1e9[0x3];
	tState_Namespace_Tactical::tState_Tactical	*m_1ec;
	int		m_1f0;
	bool	m_1f4;
	bool	m_1f5;
	char	m_1f6;
	bool	m_1f7;
	fn_004b7f9e_Rect	m_1f8;
	bool	m_208;
};

#endif	// fn_004b550b_owner_h
