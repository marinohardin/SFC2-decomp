//	tMetaClientMapPanel_Delete.h: the Delete of the map panel's three single access wrappers.
// Evidence:  calls of the panel's constructor (0x005e4dec, unwinding) and destructor (0x005e506f)

#ifndef tMetaClientMapPanel_Delete_h
#define tMetaClientMapPanel_Delete_h 1

#include "unsorted/tMetaClientMapPanel.h"
#include "unsorted/tObject_005ea7f8.h"
#include "unsorted/tObject_005ea858.h"

// MATCH-ONLY: the wrappers' Delete is claimed on the classes of unsorted/fn_005EA000.cpp; the linker folded the last two instances into one.
template<> inline void tSingleAccessWrapper< std::vector< tMetaMapNormalHex > >::Delete() { ( (tObject_005ea7f8*) this )->fn_005ea827(); }
template<> inline void tSingleAccessWrapper< std::vector< fn_005ea9ce_elem > >::Delete() { ( (tObject_005ea858*) this )->fn_005ea887(); }
template<> inline void tSingleAccessWrapper< fn_005e907e_object >::Delete() { ( (tObject_005ea858*) this )->fn_005ea887(); }

#endif
