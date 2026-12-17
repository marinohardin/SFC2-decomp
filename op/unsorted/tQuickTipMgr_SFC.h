//	tQuickTipMgr_SFC.h: tQuickTipMgr_SFC, the quick-tip manager, its base and the tip text it shows.
// Evidence:  class (RTTI: tQuickTipMgr_SFC is a tQuickTipMgr_Base, vftable 0x007a3c4c;
// tQuickTipMgr_Base vftable 0x007a3c64; tQuickTipMgr_SFC::tQuickTipText is a tVisObject,
// vftable 0x007a3ba8, constructor 0x004c765f; original file unknown)

#ifndef tQuickTipMgr_SFC_h
#define tQuickTipMgr_SFC_h 1


// The vftable (0x007a3c64) holds the deleting destructor (0x004c7a4e) and four _purecall slots.
// HYPOTHESIS: the four pure slots are not declared; their signatures are not known yet.
class tQuickTipMgr_Base
{
public:
	virtual ~tQuickTipMgr_Base();	// 0x004c7a47
};

typedef char tQuickTipMgr_Base_size_is_0x4[ sizeof( tQuickTipMgr_Base ) == 0x4 ? 1 : -1 ];

// Object size 8 (RTTI class recovery). Its vftable overrides the base's four slots (0x005d80e0,
// 0x004c79ca, 0x004c7a6b, 0x004c7a85), not declared yet. 0x004c7a8f creates the tip text when
// field_4 is empty (0x94 bytes, constructed with this) and keeps it there.
class tQuickTipMgr_SFC : public tQuickTipMgr_Base
{
public:
	class tQuickTipText;

	tQuickTipMgr_SFC();	// 0x004c79eb
	virtual ~tQuickTipMgr_SFC();	// 0x004c7a14
	// HYPOTHESIS: 0x004c79e6 clears field_4 (this in ecx, no argument); the tip text's
	// destructor calls it on its owner.
	void fn_004c79e6();

	tQuickTipText *field_4;
};

typedef char tQuickTipMgr_SFC_size_is_0x8[ sizeof( tQuickTipMgr_SFC ) == 0x8 ? 1 : -1 ];

#endif
