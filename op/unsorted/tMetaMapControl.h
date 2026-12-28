#ifndef TMETAMAPCONTROL_H
#define TMETAMAPCONTROL_H

#include <iosfwd>
#include <vector>

#include "unsorted/tValueBtn.h"
#include "unsorted/tMetaMapHex.h"
#include "unsorted/tWinClock.h"
#include "unsorted/fn_005717f7_vector.h"
#include "Common/Database/DatabaseID.h"
#include "Common/Database/DatabaseObjectUpdate.h"
#include "Common/Object.h"
#include "unsorted/fn_0042511e_tree.h"

// The destructor is specialized in unsorted/fn_0054D244.cpp.
template<> std::vector<nDatabase::tDatabaseObjectUpdate>::~vector();

class tCompassRose;
class tGauge;
class fn_005eb3c5_class;
class fn_004d3ef7_object;
struct c_tListBox_Base_Event;

// The class named by the RTTI string .?AVtMetaMapSprite@@: the first 0x4c bytes the two record
// types below share (its vtable is 0x007b517c; its one virtual function, 0x005e4783, returns the
// word at +0x48). 0x005e374b draws either kind, reading +0x14, +0x2c, +0x40 and +0x44. Its copy
// constructor is 0x005e4d1c.
class tMetaMapSprite
{
public:
	tMetaMapSprite();
	// HYPOTHESIS: 0x005e46ee, the constructor the record classes pass their tID on to; the types
	// follow tMetaMapNormalHex's constructor.
	tMetaMapSprite( nDatabase::tID id, int type, const tHexPoint &position, const tPoint &point, const tPoint &offset );
	// HYPOTHESIS: 0x005e3935 calls vtable slot 0 on an entry with the control's +0x1c8 and uses
	// the answer as an index.
	virtual int vfunction0( int param_1 );
	// 0x005e7d1d.
	tMetaMapSprite& operator=( const tMetaMapSprite& other );
	// 0x005e4777: clears field_40 and sets field_44 to 2.
	void fn_005e4777();

	nDatabase::tID field_4;
	int field_14;
	tHexPoint field_18;
	// HYPOTHESIS: the point 0x005e374b draws at when it is given none.
	short field_2c;
	short field_2e;
	// HYPOTHESIS: four words; the copy constructor copies each on its own.
	int field_30, field_34, field_38, field_3c;
	bool field_40;
	// HYPOTHESIS: 0x005e3a37 scales the colour when this is 2.
	int field_44;
	int field_48;
};

// The class named by the RTTI string .?AVtMetaMapNormalHex@@ (vtable 0x007b5184): the records
// 0x005e32d7 gets in a vector from 0x005e6aeb and hands one by one to 0x005e381f, which calls
// 0x005e488e on one for a point. 0x005e45a0, the vector's destructor, calls 0x005e4638 on each
// record; that code stores no vtable and destroys the container of 0x0053a6cc at +0x50, the
// tHexPoint at +0x18 and the tID at +0x4, so the original declares no destructor of its own.
class tMetaMapNormalHex : public tMetaMapSprite
{
public:
	// The default constructor, 0x005e4789.
	tMetaMapNormalHex();
	// Slot 0, 0x005e4892: the word the container holds under the key given, or -1.
	virtual int vfunction0( int param_1 );
	// HYPOTHESIS: the constructor 0x005e47d0; 0x005e5ef4 passes a tID, 0x18, a tHexPoint, two points and a map.
	tMetaMapNormalHex( nDatabase::tID id, int type, const tHexPoint &position, const tPoint &point, const fn_0053a6cc_map &values, const tPoint &offset );
	// The copy constructor, 0x005e6d7c, is claimed in Source/MetaClient/MetaClientMap/MetaViewPortHandler.cpp.
	tMetaMapNormalHex( const tMetaMapNormalHex& other );
	// HYPOTHESIS: the assignment operator; the range erase of the vector (0x005e95d1) calls it.
	tMetaMapNormalHex& fn_005e7cf6( const tMetaMapNormalHex& other );
	const tPoint &fn_005e488e();
	// 0x005e4882 (ret 4): stores the point given at +0x4c (m_4c and m_4e) as one dword.
	void fn_005e4882( const tPoint &point );

	short m_4c;
	short m_4e;
	// MATCH-ONLY: the container at +0x50 (a tree of fn_0053a6cc_map's layout); the copy
	// constructor expands the tree's copy inline in its initializers, without the unwind
	// entry a member of the map's own type would add.
	struct tTreeCopy {
		// MATCH-ONLY: the library map's default constructor, written out over the raw storage.
		__forceinline tTreeCopy( const std::less< int32 >& pred = std::less< int32 >(), const std::allocator< int32 >& al = std::allocator< int32 >() )
		{
			fn_0053a6cc_map::tree* tree = (fn_0053a6cc_map::tree*)m_tree;
			tree->m_alloc = al;
			tree->m_comp = pred;
			tree->m_multi = false;
			( (fn_0042511e_tree*)m_tree )->fn_0042511e();
		}
		__forceinline tTreeCopy( const fn_0053a6cc_map::tree* src )
		{
			fn_0053a6cc_map::tree* tree = (fn_0053a6cc_map::tree*)m_tree;
			tree->m_alloc = src->m_alloc;
			tree->m_comp = src->m_comp;
			tree->m_multi = src->m_multi;
			tree->fn_0042511e();
			tree->fn_0053a981( *src );
		}
		// MATCH-ONLY: the map's destructor over the raw storage, so that the record's implicit
		// destructor (0x005e4638) destroys the container.
		__forceinline ~tTreeCopy() { ( (fn_0053a6cc_map::tree*)m_tree )->~tree(); }
		char m_tree[0x14];
	};
	tTreeCopy m_50;
};

