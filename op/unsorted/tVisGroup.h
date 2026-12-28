//	tVisGroup.h: tVisGroup, a visual object that holds others.
// Evidence:  class (RTTI: tVisGroup type descriptor 0x0084d040, vftable 0x007b7d18, 40 slots,
// base tVisObject; original file unknown). Object size 0xd4: the highest store of the constructor 0x0067da80 is the
// word at +0xd0, and tRadioGroup puts its second vftable at +0xd4 (the exact tFleetEntry constructor).

#ifndef tVisGroup_h
#define tVisGroup_h 1

#include "unsorted/tVisObject.h"
#include "Tiger/tstring.h"
#include <list>
#include <map>
#ifdef TMACHINE_WRITTEN_OUT_MEMBERS	// MATCH-ONLY: see tMachine
#include "unsorted/c_00678500_members.h"
#include "unsorted/fn_0067eba0_tree.h"
class tThread;
#endif

class tVisGroup;
class c_00678500;

// HYPOTHESIS: the part of tMachine at +4, built as one object: the original keeps its address
// apart from tMachine's, and stores the int only once the tString is constructed.
struct c_tMachine_Field04
{
	c_tMachine_Field04()
	{
		field_24 = 0;
	}
	~c_tMachine_Field04();	// 0x0067eba0

#ifdef TMACHINE_WRITTEN_OUT_MEMBERS
	c_00678500_members::vector	field_00;
	fn_0067eba0_tree	field_10;
#else
	std::vector< void * >	field_00;
	std::map< tString, int, less_ss >	field_10;
#endif
	int	field_24;
	tString	field_28;
};

// tMachine: vftable 0x007b7dbc, 0x6c bytes, destroyed by 0x0067f490 (the name is the analysis's).
// HYPOTHESIS: the member types past the map are read from tVisGroup's constructor alone; the
// element types of the vector and the list are not known.
class tMachine
{
public:
	tMachine()
	{
		field_68 = 0;
		field_64 = 1;
		field_54 = 0;
	}
	virtual ~tMachine();
	// HYPOTHESIS: 0x0067f010 takes the group and a pointer into an event record, and answers
	// whether the machine handled it.
	bool fn_0067f010( tVisGroup *group, int *data );
	void fn_0067f090( tVisGroup *group, int param_2, int param_3 );
	// HYPOTHESIS: takes the group as fn_0067f090 does; tControl's slot 29 (0x004c095a) calls it
	// on its +0x74 with itself.
	void fn_0067f400( tVisGroup *group );
	// HYPOTHESIS: builds the machine from the asset's description (tVarButtonGroup's slot 36,
	// 0x004bebc9, passes the tVisGroupAsset's +0x6c).
	void fn_0067ed50( const c_00678500 &desc );

#ifdef TMACHINE_WRITTEN_OUT_MEMBERS
	// MATCH-ONLY: seen by the unit of the destructor alone. c_00678500_members is the same member
	// with the library's containers written out, whose destructors the original expands; the list's
	// erase (0x006dd880) is folded with that of a list of tThread pointers.
	c_00678500_members	field_04;
	int	field_54;
	std::list< tThread * >	field_58;
#else
	c_tMachine_Field04	field_04;
	int	field_54;
	std::list< void * >	field_58;
#endif
	int	field_64;
	int	field_68;

#ifdef TMACHINE_SPELLED_DELETING_DESTRUCTOR	// MATCH-ONLY: seen by the unit of 0x0067eb80 alone; declaring it in every unit changes 0x0048e7be
	void *scalar_deleting_destructor( unsigned char flags );
#endif
#ifdef TMACHINE_WRITTEN_OUT_MEMBERS	// MATCH-ONLY: the list's element type is this variant's
	// HYPOTHESIS: points the iterator at the thread of an id and says whether there is one.
	bool fn_0067f450( std::list< tThread * >::iterator &it, int id );
#endif
};

// HYPOTHESIS: tFleetEntry.h still declares a reduced tVisGroup of its own; it must include this
// header instead (HEADER REQUEST in the lane notes). Slot n of the vftable is vfunction(n+1),
// as the analysis names them; slots 1 to 21 are tObjBase's.
class tVisGroup : public tVisObject
{
public:
	tVisGroup();
	virtual ~tVisGroup();
#ifdef TOBJBASE_FN_00681FA0	// MATCH-ONLY: the signatures tObjBase has under the same switch, for the unit of 0x00681fa0 alone
	virtual bool vfunction22();
	virtual int vfunction25( const tString &name );
	virtual bool vfunction26( const tString &name, tString *s );
	virtual bool vfunction27( const tString &name, int n );
#else
	virtual void vfunction22();
	// vfunction23: tObjBase
	// vfunction24: tObjBase
	virtual void vfunction25();
	virtual void vfunction26();
	virtual void vfunction27();
#endif
	// vfunction28: tObjBase
	// vfunction29: tObjBase
	// vfunction30: tObjBase
	// The event handler of tObjBase (vfunction31, slot 30); 0x0067d1c0 is the base's.
	virtual bool vfunction31( c_tListBox_Base_Event *event );	// 0x0067dd00
	virtual void vfunction32( const tRect *area );
	virtual void vfunction33( tRect *area );
	virtual tRect vfunction34( tRect r );
	virtual void vfunction35( c_tObjBase_Field10 *target );
	virtual bool vfunction36( int x, int y );
	virtual void vfunction37( tAsset *asset );	// 0x0067e340
	virtual void vfunction38();
	virtual void vfunction39();
	virtual void vfunction40();	// 0x0067dcf0
	// HYPOTHESIS: past slot 40 the real vtable is the derived class's; these are the slots the
	// code that goes through a tVisGroup pointer calls (kept from the reduced declaration that
	// tFleetEntry.h held before), and tSeqScene overrides 41 to 44.
	virtual int vfunction41(int);
	virtual void vfunction42();
	virtual void vfunction43();
	virtual void vfunction44();
	virtual void vfunction45();
	virtual void vfunction46();
	virtual void vfunction47();
	virtual void vfunction48( bool b );
	virtual void vfunction49( bool b );
	// HYPOTHESIS: an out-of-line member of the SDK library range next to tObjBase's (0x0067d6a0);
	// tVarButtonGroup's slot 36 calls it with 0 once its children are made.
	void fn_0067d6a0( int a );
#ifdef TVISGROUP_FN_0048E8DE	// MATCH-ONLY: seen by the unit of 0x0048e8de alone
	// Hands the group and both values to field_68.
	void fn_0048e8de( int param_2, int param_3 );
#endif

	int field_64;	// HYPOTHESIS: the constructor never writes it
	// The same type sits at tButton +0x74, whose destructor runs 0x0067f490 too.
	tMachine field_68;
};

typedef char tVisGroup_size_is_0xd4[ sizeof( tVisGroup ) == 0xd4 ? 1 : -1 ];

#endif	// tVisGroup_h
