// Unit:      unsorted/fn_0052D000.cpp
// Functions: 0x0052d0f5 to 0x0052dda9, 29 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Tiger/tstring.h"
#include "unsorted/fn_004793d2_owner.h"
#include "unsorted/fn_0052e000_tree.h"
#include "Tiger/tstringtag.h"

extern char* g_0083d2a0[];
extern char* g_0083e354[];

// HYPOTHESIS: the plural name of a race; the cartels (8 to 15) have their own. A __stdcall free
// function; it could also be a member of a class that is not known, since no object is read.
// FUNCTION: STARFLEETOP 0x0052d0f5
tString __stdcall fn_0052d0f5(int aRace)
{
	tString text(g_0083e354[aRace]);

	switch (aRace)
	{
	case 8:
		text = "Orions";
		break;
	case 9:
		text = "Korgaths";
		break;
	case 10:
		text = "Primes";
		break;
	case 11:
		text = "Tiger Hearts";
		break;
	case 12:
		text = "Beast Raiders";
		break;
	case 13:
		text = "Syndicates";
		break;
	case 14:
		text = "Wylde Fires";
		break;
	case 15:
		text = "Camboros";
		break;
	}
	return tString(text.mCharStr(0));
}

// HYPOTHESIS: the class is unknown. Neither function reads its object, but 0x0052d1c2 leaves ecx
// alone up to its call, as a member does that calls another on itself.
class fn_0052d3a3_owner
{
public:
	tString fn_0052d1c2(int aRank, int aRace);
	tString fn_0052d3a3(char* aGroup, long aIndex);
};

// HYPOTHESIS: the text of a rank from the "RaceRanks" group, five to a race and nine races; any
// other pair gives entry 45.
// FUNCTION: STARFLEETOP 0x0052d1c2
tString fn_0052d3a3_owner::fn_0052d1c2(int aRank, int aRace)
{
	int index = 45;
	if (aRank >= 0 && aRank <= 4 && aRace >= 0 && aRace <= 8)
	{
		index = aRank + aRace * 5;
	}
	return fn_0052d3a3("RaceRanks", index);
}

// HYPOTHESIS: a __stdcall free function; it could also be a member of a class that is not known, since no object is read.
// FUNCTION: STARFLEETOP 0x0052d203
tString __stdcall fn_0052d203(int index)
{
	return tString(g_0083d2a0[index]);
}

#include "Common/Settings.h"
#include "unsorted/c_00692f60_Error.h"	// g_0083b344

tSettings *fn_0040c868();

// HYPOTHESIS: the full name of an empire from the settings; the cartels (8 to 15) have their own. A
// __stdcall free function; it could also be a member of a class that is not known, since no object is read.
// FUNCTION: STARFLEETOP 0x0052d224
tString __stdcall fn_0052d224(int aRace)
{
	tString text;
	std::vector<std::string> names;

	fn_0040c868()->GetList("RaceNames/FullEmpireNames", &names, 0);
	if (names.size() > aRace)
	{
		text = names[aRace];
	}
	else
	{
		text = g_0083b344;
	}

	switch (aRace)
	{
	case 8:
		text = "Orion Cartel";
		break;
	case 9:
		text = "Crimson Shadow";
		break;
	case 10:
		text = "Prime Industries";
		break;
	case 11:
		text = "Tiger Heart";
		break;
	case 12:
		text = "Beast Raider Cartel";
		break;
	case 13:
		text = "The Syndicate";
		break;
	case 14:
		text = "Wylde Fire Cartel";
		break;
	case 15:
		text = "Camboro Cartel";
		break;
	}
	return tString(text.mCharStr(0));
}

// FUNCTION: STARFLEETOP 0x0052d3a3
tString fn_0052d3a3_owner::fn_0052d3a3(char* aGroup, long aIndex)
{
	tStringGroupTag tag(aGroup);
	tString text(tag.mGetString(aIndex));
	return tString(text.mCharStr(0));
}

