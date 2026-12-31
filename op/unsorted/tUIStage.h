//	tUIStage.h: tUIStage and its base, tMainStage.
// Evidence:  RTTI (tUIStage), vtables, calls

#ifndef tUIStage_h
#define tUIStage_h 1

#include <functional>
#include <memory>
#include <vector>

#include "unsorted/fn_00424e71_map.h"
#include "unsorted/fn_00425066_tree.h"
#include "unsorted/fn_0042511e_tree.h"
#include "unsorted/fn_004d4d08_tree.h"
#include "unsorted/fn_005717f7_vector.h"
#include "unsorted/tStageBase.h"

class fn_004d3ef7_object;
class tVisGroup;
class tVisGroupAsset;

// HYPOTHESIS: the library's tree layout, of which tMainStage's constructor (0x004d3b9f) builds two:
// an allocator and a comparison byte, the head at +4, a nil node at +8, the multi flag at +0xc and
// the size at +0x10. This one's nodes hold two plain words (its set-up is claimed as
// fn_0042511e_tree's).
struct c_tMainStage_Field48C
{
	c_tMainStage_Field48C( const std::allocator< int >& al, const std::less< int >& pred, bool multi )
		: m_alloc( al ), m_comp( pred ), m_multi( multi ) { ( (fn_0042511e_tree*)this )->fn_0042511e(); }
	~c_tMainStage_Field48C() { ( (fn_004d4d08_tree*)this )->fn_004d4cd0(); }

	std::allocator< int > m_alloc;
	std::less< int > m_comp;
	void* m_head;
	void* m_nil;
	bool m_multi;
	unsigned int m_size;
};

// HYPOTHESIS: the same with a string key (its set-up is claimed as fn_00425066_tree's).
struct c_tMainStage_Field4A0
{
	c_tMainStage_Field4A0( const std::allocator< int >& al, const std::less< int >& pred, bool multi )
		: m_alloc( al ), m_comp( pred ), m_multi( multi ) { ( (fn_00425066_tree*)this )->fn_0042509e(); }
	~c_tMainStage_Field4A0() { ( (fn_00424e71_map*)this )->fn_00424e71(); }

	std::allocator< int > m_alloc;
	std::less< int > m_comp;
	void* m_head;
	void* m_nil;
	bool m_multi;
	unsigned int m_size;
};

// The layout is the constructor's (0x004d3b9f).
// HYPOTHESIS: 0x006749a0 and 0x00673a20 are called on the tUIStage object by 0x004d3e75; that
// they belong to this base and not to a further one is not known.
class tMainStage : public tStageBase
{
public:
	tMainStage();
	// HYPOTHESIS: these only hold their places after tObjBase's 36 slots (vfunctionN is at offset
	// 4 * (N - 1)); some may be tStageBase's. 0x004d3c62 shows the calls to 30, 42 and 44, and the
	// one argument of 44. Return types and other parameters are not known.
	virtual bool vfunction37();
	virtual void vfunction38();
	virtual void vfunction39();
	virtual void vfunction40();
	virtual void vfunction41();
	virtual void vfunction42();
	virtual void vfunction43();
	virtual void vfunction44( long arg1 );
	virtual void vfunction45();
	virtual void vfunction46();
	virtual void vfunction47();
#ifdef TMAINSTAGE_FN_00674A00	// MATCH-ONLY: only the defining unit sees them
	virtual void vfunction48();
	// HYPOTHESIS: 0x00674840 asks these two for the object of an id before it makes one itself.
	virtual tVisObject* vfunction49( int id );
	virtual tVisObject* vfunction50( int id );
#endif
	void fn_006749a0( long arg1 );
	void fn_00673a20();
#ifdef TMAINSTAGE_FN_00674A00	// MATCH-ONLY: only the defining unit sees it
	// HYPOTHESIS: takes out the children of an object; of the stage itself, all but the kept one.
	void fn_00674a00( tVisObject *object );
	// HYPOTHESIS: connects a notifiee to the object of an id; with no such object yet, it files
	// the pair in the map at +0x48c.
	void fn_00674a30( class tNotifiee *notifiee, int id, tString &name );
#endif
#ifdef TMAINSTAGE_FN_006749F0	// MATCH-ONLY: declared only in the unit that calls it, tNotifiee.cpp
	void fn_006749f0( tObjBase *object );	// 0x00674270 calls it on itself
#endif
	// HYPOTHESIS: 0x004d3e92 calls it on itself with the event it was given.
	bool fn_00673aa0( c_tListBox_Base_Event *event );
	// HYPOTHESIS: makes the object of an asset's id in a group, at a position; tUIStage's
	// 0x004d40b1 and 0x004d42e6 call it on themselves.
	tVisObject* fn_00674840( int id, tVisGroup* group, int x, int y, int arg5 );
#ifdef TMAINSTAGE_FN_00674800	// MATCH-ONLY: declared only in the unit that calls it, tScrollBox.cpp
	// HYPOTHESIS: makes the object of an asset's id; tScrollBox (0x00688aa0) passes 0 as arg2.
	tVisObject* fn_00674800( int id, int arg2 );
#endif