// The class named by the RTTI string .?AVtMetaMapNormalIcon@@ (vtable 0x007b518c): its copy
// constructor 0x005e4cd5 calls tMetaMapSprite's (0x005e4d1c), copies +0x4c, +0x50 and the tID at
// +0x54 and stores that vtable. The records 0x005e32d7 gets in a vector from 0x005e6dea; flag word
// at +0x4c, the value 0x005e37c4 takes at +0x50; 0x005e3511 compares +0x14 with 5. 0x005e45d3,
// the vector's destructor, calls 0x005e0d50 on each record; that code stores no vtable and
// destroys a tID at +0x54, the tHexPoint at +0x18 and the tID at +0x4, so it is the implicit
// destructor too. Object size 0x64.
class tMetaMapNormalIcon : public tMetaMapSprite
{
public:
	// HYPOTHESIS: the parameter names; the first is the flag word, the rest go to the base.
	tMetaMapNormalIcon( int flags, nDatabase::tID id, int type, const tHexPoint &position, const tPoint &point, const tPoint &offset );
	int field_4c;
	// HYPOTHESIS: 0x005e32d7 and its siblings pass this on as the colour.
	int field_50;
	nDatabase::tID field_54;
};

typedef char tMetaMapNormalIcon_size_is_0x64[ sizeof( tMetaMapNormalIcon ) == 0x64 ? 1 : -1 ];

// MATCH-ONLY: the library's _Construct for tMetaMapNormalHex is held out of line (0x005eaa77,
// an explicit specialization in unsorted/fn_005EA000.cpp); declared here so that every unit that
// copies a record calls it.
namespace std { template<> void _Construct( tMetaMapNormalHex*, const tMetaMapNormalHex& ); }

// MATCH-ONLY: the two record vectors' destructors (0x005e45a0, 0x005e45d3) are written out as
// explicit specializations in unsorted/tMetaMapControl.cpp; declared here so that every unit
// that destroys one calls them out of line.
template<> std::vector<tMetaMapNormalHex>::~vector();
template<> std::vector<tMetaMapNormalIcon>::~vector();

// MATCH-ONLY: the hex vector's fill insert (0x005e9ce1) is an explicit specialization in
// unsorted/fn_005E9000.cpp; declared here so that every unit that adds a record calls it.
template<> void std::vector<tMetaMapNormalHex>::insert( iterator, size_type, const tMetaMapNormalHex& );

// The class named by the RTTI string .?AVtMovementArrow@@ (constructor 0x005eac36, destructor
// 0x005ead53, scalar deleting destructor 0x005eac1a; 0x6c bytes): the object at +0x17c;
// 0x005e3148 calls 0x005eadc8 on it when it is set.
class tMovementArrow
{
public:
	// HYPOTHESIS: 0x005e36a3 deletes it through vtable slot 0 with 1, a virtual destructor.
	virtual ~tMovementArrow();
	void fn_005eadc8();
	void fn_005eadcd();
	// HYPOTHESIS: both return nothing.
	void fn_005eae7e();
	void fn_005eaefb();
	void fn_005eae34();
	void fn_005eae4a();
	// HYPOTHESIS: 0x005e361d draws the image 0x005eaddc returns at the point (two shorts)
	// 0x005eae6e returns, and calls 0x005e36a3 when 0x005eae11 answers false.
	c_tScrollBar_FieldA8 *fn_005eaddc();
	const tPoint &fn_005eae6e();
	// HYPOTHESIS: sets the point 0x005eae6e returns (0x005e7539).
	void fn_005eae72( const tPoint &point );
	bool fn_005eae11();
	void fn_005eacad();
	void fn_005eaf85();
	c_tScrollBar_FieldA8 *fn_005eb34a( const char *name, int index );
	// 0x005e4089 makes one from the hex pair it fills.
	tMovementArrow( const fn_005eb3c5_class &pair );

	// HYPOTHESIS: the element type follows the destructor the exe's destructor calls (0x0054d244),
	// which may be a folded copy of another vector's.
	std::vector<nDatabase::tDatabaseObjectUpdate> field_4;
	// The first word of the pair the constructor copies.
	int field_14;
	tHexPoint field_18;
	tHexPoint field_2c;
	unsigned char field_40[ 0x44 - 0x40 ];
	// HYPOTHESIS: a span in milliseconds; 0x005eacad adds it to the clock's time to get field_48.
	int field_44;
	int field_48;
	int field_4c;
	unsigned char field_50;
	bool field_51;
	unsigned char field_52[ 0x54 - 0x52 ];
	// 0x005eacad makes a tWinClock here; the destructor deletes it through vtable slot 0.
	tClock *field_54;
	// The control 0x005eacad gets from fn_004d3278.
	fn_004d3ef7_object *field_58;
	// The gauge 0x005eaefb finds under the control.
	tGauge *field_5c;
	int field_60;
	unsigned char field_64[ 0x6c - 0x64 ];
};