#include <sstream>
#include "Source/entity/entity_physical.h"
#include "unsorted/fn_00426988_Class.h"
#include "unsorted/fn_00427145_Owner.h"
#include "unsorted/fn_0052db55_owner.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tMatchedMission.h"
#include "unsorted/tObject_0090be60.h"
#define TOBJECT_0092DEB4_VFUNCTION81_ONE_ARGUMENT 1	// see tObject_0092deb4.h
#include "unsorted/tObject_0092deb4.h"
#include "unsorted/tObject_0096ed60.h"
#include "unsorted/tOfficerSystem.h"

extern tEntityMgr g_008e1060;
extern int g_0085a788[75];	// the names of the tags; 0x0052b083 fills the map at +0x10 from it
tMatchedMission *fn_005edc3b();
std::ostream& __cdecl fn_00404e8a( std::ostream& os, const std::string& str );	// the string inserter (unsorted/fn_00404000.cpp)
template<> std::string std::stringstream::str() const;
tString __stdcall fn_0052cf9c(int aRace);

// MATCH-ONLY: 0x00427145 returns a copy of the mission by value. Its claimed declaration spells the
// hidden result pointer out as a parameter; this object is the local the original builds in place.
class fn_0052d40e_mission
{
public:
	fn_0052d40e_mission(tMatchedMission *aMission)
	{
		reinterpret_cast<fn_00427145_Owner *>(aMission)->fn_00427145(reinterpret_cast<fn_00427145_Owner *>(this));
	}
	~fn_0052d40e_mission()
	{
		mGet().tMatchedMission::~tMatchedMission();
	}
	tMatchedMission &mGet()
	{
		return *reinterpret_cast<tMatchedMission *>(this);
	}

	int32u		m_00[sizeof(tMatchedMission) / 4];
};

// MATCH-ONLY: the four race texts are claimed as free functions; the original calls them on this object.
typedef tString (__stdcall *fn_0052d40e_plain)(int);
typedef tString (tObject_0096ed60::*fn_0052d40e_member)(int);
inline fn_0052d40e_member fn_0052d40e_asMember(fn_0052d40e_plain aFunction)
{
	union
	{
		fn_0052d40e_plain plain;
		fn_0052d40e_member member;
	} text;
	text.plain = aFunction;
	return text.member;
}
#define fn_0052d40e_text(name, race) (this->*fn_0052d40e_asMember(name))(race)