	bool m488;
	c_tMainStage_Field48C m48c;
	c_tMainStage_Field4A0 m4a0;
	fn_005717f7_vector m4b4;	// HYPOTHESIS: the element type is not known
	tVisObject m4c4;
	char pad_528[ 0x534 - 0x528 ];
	bool m534;
	int m538;
};

typedef char tMainStage_size_check[ sizeof( tMainStage ) == 0x53c ? 1 : -1 ];

// The global at 0x0092e4a0 is a tUIStage (its initializer calls the constructor 0x004d3b74).
// HYPOTHESIS: the methods' names are not recovered.
class tUIStage : public tMainStage
{
public:
	tUIStage();
	virtual void vfunction30();	// 0x004d3e1f
	bool fn_004d482a( long arg1, long arg2, long arg3, long arg4 );
	fn_004d3ef7_object* fn_004d3ef7( long arg1 );
	fn_004d3ef7_object* fn_004d4a02( long arg1, long arg2, long arg3, long arg4 );
	fn_004d3ef7_object* fn_004d42e6( long arg1, long arg2, long arg3, long arg4 );
	fn_004d3ef7_object* fn_004d40b1( long arg1, long arg2, long arg3, long arg4, long arg5, long arg6 );
	fn_004d3ef7_object* fn_004d4728( long arg1, long arg2 );
	long fn_004d4877( long arg1, long arg2 );
	long fn_004d48e1( long arg1, long arg2, long arg3 );
	bool fn_004d4a9e( long arg1 );
	// HYPOTHESIS: finds the asset named arg1 in the group named arg3 (with none, in the template
	// scene of 0x004d3fd6), writes its rectangle to arg2 and returns whether it was found.
	bool fn_004d3f45( long arg1, long arg2, long arg3 );
	tVisGroupAsset* fn_004d3fd6();
	void fn_004d459c( long arg1 );
	void fn_004d45e6( long arg1 );
	void fn_004d4630( long arg1 );
	tVisObject* fn_004d4687( long arg1 );
	void fn_004d46e3( long arg1 );
	void fn_004d4712( long arg1 );
	int fn_004d4996( long arg1, long arg2, long arg3 );
	void fn_004d449a( long arg1, long arg2 );
	// HYPOTHESIS: writes a control's name to the buffer; tPrefsPanel's constructor (0x0048c969)
	// passes "Area3SpeedDragBar" and hands the buffer to 0x004d346f as a name.
	void fn_004d4aac( const char* name, char* buffer );
	// HYPOTHESIS: the class of 0x004d3e75 is not in the symbol table; it takes `this`, and the
	// 10-byte 0x004d3e88 right after it fits a tail call to it on the global tUIStage.
	void fn_004d3e75();
	// HYPOTHESIS: these three sit where slots 40, 41 and 31 are overridden; the table names none.
	bool fn_004d3dea();
	void fn_004d3e2f();
	bool fn_004d3e92( c_tListBox_Base_Event *event );
	tVisGroupAsset* m53c;	// HYPOTHESIS: the template scene, found on first use by 0x004d3fd6
	// MATCH-ONLY: the scalar deleting destructor, written out as a member.
	tUIStage* scalar_deleting_destructor( unsigned char flags );
	// HYPOTHESIS: the destructor, by the name the table gives it (0x004d3d50).
	void fn_004d3d50();
	// HYPOTHESIS: 0x004d3ef7 passes it the result of 0x004d4687 and returns with its result in
	// place; the symbol table has no signature for it.
	fn_004d3ef7_object* fn_004d3f0f( tVisObject* arg1 );
	// HYPOTHESIS: 0x004d459c, 0x004d45e6 and 0x004d4630 pass them the result of 0x004d4687; the
	// symbol table has no signature for them.
	bool fn_004d45b4( tVisObject* arg1 );
	bool fn_004d45fe( tVisObject* arg1 );
	bool fn_004d4648( tVisObject* arg1 );
	// HYPOTHESIS: writes the name of the id to the buffer, first of the tries of 0x004d4687.
	void fn_004d4bbe( long arg1, char* buffer );
};

typedef char tUIStage_m53c_is_at_0x53c[ offsetof( tUIStage, m53c ) == 0x53c ? 1 : -1 ];

#endif	// tUIStage_h