typedef char tMovementArrow_size_is_0x6c[ sizeof( tMovementArrow ) == 0x6c ? 1 : -1 ];

struct c_tScrollBar_FieldA8;
// MATCH-ONLY: the library vector of image pointers that the members below stand for; its
// assign (with the erase 0x005e4606), size and index operator are the ones the control calls.
inline std::vector<c_tScrollBar_FieldA8 *> &fn_005e30ac_images( fn_005717f7_vector &v )
{
	return *(std::vector<c_tScrollBar_FieldA8 *> *)&v;
}

// HYPOTHESIS: 0x1ec bytes, from the operator new in the factory at 0x005e2f60.
// vftables 0x007b50b0 (tButton part) and 0x007b50a4 (tVisNotifiee part).
class tMetaMapControl : public tValueBtn
{
public:
	tMetaMapControl();
	virtual ~tMetaMapControl();
	// HYPOTHESIS: the tVisNotifiee slot 0x005e469e overrides; the exe's vftable 0x007b50a4 has two
	// slots, so it is the one after the first.
	virtual void vfunction1();

	void fn_005e3148( int param_1 );
	void fn_005e31be();
	void fn_005e31dd( int param_1 );
	void fn_005e326c( int param_1 );
	void fn_005e32d7( int param_1 );
	void fn_005e33f4( int param_1 );
	void fn_005e3511( int param_1 );
	void fn_005e361d( const tRect *area );
	void fn_005e36a3();
	void fn_005e36cd( tMetaMapNormalIcon *entry, int param_2 );
	void fn_005e370c( tMetaMapNormalIcon *entry, int param_2 );
	// HYPOTHESIS: 0x005e36cd passes the entry, its second argument, the element of the vector
	// at +0x1a4 the entry's +0x14 selects, and three -1. It draws that image at a point (the
	// entry's own when both are -1) in a colour (0x005e3935's when -1), red, green and blue bytes.
	void fn_005e374b( tMetaMapSprite *entry, int param_2, c_tScrollBar_FieldA8 *image, int x, int y, unsigned long color );
	unsigned long fn_005e3935( tMetaMapSprite *entry );
	unsigned char *fn_005e396d( int param_1 );
	unsigned long fn_005e397b( unsigned char *param_1 );
	void fn_005e3a37( tMetaMapSprite *entry, unsigned long *color );
	void fn_005e3ad8();
	void fn_005e3b6e();
	void fn_005e37c4( tMetaMapNormalIcon *entry, int param_2, int param_3 );
	void fn_005e37d8( tMetaMapNormalIcon *entry, int param_2, int param_3 );
	void fn_005e381f( tMetaMapNormalHex *entry, int param_2 );
	void fn_005e3891( tMetaMapNormalHex *entry, int param_2 );
	void fn_005e3903( tMetaMapNormalHex *entry, int param_2 );
	void fn_005e3b86();
	void fn_005e3ba5();
	void fn_005e3d73();
	void fn_005e3e48();
	void fn_005e3f1d();
	// HYPOTHESIS: looks up the image named by the string, the int selecting one of several.
	c_tScrollBar_FieldA8 *fn_005e3f82( const std::string &name, int index );
	void fn_005e41ec();
	void fn_005e4211();
	void fn_005e4236();
	void fn_005e425b();
	void fn_005e4280();
	void fn_005e4293();
	void fn_005e42a6();
	void fn_005e4315( int param_1 );
	void fn_005e433c();
	int fn_005e4351();
	void fn_005e4358( long *msg );
	void fn_005e4417( long *msg );
	void fn_005e4426( long *msg );
	void fn_005e4455();
	void fn_005e4468();
	// HYPOTHESIS: draws the map inside the area given; the slot of tObjBase::vfunction8.
	void vfunction8( const tRect *area );
	void vfunction30();
	bool vfunction31( c_tListBox_Base_Event *event );
	void vfunction43( int param_1 );

	tMovementArrow *field_17c;
	tCompassRose *field_180;
	// HYPOTHESIS: four vectors of image pointers (an allocator byte and three pointers each); the
	// destructor destroys them through 0x00571a7a, so they are declared as fn_005717f7_vector.
	fn_005717f7_vector field_184;
	fn_005717f7_vector field_194;
	fn_005717f7_vector field_1a4;
	fn_005717f7_vector field_1b4;
	int field_1c4;
	int field_1c8;
	unsigned char field_1cc[ 0x1d4 - 0x1cc ];
	// HYPOTHESIS: the time of the last update; 0x005e4089 widens it to a double as unsigned.
	unsigned long field_1d4;
	int field_1d8;
	tRect field_1dc;
	int field_1e4;
	bool field_1e8;
};

#endif