// The text a tag stands for, or the tag itself when it is not in the table. The map at +0x10 gives the
// tag's place in the table: the player's name, rank and race, the ship, its officers, the mission's
// position and date, and from 12 to 71 three texts for the race of each of twenty teams.
// HYPOTHESIS: slot 5 of the object at 0x0092deb4 returns a tString here, as the assignment called shows;
// tObject_0092deb4.h has it as a const char *, as another caller uses it.
// FUNCTION: STARFLEETOP 0x0052d40e
tString tObject_0096ed60::fn_0052d40e(const tString &aTag)
{
	tString text(aTag);
	bool known = false;
	int i;
	for (i = 0; i < 75; i++)
	{
		if (strcmp(text.mCharStr(0), ((char **)g_0085a788)[i]) == 0)
		{
			known = true;
			break;
		}
	}
	if (!known)
		return aTag;

	tMatchedMission *current = fn_005edc3b();
	if (!current)
		return text;

	fn_0052d40e_mission mission(current);
	int kind = *((fn_0052db55_owner *)((char *)this + 0x10))->fn_0052db55(&g_0085a788[i]);
	switch (kind)
	{
	case 0:
		text = *(const tString *)gObject_0092deb4->vfunction5();
		break;
	case 1:
		text = ((fn_0052d3a3_owner *)this)->fn_0052d1c2(gObject_0092deb4->vfunction90(), gObject_0092deb4->vfunction39());
		break;
	case 2:
		text = fn_0052d40e_text(fn_0052cf9c, gObject_0092deb4->vfunction39());
		break;
	case 3:
		text = fn_0052d40e_text(fn_0052d0f5, gObject_0092deb4->vfunction39());
		break;
	case 4:
		{
			tEntity *ship = g_008e1060.mGetPlayersControledEntity();
			if (ship)
				text = ((tPhysicalEntity *)ship)->vfunction42();
		}
		break;
	case 5:
		text = fn_0052d40e_text(fn_0052d203, gObject_0092deb4->vfunction81(0));
		break;
	case 6:
	case 7:
	case 8:
	case 9:
	case 10:
	case 11:
		{
			tObject_0042496f *ship = (tObject_0042496f *)g_008e1060.mGetPlayersControledEntity();
			if (ship && ship->field_0xad4)
			{
				tOfficerSystem *officer = 0;
				if (kind == 7)
					officer = (tOfficerSystem *)ship->field_0xad4->vfunction77();
				if (kind == 6)
					officer = (tOfficerSystem *)ship->field_0xad4->vfunction79();
				if (kind == 11)
					officer = (tOfficerSystem *)ship->field_0xad4->vfunction78();
				if (kind == 10)
					officer = (tOfficerSystem *)ship->field_0xad4->vfunction80();
				if (kind == 9)
					officer = (tOfficerSystem *)ship->field_0xad4->vfunction81();
				if (kind == 8)
					officer = (tOfficerSystem *)ship->field_0xad4->vfunction83();
				if (officer)
					text = *officer->vfunction106();
			}
		}
		break;
	case 72:
	case 73:
		{
			std::stringstream stream;
			stream << "System " << mission.mGet().field_60.fn_0055f269() << "x." << mission.mGet().field_60.fn_005e8f21() << "y";
			std::string position = stream.str();
			text = position.c_str();
		}
		break;
	case 74:
		{
			std::stringstream stream;
			fn_00404e8a(stream, mission.mGet().field_30.fn_005c7eb6());
			std::string date = stream.str();
			text = date.c_str();
		}
		break;
	}

	if (kind >= 12 && kind <= 71)
	{
		int team = (kind - 12) / 3;
		int form = kind % 3;
		bool found = false;
		for (std::vector<tPlayingTeamInfo>::iterator it = mission.mGet().field_9c.begin(); it != mission.mGet().field_9c.end(); ++it)
		{
			if (it->field_0x28 == team)
			{
				found = true;
				if (form == 0)
					text = fn_0052d40e_text(fn_0052cf9c, it->field_0x1c);
				else if (form == 1)
					text = fn_0052d40e_text(fn_0052d0f5, it->field_0x1c);
				else if (form == 2)
					text = fn_0052d40e_text(fn_0052d224, it->field_0x1c);
			}
		}
		if (!found)
		{
			fn_00426988_Class *side = (fn_00426988_Class *)gObject_0090be60->fn_00426f1a(team);
			if (side)
			{
				int race = side->me0;
				if (form == 0)
					text = fn_0052d40e_text(fn_0052cf9c, race);
				else if (form == 1)
					text = fn_0052d40e_text(fn_0052d0f5, race);
				else if (form == 2)
					text = fn_0052d40e_text(fn_0052d224, race);
			}
		}
	}
	return text;
}


// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
extern int g_0096f0d4;

#include "unsorted/fn_0052da17_owner.h"
// The class is in the header above; empty lines keep the line numbers.




// FUNCTION: STARFLEETOP 0x0052da17
int fn_0052da17_owner::fn_0052da17()
{
	return g_0096f0d4;
}

#include <string>

// HYPOTHESIS: the owner is unknown; the string at +0x24 is read with c_str() (0x0079564c is std::string's _Nullstr).
class fn_0052da1d_owner
{
public:
	const char * fn_0052da1d();

	char	pad00[0x24];
	std::string	m_24;
};

// FUNCTION: STARFLEETOP 0x0052da1d
const char * fn_0052da1d_owner::fn_0052da1d()
{
	return m_24.c_str();
}

#include "unsorted/fn_00534950_object.h"

