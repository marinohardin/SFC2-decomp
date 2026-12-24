//	tUIStage.h: tUIStage and its base, tMainStage.
// Evidence:  RTTI (tUIStage), vtables, calls

#ifndef tUIStage_h
#define tUIStage_h 1

#include "unsorted/fn_00424e71_map.h"
#include "unsorted/fn_004d4d08_tree.h"
#include "unsorted/fn_005717f7_vector.h"
#include "unsorted/tStageBase.h"

class fn_004d3ef7_object;

// MATCH-ONLY: the two trees as members: a destructor that calls the body that frees the tree, as
// the library's map does.
struct fn_004d4d08_tree_member : public fn_004d4d08_tree
{
	~fn_004d4d08_tree_member() { fn_004d4cd0(); }
};

struct fn_00424e71_map_member : public fn_00424e71_map
{
	~fn_00424e71_map_member() { fn_00424e71(); }
};

// The base and the members from +0x48c on are read from the destructor 0x004d3caf. The class
// declares no destructor: the original stores no vftable of its own before the members go.
// HYPOTHESIS: 0x006749a0 and 0x00673a20 are called on the tUIStage object by 0x004d3e75; that
// they belong to this base and not to a further one is not known.
class tMainStage : public tStageBase
{
public:
	tMainStage();
	// HYPOTHESIS: these only hold their places after tObjBase's 36 slots; which of them are
	// tStageBase's is not known. The names count from one, as the analysis does, so vfunctionN is
	// at offset 4 * (N - 1). 0x004d3c62 shows the calls to 30, 42 and 44, and the one argument of
	// 44. Return types and other parameters are not known.
	virtual void vfunction37();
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
	void fn_006749a0( long arg1 );
	void fn_00673a20();

	// HYPOTHESIS: this may be tStageBase's, whose end is not known.
	char pad_468[0x48c - sizeof( tStageBase )];
	fn_004d4d08_tree_member m48c;
	fn_00424e71_map_member m4a0;
	fn_005717f7_vector m4b4;
	// HYPOTHESIS: a tVisObject, or a class derived from it that declares no destructor.
	tVisObject m4c4;
};

// HYPOTHESIS: tUIStage's members between tMainStage's and 0x53c are not recovered. The global at
// 0x0092e4a0 is one (its initializer calls the constructor 0x004d3b74); the methods' names are
// not recovered.
class tUIStage : public tMainStage
{
public:
	tUIStage();
	long fn_004d482a( long arg1, long arg2, long arg3, long arg4 );
	fn_004d3ef7_object* fn_004d3ef7( long arg1 );
	fn_004d3ef7_object* fn_004d4a02( long arg1, long arg2, long arg3, long arg4 );
	fn_004d3ef7_object* fn_004d42e6( long arg1, long arg2, long arg3, long arg4 );
	fn_004d3ef7_object* fn_004d40b1( long arg1, long arg2, long arg3, long arg4, long arg5, long arg6 );
	fn_004d3ef7_object* fn_004d4728( long arg1, long arg2 );
	long fn_004d4877( long arg1, long arg2 );
	void fn_004d48e1( long arg1, long arg2, long arg3 );
	void fn_004d4a9e( long arg1 );
	void fn_004d3f45( long arg1, long arg2, long arg3 );
	void fn_004d459c( long arg1 );
	void fn_004d45e6( long arg1 );
	void fn_004d4630( long arg1 );
	tVisObject* fn_004d4687( long arg1 );
	void fn_004d46e3( long arg1 );
	void fn_004d4712( long arg1 );
	void fn_004d4996( long arg1, long arg2, long arg3 );
	void fn_004d449a( long arg1, long arg2 );
	// HYPOTHESIS: the class of 0x004d3e75 is not in the symbol table; it takes `this`, and the
	// 10-byte 0x004d3e88 right after it fits a tail call to it on the global tUIStage.
	void fn_004d3e75();
	char pad_528[0x53c - sizeof( tMainStage )];
	long m53c;
	// MATCH-ONLY: the scalar deleting destructor, written out as a member.
	tUIStage* scalar_deleting_destructor( unsigned char flags );
	// HYPOTHESIS: the destructor, by the name the table gives it (0x004d3d50).
	void fn_004d3d50();
};

typedef char tUIStage_m53c_is_at_0x53c[ offsetof( tUIStage, m53c ) == 0x53c ? 1 : -1 ];

#endif	// tUIStage_h
