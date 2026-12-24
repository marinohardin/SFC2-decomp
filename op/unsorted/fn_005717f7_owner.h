//	fn_005717f7_owner.h: the database's count query (0x005717f7) and the per-type index it walks,
//	shared by unsorted/fn_00571000.cpp, which defines them, and the unit that calls the query.

#if !defined( fn_005717f7_owner_h )
#define fn_005717f7_owner_h

#include "Common/Thread/Optex.h"
#include <map>
#include <vector>
// HYPOTHESIS: a count query on the database: the owner's map (at +0x18) lists the objects of
// one type; slot 2 of the query object is its predicate. Types and names are not recovered.
class fn_005717f7_object {
public:
	virtual void vfunction0();
};
class fn_005717f7_query {
public:
	virtual void vfunction0();
	virtual void vfunction1();
	virtual bool operator()(fn_005717f7_object* pObject);
};
// The vector is declared in fn_005717f7_vector.h, which tMetaMapControl.h includes as well.
#include "unsorted/fn_005717f7_vector.h"

// HYPOTHESIS: the per-type index is a std::map, allocator id to object pointers; 0x005719df is its operator[].
typedef std::map<long, std::vector<fn_005717f7_object*> > fn_005717f7_index;
struct fn_005717f7_map : public fn_005717f7_index {
	fn_005717f7_vector& fn_005719df(const long& key);
};
class fn_005717f7_owner {
public:
	virtual void vfunction0();
	long fn_005717f7(fn_005717f7_query& query);
	tOptex fAccess;
	// the map follows the optex directly (+0x18)
	fn_005717f7_map fTypeIndex;
};

#endif