// HYPOTHESIS: the class is unknown: it keeps a fn_00534950_object at +0x50 and, at +0x54, an object
// whose value at +0x151c both members pass on.
struct fn_0052da2a_data
{
	char	pad00[0x151c];
	int	m_151c;
};

#include "unsorted/fn_0052da2a_owner.h"










// FUNCTION: STARFLEETOP 0x0052da2a
void fn_0052da2a_owner::fn_0052da2a(bool a1)
{
	m_50->fn_00534e42(m_54->m_151c, a1);
}

// FUNCTION: STARFLEETOP 0x0052da42
void fn_0052da2a_owner::fn_0052da42(bool a1)
{
	m_50->fn_00534e59(m_54->m_151c, a1);
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
extern int gValue_0090b670;

class fn_00531322_elem
{
public:
	int fn_00531322(int, int);
};

class fn_0052dab9_owner
{
public:
	int body_0052dab9(int a1, int a2);

	char	pad00[0x48];
	fn_00531322_elem *	m_48;
};

inline int fn_0052dab9_owner::body_0052dab9(int a1, int a2)
{
	if (gValue_0090b670 != 2 && m_48) {
		return m_48->fn_00531322(a1, a2);
	}
	return 0;
}

#include "unsorted/fn_0052dab9.h"
#include "unsorted/tObject_0096ed60.h"

// HYPOTHESIS: as in 0x0052da2a, the pointer at +0x50 lies in m_4c.
// FUNCTION: STARFLEETOP 0x0052da5a
const tString &tObject_0096ed60::fn_0052da5a(int a, int rank)
{
	return (*(fn_00534950_object **)(m_4c + 4))->fn_00534d93(a, rank);
}

// FUNCTION: STARFLEETOP 0x0052da6d
int tObject_0096ed60::fn_0052da6d(int a, int rank)
{
	return (*(fn_00534950_object **)(m_4c + 4))->fn_00534dde(a, rank);
}

// FUNCTION: STARFLEETOP 0x0052da80
const tString &tObject_0096ed60::fn_0052da80(int a, int rank)
{
	return (*(fn_00534950_object **)(m_4c + 4))->fn_00534db5(a, rank);
}

// FUNCTION: STARFLEETOP 0x0052da93
int tObject_0096ed60::fn_0052da93(int a, int rank)
{
	return (*(fn_00534950_object **)(m_4c + 4))->fn_00534dfd(a, rank);
}

// The code reads its object through ecx; its fields are placed on fn_0052dab9_owner above,
// since tObject_0096ed60.h places none of them.
// FUNCTION: STARFLEETOP 0x0052dab9
int tObject_0096ed60::fn_0052dab9(int param_1, int param_2)
{
	return ((fn_0052dab9_owner *)this)->body_0052dab9(param_1, param_2);
}

#include "unsorted/fn_0052dadd_owner.h"
// The declaration that stood here is in that header; the blank lines keep the line numbers.









// FUNCTION: STARFLEETOP 0x0052dadd
bool fn_0052dadd_owner::fn_0052dadd(const fn_0052dadd_owner * a1) const
{
	if (m_0 == a1->m_0 && m_4 == a1->m_4 && m_8 == a1->m_8) {
		return true;
	}
	return false;
}

#include "unsorted/fn_0052db00_owner.h"
// The declarations that stood here are in that header; the blank lines keep the line numbers.


















// FUNCTION: STARFLEETOP 0x0052db00
void fn_0052db00_owner::fn_0052db00(fn_0052db00_elem a1, int a2, int a3)
{
	m_0 = 1;
	m_4 = a1;
	m_10 = a2;
	m_14 = a3;
}

#include "unsorted/fn_0052db22_owner.h"
// The declarations that stood here are in that header; the blank lines keep the line numbers.




















// FUNCTION: STARFLEETOP 0x0052db22
void fn_0052db22_owner::fn_0052db22()
{
	fn_0052db22_elem * last = m_8;
	for (fn_0052db22_elem * p = m_4; p != last; p++) {
		p->fn_0052e1cd();
	}
	operator delete(m_4);
	m_4 = 0;
	m_8 = 0;
	m_c = 0;
}

#include "unsorted/fn_0052db55_owner.h"
// The declarations that stood here are in that header; the blank lines keep this unit's
// line numbers.
































// FUNCTION: STARFLEETOP 0x0052db55
int * fn_0052db55_owner::fn_0052db55(int * a1)
{
	fn_0052db55_value v;
	v.m_4 = 0;
	v.m_0 = *a1;
	fn_0052db55_result r = fn_0052dcde(v);
	return &r.m_0->m_10;
}

#include "unsorted/fn_0052db7e_owner.h"
// The declarations that stood here are in that header; the blank lines keep the line numbers.






























// FUNCTION: STARFLEETOP 0x0052db7e
void fn_0052db7e_owner::fn_0052db7e()
{
	fn_0052dc29(iterator(m_4->left), iterator(m_4));
	operator delete(m_4);
	m_4 = 0;
	m_10 = 0;
	operator delete(m_8);
	m_8 = 0;
}

#include "unsorted/fn_0052dbb6_owner.h"
// The declaration that stood here is in that header; the blank lines keep the line numbers.









// FUNCTION: STARFLEETOP 0x0052dbb6
int fn_0052dbb6_owner::fn_0052dbb6(int a1)
{
	return fn_0052dda9(m_8, 1, a1);
}

#include "unsorted/fn_0052dbc7_owner.h"











// FUNCTION: STARFLEETOP 0x0052dbc7
int fn_0052dbc7_owner::fn_0052dbc7()
{
	return fn_0052dc9d(m_4, m_8);
}

// MATCH-ONLY: the library's copy and _Destroy, inlined by the original in 0x0052dbd3.
inline fn_0052db22_elem * fn_0052dbd3_copy(fn_0052db22_elem * first, fn_0052db22_elem * last, fn_0052db22_elem * dest)
{
	for (; first != last; ++dest, ++first)
		dest->fn_0052e176(*first);
	return dest;
}

inline void fn_0052dbd3_destroy(fn_0052db22_elem * first, fn_0052db22_elem * last)
{
	for (; first != last; ++first)
		first->fn_0052e1cd();
}

// HYPOTHESIS: the range erase of the vector that 0x0052db22 destroys, in the shape of the
// library's; 0x0052e176 is its 0x30-byte element's assignment and 0x0052e1cd the destructor.
// FUNCTION: STARFLEETOP 0x0052dbd3
fn_0052db22_elem * fn_0052db22_owner::fn_0052dbd3(fn_0052db22_elem * first, fn_0052db22_elem * last)
{
	fn_0052db22_elem * s = fn_0052dbd3_copy(last, m_8, first);
	fn_0052dbd3_destroy(s, m_8);
	m_8 = s;
	return first;
}

// HYPOTHESIS: a tree's range erase, in the shape of the library's.
// FUNCTION: STARFLEETOP 0x0052dc29
fn_0052db7e_owner::iterator fn_0052db7e_owner::fn_0052dc29(iterator first, iterator last)
{
	if (m_10 == 0 || first.m_node != m_4->left || last.m_node != m_4) {
		while (first != last) {
			fn_0060ac82(first++);
		}
		return first;
	}
	else {
		fn_0052dd79(m_4->parent);
		m_4->parent = m_8;
		m_10 = 0;
		m_4->left = m_4;
		m_4->right = m_4;
		return iterator(m_4->left);
	}
}

// MATCH-ONLY: the library vector's range erase of a trivial 0x18-byte entry, written out and forced
// inline, as the original has it inside 0x0052dc9d.
struct fn_0052dc9d_entry
{
	int	m_0[6];
};

class fn_0052dc9d_vector
{
public:
	typedef fn_0052dc9d_entry *	iterator;

	iterator end() { return m_last; }
	__forceinline iterator erase(iterator first, iterator last)
	{
		iterator s = std::copy(last, end(), first);
		destroy(s, end());
		m_last = s;
		return first;
	}
	void destroy(iterator first, iterator last)
	{
		for (; first != last; ++first)
			m_allocator.destroy(first);
	}

	std::allocator<fn_0052dc9d_entry>	m_allocator;
	iterator	m_first;
	iterator	m_last;
};

// HYPOTHESIS: the range erase of a vector of 0x18-byte entries, in the shape of the library's;
// 0x0052dbc7 clears the vector with it.
// FUNCTION: STARFLEETOP 0x0052dc9d
int fn_0052dbc7_owner::fn_0052dc9d(int a1, int a2)
{
	return (int)((fn_0052dc9d_vector *)this)->erase((fn_0052dc9d_entry *)a1, (fn_0052dc9d_entry *)a2);
}

// HYPOTHESIS: the library's unique-key tree insert, as 0x005fb3df, for an 8-byte value with an
// unsigned key; +0xc is its multi flag, 0x004793d2 the iterator's decrement and 0x0052e000 the
// insert step, declared on that function's own reduced tree and value.
// FUNCTION: STARFLEETOP 0x0052dcde
fn_0052db55_result fn_0052db55_owner::fn_0052dcde(const fn_0052db55_value & a1)
{
	const fn_0052e000_value & v = (const fn_0052e000_value &)a1;
	fn_0052e144_Node * x = m_4->parent;
	fn_0052e144_Node * y = m_4;
	bool less = true;
	while (x != m_8) {
		y = x;
		less = v.key < x->value.key;
		x = less ? x->left : x->right;
	}
	if (m_c)
		return fn_0052db55_result(((fn_0052e000_tree *)this)->fn_0052e000(x, y, v), true);
	fn_0052e144_Iterator p = fn_0052e144_Iterator(y);
	if (!less)
		;
	else if (p.ptr == m_4->left)
		return fn_0052db55_result(((fn_0052e000_tree *)this)->fn_0052e000(x, y, v), true);
	else
		((fn_004793d2_owner *)&p)->fn_004793d2();
	if (p.ptr->value.key < v.key)
		return fn_0052db55_result(((fn_0052e000_tree *)this)->fn_0052e000(x, y, v), true);
	return fn_0052db55_result(p, false);
}

// HYPOTHESIS: the _Erase of the same tree; +0x08 is its nil node.
// FUNCTION: STARFLEETOP 0x0052dd79
void fn_0052db7e_owner::fn_0052dd79(node * root)
{
	for (node * y = root; y != m_8; root = y) {
		fn_0052dd79(y->right);
		y = y->left;
		operator delete(root);
	}
}

// The library's vector::insert( iterator, size_type, const T& ), which 0x0052dbb6 calls to append.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x0052dda9
template<> void std::vector< fn_0052dc9d_entry >::insert( iterator _P, size_type _M, const fn_0052dc9d_entry& _X )
{
	if( _End - _Last < _M )
	{
		size_type _N = size() + ( _M < size() ? size() : _M );
		iterator _S = allocator.allocate( _N, (void *)0 );
		iterator _Q = _Ucopy( _First, _P, _S );
		_Ufill( _Q, _M, _X );
		_Ucopy( _P, _Last, _Q + _M );
		_Destroy( _First, _Last );
		allocator.deallocate( _First, _End - _First );
		_End = _S + _N;
		_Last = _S + size() + _M;
		_First = _S;
	}
	else if( _Last - _P < _M )
	{
		_Ucopy( _P, _Last, _P + _M );
		_Ufill( _Last, _M - ( _Last - _P ), _X );
		fill( _P, _Last, _X );
		_Last += _M;
	}
	else if( 0 < _M )
	{
		_Ucopy( _Last - _M, _Last, _Last );
		copy_backward( _P, _Last - _M, _Last );
		fill( _P, _P + _M, _X );
		_Last += _M;
	}
}

// MATCH-ONLY: never called; it makes the compiler emit the insert above out of line.
void fn_0052dda9_use( std::vector< fn_0052dc9d_entry >* elements, const fn_0052dc9d_entry& value )
{
	elements->insert( elements->end(), 1, value );
}
