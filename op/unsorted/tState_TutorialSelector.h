//	tState_TutorialSelector.h: tState_Namespace_TutorialSelector::tState_TutorialSelector, the tutorial list's state.
// Evidence:  class (RTTI; the original file is unknown); two units define its members.

#ifndef tState_TutorialSelector_h
#define tState_TutorialSelector_h 1

#include <algorithm>
#include <string>
#include <vector>

#include "Tiger/tstring.h"
#include "unsorted/tGameState.h"
#include "unsorted/tValueBase.h"
#include "unsorted/tValueI.h"
#include "unsorted/fn_005717f7_vector.h"
#include "unsorted/c_00468677_source.h"
#include "unsorted/fn_004881a9_Object.h"

// HYPOTHESIS: a mission of the list 0x0060e006 walks; only the members the state reads are declared.
struct fn_0048870a_mission
{
	char pad_00[0x14];
	// The title and the description.
	std::string m_14;
	std::string m_24;
	char pad_34[0x48 - 0x34];
	// One bit for each race.
	unsigned long m_48;
	char pad_4c[0x6c - 0x4c];
	long m_6c;
	char pad_70[0x80 - 0x70];
	// Copied into the list's entry, beside the mission.
	int m_80;
};

// HYPOTHESIS: the eight-byte element of the state's first vector.
struct fn_0048870a_entry
{
	// HYPOTHESIS: the library's sort compares two entries with 0x004881a9, whose body is claimed on
	// the stand-in class.
	bool operator<( const fn_0048870a_entry &other ) const
	{
		return ( (const fn_004881a9_Object *)this )->fn_004881a9( *(const fn_004881a9_Object *)&other );
	}

	fn_0048870a_mission *m_00;
	int m_04;
};

// The library copies for the entry, defined in unsorted/fn_00488C53.cpp, unsorted/fn_00489000.cpp
// and unsorted/fn_00489186.cpp.
template<>
void std::vector< fn_0048870a_entry >::insert( iterator _P, size_type _M, const fn_0048870a_entry& _X );
namespace std {
template<>
void _Sort_0( fn_0048870a_entry* _F, fn_0048870a_entry* _L, fn_0048870a_entry* );
template<>
void _Sort( fn_0048870a_entry* _F, fn_0048870a_entry* _L, fn_0048870a_entry* );
}

namespace tState_Namespace_TutorialSelector
{

// HYPOTHESIS: derives from tGameState, as the other states do; only the slots recovered here are
// declared. It declares no destructor: the original's (0x00488290) stores no vftable of its own.
class tState_TutorialSelector : public tGameState
{
public:
	tState_TutorialSelector();
	virtual bool vfunction2();
	virtual void vfunction3();
	virtual bool vfunction4();
	virtual char *vfunction13();
	void fn_00488323();
	// HYPOTHESIS: a member; it empties the three lists and both of the state's vectors.
	void fn_00488653();
	// HYPOTHESIS: a member; 0x004885eb calls it on the state.
	void fn_0048870a();
	// HYPOTHESIS: a member; vfunction3 calls it on the state.
	void fn_00488c53();

	// HYPOTHESIS: the members' types are the ones their constructors and destructors show; the
	// word at +0x60 is not touched by the functions recovered here.
	fn_005717f7_vector field_0c;
	tValueI<tString> field_1c;
	long field_5c;
	long field_60;
	tString field_64;
	bool field_8c;
	void *field_90;
	c_00468677_source *field_94;
	c_00468677_source *field_98;
	c_00468677_source *field_9c;
	fn_005717f7_vector field_a0;
	bool field_b0;
	// The constructor stores the tValue<long> vtable (0x0079955c) at +0xb4.
	tValue<long> field_b4;
};

}

#endif // tState_TutorialSelector_h
