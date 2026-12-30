//	fn_004b550b_owner.h: the tactical interface object built on a tState_Tactical.
// Evidence:  page (no RTTI: the class has no vtable; original name and file unknown)

#ifndef fn_004b550b_owner_h
#define fn_004b550b_owner_h 1

#include "Tiger/tstring.h"
#include "unsorted/tArea6Panel.h"
#include "unsorted/tPlayerShadow.h"
#include "unsorted/tReconnector.h"
#include "unsorted/tState_Tactical.h"
#include "unsorted/tValueI.h"

class tArea3Panel;
class tArea5Schematic;
class tArea7Schematic;
class tVisObject;
class fn_004d3ef7_object;

void fn_005d80e0( void * );

// HYPOTHESIS: the class of the six objects at +0xe4 to +0xf8 of the class below (perhaps more than
// one class). The original calls the empty body at 0x005d80e0, which the linker shares among
// classes, with the object in ecx and nothing pushed: an out-of-line, non-virtual destructor.
class fn_005d80e0_Object
{
public:
	~fn_005d80e0_Object();
	// HYPOTHESIS: 0x004b52fe and 0x004b5513 call it on these objects with a control's name, a
	// rate and two positions; the meaning of the last three is not known.
	void fn_004be86a( const char *name, float param_2, int param_3, int param_4 );
};

// HYPOTHESIS: the class of the object at +0x124 of the class below, which has no name yet; only
// slot 5, which takes the last three arguments of 0x004be86a, is known (0x004b5513).
class fn_004b5513_object
{
public:
	virtual void vfunction1();
	virtual void vfunction2();
	virtual void vfunction3();
	virtual void vfunction4();
	virtual void vfunction5();
	virtual void vfunction6( float param_1, int param_2, int param_3 );
};

// MATCH-ONLY: the call goes through the one name the symbol table has for the shared body, a free
// function, called with the object in ecx as an out-of-line destructor of this class would be.
inline fn_005d80e0_Object::~fn_005d80e0_Object()
{
	typedef void (__fastcall *fn_005d80e0_Call)( void * );
	( (fn_005d80e0_Call)fn_005d80e0 )( this );
}

// HYPOTHESIS: 0x004b550b and the constructor 0x004b4046 are members of one class: both write the
// byte at +0x1f6, and they lie next to each other. The layout is what the constructor stores; the
// three value objects are bound to the names in the comments.
class fn_004b550b_owner
{
public:
	fn_004b550b_owner( tState_Namespace_Tactical::tState_Tactical *state );
	~fn_004b550b_owner();
	void fn_004b550b();
	// HYPOTHESIS: a member; 0x004bc197 calls it on the same object just before 0x004b550b.
	void fn_004b5513();
	bool fn_004b4482();
	void fn_004b49d6();
	bool fn_004b52fe();
	void fn_004b54d6();	// 0x004b5776 calls it on this object; it does not use it
	void fn_004b54e2();
	void fn_004b5623();
	void fn_004b5737();
#ifdef fn_004b550b_owner_fn_004b5776_member	// MATCH-ONLY: only the tactical state's unit sets it, so that no other unit changes
	// HYPOTHESIS: handles a message; 0x004abadd calls it on this object with the message it took.
	void fn_004b5776( c_0046aa10_message *msg );
#endif
	void fn_004b6248();
	void fn_004b6298();
	// MATCH-ONLY: the constructor needs about three small inline calls after its value objects are
	// built for VC6 to leave the first one's constructor out of line, as the original does. Which
	// calls the original made is not known; here the three doubles are set through this one.
	void SetDouble( double *value, double newValue ) { *value = newValue; }

	char	pad00[0x4];
	bool	m_04;
	char	pad05[0x3];
	// 0x004b4482 makes m_0c and m_10; the destructor deletes all four through slot 0.
	// HYPOTHESIS: m_08 and m_14 are panels of area 3. m_08 is the panel shown; the destructor
	// clears it when it is m_14.
	tArea3Panel	*m_08;
	tArea5Schematic	*m_0c;
	tArea7Schematic	*m_10;
	tArea3Panel	*m_14;
	char	m_18[0x50];		// a control name; the destructor unregisters it when m_68 is set
	int		m_68;
	tReconnector	m_6c;
	// HYPOTHESIS: 0x004b52fe hands it the player's ship through slot 3, which takes one argument,
	// and then connects m_6c to it.
	tPlayerShadow	*m_ac;
	char	padb0[0x1];
	bool	m_b1;
	char	padb2[0x2];
	int		m_b4;
	double	m_b8;
	double	m_c0;
	double	m_c8;		// HYPOTHESIS: the time m_c0 counts from (0x004b49d6)
	double	m_d0;
	int		m_d8;
	int		m_dc;
	int		m_e0;
	fn_005d80e0_Object	*m_e4;
	fn_005d80e0_Object	*m_e8;
	fn_005d80e0_Object	*m_ec;
	fn_005d80e0_Object	*m_f0;
	fn_005d80e0_Object	*m_f4;
	fn_005d80e0_Object	*m_f8;
	// HYPOTHESIS: volatile, as m_10c: the constructor clears these two with a plain store, in
	// order, and every other flag with a read-modify-write. m_fc is an iTruth: 0x004b49d6 gathers
	// six answers into it with byte-wide ors, which VC6 does not make for a bool.
	volatile iTruth	m_fc;
	bool	m_fd;
	char	padfe[0x2];
	int		m_100;		// HYPOTHESIS: a flag, from 0x004b5737
	char	pad104[0x4];
	int		m_108;
	volatile bool	m_10c;
	char	pad10d[0x3];
	tVisObject	*m_110;		// "HETBackground"
	char	pad114[0x4];
	fn_004d3ef7_object	*m_118;	// "ShipSpeed800"
	tVisObject	*m_11c;		// the tactical chat's form
	void	*m_120;		// HYPOTHESIS: the part at +0x100 of what the ship's slot 79 returns, or null
	fn_004b5513_object	*m_124;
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
