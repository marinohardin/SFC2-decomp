//	unsorted/tShipRelayS.h
//
//	The functions of this class are in unsorted/tShipRelayS.cpp.

#if !defined( tShipRelayS_h )
#define tShipRelayS_h

// The members' types, as unsorted/fn_0058d7fa_owner.h declares them.
#include "unsorted/fn_0058d7fa_owner.h"

// MATCH-ONLY: the settings at +0x160, which 0x0058dbc3 answers as an int& (the type it was
// written with).
struct fn_0058dbc3_settings
{
	operator int&() { return *reinterpret_cast<int*>( this ); }

	tShipSettings	m_00;
};

// The tree's destructor (0x0058ef73) is in unsorted/fn_0058E2B1.cpp.
#include "unsorted/fn_0058ef73_elem.h"
template<> fn_0058ef73_tree::~_Tree();

// Name from the exe's RTTI (.?AVtShipRelayS@@).
// Base tRelay from the destructor (0x0058da82), which ends in tRelay's.
// HYPOTHESIS: fn_0058d7fa_owner is this class too: the members its constructor fills are the ones
// the destructor ends. Its claimed callers keep that name.
class tShipRelayS : public tRelay
{
public:
	virtual ~tShipRelayS();

	// HYPOTHESIS: a member of this class by its place between the class's virtuals.
	int& fn_0058dbc3();

	// 0x0058db7d, in the place of tDataHandler's slot 3.
	virtual bool	fn_slot3( void );
	// 0x0058dbe6, in the place of tDataHandler's slot 4.
	virtual void	fn_slot4( void );

	fn_0058b434_owner*		m_d0;
	fn_0058ef73_tree		m_d4;
	tCurrentTime			m_e8;
	int						m_118;
	fn_005717f7_vector		m_11c;
	fn_005717f7_vector		m_12c;
	fn_005717f7_vector		m_13c;
	fn_005717f7_vector		m_14c;
	fn_005c19a3_Object		m_15c;
	fn_0058dbc3_settings	m_160;
};

typedef char tShipRelayS_size_is_0x18c[ sizeof( tShipRelayS ) == 0x18c ? 1 : -1 ];

#endif
