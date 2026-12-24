// Unit:      unsorted/fn_0051C000.cpp
// Functions: 0x0051c5d1 to 0x0051cfa8, 17 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <list>
#include <vector>

#include "unsorted/fn_0051cb7d_element.h"
#include "unsorted/tObject_0051c280_arg.h"
#include "unsorted/tAIAdmiral.h"
#include "unsorted/tAICaptain.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tObject_0090be60.h"
#include "unsorted/tShipCommand.h"
#include "unsorted/fn_005248f5_Range.h"
#include "unsorted/tObject_0042496f_member96.h"
#include "unsorted/tObject_0051c81f_result.h"
#include "unsorted/tObject_0051e3ac_entry.h"
#include "unsorted/tObject_0096eca8.h"

extern tEntityMgr g_008e1060;
extern float g_00795620;	// -1.0f
int __fastcall fn_004b94dc(void *self);

// MATCH-ONLY: the library functions claimed below, declared before their first use.
template<> inline void std::vector<tObject_0051e3ac_entry>::reserve( size_type _N );
template<> inline std::vector<tObject_0051e3ac_entry>::iterator std::vector<tObject_0051e3ac_entry>::erase( iterator _P );
template<> inline void std::vector<tObject_0051e3ac_entry>::insert( iterator _P, size_type _M, const tObject_0051e3ac_entry& _X );
template<> inline std::vector<fn_0051cb7d_element>::iterator std::vector<fn_0051cb7d_element>::erase( iterator _F, iterator _L );
template<> inline void std::vector<fn_0051cb7d_element>::insert( iterator _P, const_iterator _F, const_iterator _L );

// MATCH-ONLY: 0x0051c1f3 is claimed as void, but hands on the captain 0x0051c210 returns.
typedef tAICaptain *(tAIAdmiral::*fn_0051c1f3_captain)(long aID);

// HYPOTHESIS: hands the command to the captain of the ship with the ID (0x0051c2a0).
// FUNCTION: STARFLEETOP 0x0051c5d1
char tAIAdmiral::fn_0051c5d1(int aShipID, tShipCommand *aCommand)
{
	tAICaptain *captain = (this->*(fn_0051c1f3_captain)&tAIAdmiral::fn_0051c1f3)(aShipID);
	if (captain)
	{
		captain->fn_0051e33f(aCommand);
		return 1;
	}
	return 0;
}

// HYPOTHESIS: the list at +0x8c holds the IDs of the admiral's captains.
// FUNCTION: STARFLEETOP 0x0051c5f2
void tAIAdmiral::fn_0051c5f2(int aID)
{
	((std::list<int> *)&m_list8c)->push_back(aID);
	tAICaptain *captain = (tAICaptain *)fn_0051c257(aID);
	captain->fn_0051e275(fID);
	tCommandClearCurrentOrders command(1);
	captain->fn_0051e33f(&command);
}

// HYPOTHESIS: the list at +0xb8 holds the captains' requests by value (0x0051c2a0), the one at
// +0x8c the captains' IDs (0x0051c5f2).
// FUNCTION: STARFLEETOP 0x0051c668
bool tAIAdmiral::fn_0051c668(int aID)
{
	tAICaptain *captain = (tAICaptain *)fn_0051c257(aID);
	if (captain)
		captain->fn_0051e275(-1);

	std::list<tObject_0051c280_arg> &requests = *(std::list<tObject_0051c280_arg> *)&m_listb8;
	std::list<tObject_0051c280_arg>::iterator request = requests.begin();
	while (request != requests.end())
	{
		if ((*request).field_0x8 == aID)
			request = requests.erase(request);
		else
			++request;
	}

	std::list<int> &captains = *(std::list<int> *)&m_list8c;
	for (std::list<int>::iterator it = captains.begin(); it != captains.end(); ++it)
	{
		if (*it == aID)
		{
			captains.erase(it);
			return true;
		}
	}
	return false;
}

// HYPOTHESIS: the vector at +0x98 holds entries as the captains' vector at +0x3a34 does.
// FUNCTION: STARFLEETOP 0x0051c6fc
bool tAIAdmiral::fn_0051c6fc(int aID, int aValue)
{
	tEntity *entity = (tEntity *)g_008e1060.fn_0042496f(aID);
	if (!entity)
		return false;
	typedef std::vector<tObject_0051e3ac_entry> entry_vector;
	for (entry_vector::iterator it = ((entry_vector *)&m_vector98)->begin(); it != ((entry_vector *)&m_vector98)->end(); ++it)
	{
		if (it->fID == aID)
		{
			it->fValue = aValue;
			return true;
		}
	}
	tObject_0051e3ac_entry entry(aID);
	entry.fRelation = entity->fTeam;
	entry.fValue = aValue;
	((entry_vector *)&m_vector98)->push_back(entry);
	return true;
}

// FUNCTION: STARFLEETOP 0x0051c76f
bool tAIAdmiral::fn_0051c76f(int param_1, int param_2)
{
	std::vector<int> *ships = gObject_0090be60->fn_00426f1a(param_1);
	if (!ships)
		return false;
	for (std::vector<int>::iterator it = ships->begin(); it != ships->end(); ++it)
		fn_0051c6fc(*it, param_2);
	return true;
}

// FUNCTION: STARFLEETOP 0x0051c7af
bool tAIAdmiral::fn_0051c7af(int aID)
{
	bool found = false;
	typedef std::vector<tObject_0051e3ac_entry> entry_vector;
	for (entry_vector::iterator it = ((entry_vector *)&m_vector98)->begin(); it != ((entry_vector *)&m_vector98)->end(); ++it)
	{
		if (it->fID == aID)
		{
			((entry_vector *)&m_vector98)->erase(it);
			found = true;
			break;
		}
	}
	return found;
}

// FUNCTION: STARFLEETOP 0x0051c7e3
bool tAIAdmiral::fn_0051c7e3(int aTeam)
{
	std::vector<int> *ships = gObject_0090be60->fn_00426f1a(aTeam);
	if (!ships)
		return false;
	for (std::vector<int>::iterator it = ships->begin(); it != ships->end(); ++it)
		fn_0051c7af(*it);
	return true;
}

// HYPOTHESIS: chooses among the admiral's targets and then the captain's own. best is the one with
// the highest value, the nearer on a tie, among teams the admiral has a value for and without the
// hidden ones; nearest is the nearest of all; special is the nearest ship of kind 0x16.
// FUNCTION: STARFLEETOP 0x0051c81f
tObject_0051c81f_result tAIAdmiral::fn_0051c81f(int aID, bool param_3, fn_005248f5_Range *param_4, bool param_5)
{
	typedef std::vector<tObject_0051e3ac_entry> entry_vector;
	tObject_0051e3ac_entry result;
	tAICaptain *captain = (tAICaptain *)fn_0051c257(aID);
	if (captain)
	{
		int shipID = fn_004b94dc(captain);
		tObject_0051e3ac_entry best;
		float bestDistance = g_00795620;
		tObject_0051e3ac_entry special;
		float specialDistance = 655350.0f;
		tObject_0051e3ac_entry nearest;
		float nearestDistance = g_00795620;

		entry_vector::iterator it;
		for (it = ((entry_vector *)&m_vector98)->begin(); it != ((entry_vector *)&m_vector98)->end(); ++it)
		{
			tObject_0042496f *ship = (tObject_0042496f *)g_008e1060.fn_0042496f(it->fID);
			if (!ship || !(((tEntity *)ship)->fProperties & 2))
				continue;
			if (param_4 && !param_4->fn_005248f5(gObject_0096eca8.fn_00528ed7(shipID, it->fID)))
				continue;
			bool hidden = false;
			tObject_0042496f_member96 *cloak = ship->field_0xad4->vfunction96();
			bool flag = false;
			if (cloak && cloak->vfunction102(&flag) == 6 && !flag)
				hidden = true;
			float distance = g_008e1060.mGetDistanceFromEntities(shipID, it->fID);
			if (!hidden && field_c4[it->fRelation] && (best.fID == -1 || it->fValue > best.fValue ||
				(it->fValue == best.fValue && distance < bestDistance)))
			{
				best = *it;
				bestDistance = distance;
			}
			if (nearest.fID == -1 || distance < nearestDistance)
			{
				nearest = *it;
				nearestDistance = distance;
			}
			if (ship->field_0x870 == 0x16 && distance < specialDistance)
			{
				special = *it;
				specialDistance = distance;
			}
		}

		entry_vector *targets = (entry_vector *)captain->fn_0051e44d();
		if (targets)
		{
			for (it = targets->begin(); it != targets->end(); ++it)
			{
				tObject_0042496f *ship = (tObject_0042496f *)g_008e1060.fn_0042496f(it->fID);
				if (!ship)
					continue;
				if (param_4 && !param_4->fn_005248f5(gObject_0096eca8.fn_00528ed7(shipID, it->fID)))
					continue;
				bool hidden = false;
				tObject_0042496f_member96 *cloak = ship->field_0xad4->vfunction96();
				bool flag = false;
				if (cloak && cloak->vfunction102(&flag) == 6 && !flag)
					hidden = true;
				float distance = g_008e1060.mGetDistanceFromEntities(shipID, it->fID);
				if (!hidden && field_c4[it->fRelation] && (best.fID == -1 || it->fValue > best.fValue ||
					(it->fValue == best.fValue && distance < bestDistance)))
				{
					best = *it;
					bestDistance = distance;
				}
				if (nearest.fID == -1 || distance < nearestDistance)
				{
					nearest = *it;
					nearestDistance = distance;
				}
				if (ship->field_0x870 == 0x16 && distance < specialDistance)
				{
					special = *it;
					specialDistance = distance;
				}
			}
		}

		if (!param_3)
			result = best;
		else if (best.fID != -1 && bestDistance < 80.0f)
			result = best;
		else
			result = nearest;
		if (param_5 && specialDistance < 150.0f)
			result = special;
		return *(tObject_0051c81f_result *)&result;
	}
	return *(tObject_0051c81f_result *)&result;
}

// HYPOTHESIS: relation 6 is war, as 0x00427581's other callers use it. The original has one
// false exit, straight after the first test, which the later tests jump back to; this body gets
// its false and true exits elsewhere.
// FUNCTION: STARFLEETOP 0x0051cb40
bool tAIAdmiral::fn_0051cb40(tEntity *aShip, bool aWarOnly)
{
	int team = aShip->fTeam;
	if (!field_c4[team])
		return false;
	int relation = gObject_0090be60->fn_00427581(field_88, team);
	if (relation == 6)
		return true;
	if (!aWarOnly)
		return false;
	if (relation == 2)
		return false;
	return true;
}


// The library vector's range assign, the game's copy; it calls the vector's range erase (0x0051cf20)
// and range insert (0x0051cc8b).
// MATCH-ONLY: the library's body written as an inline specialization, so that it has a definition to
// claim and stays one of the copies any unit may emit.
// FUNCTION: STARFLEETOP 0x0051cb7d
template<> inline void std::vector<fn_0051cb7d_element, std::allocator<fn_0051cb7d_element> >::assign( const_iterator _F, const_iterator _L )
{
	erase( begin(), end() );
	insert( begin(), _F, _L );
}

// MATCH-ONLY: never called; it makes VC6 emit the specialization above, which nothing else in
// this unit calls.
void (std::vector<fn_0051cb7d_element>::*g_fn_0051cb7d)(const fn_0051cb7d_element*, const fn_0051cb7d_element*) = &std::vector<fn_0051cb7d_element>::assign;

// The library vector's reserve for the target entries, called by 0x0051e3ac.
// MATCH-ONLY: the library's body as an inline specialization, as 0x0051cb7d.
// FUNCTION: STARFLEETOP 0x0051cba1
template<> inline void std::vector<tObject_0051e3ac_entry>::reserve( size_type _N )
{
	if( capacity() < _N )
	{
		iterator _S = allocator.allocate( _N, (void *)0 );
		_Ucopy( _First, _Last, _S );
		_Destroy( _First, _Last );
		allocator.deallocate( _First, _End - _First );
		_End = _S + _N;
		_Last = _S + size();
		_First = _S;
	}
}

// MATCH-ONLY: never called; it makes VC6 emit the specialization above.
void (std::vector<tObject_0051e3ac_entry>::*g_fn_0051cba1)( size_t ) = &std::vector<tObject_0051e3ac_entry>::reserve;

// The library vector's single erase for the target entries, called by 0x0051c7af.
// MATCH-ONLY: the library's body as an inline specialization, as 0x0051cb7d.
// FUNCTION: STARFLEETOP 0x0051cc4c
template<> inline std::vector<tObject_0051e3ac_entry>::iterator std::vector<tObject_0051e3ac_entry>::erase( iterator _P )
{
	copy( _P + 1, end(), _P );
	_Destroy( _Last - 1, _Last );
	--_Last;
	return (_P);
}

// The library vector's range insert, called by 0x0051cb7d.
// MATCH-ONLY: the library's body as an inline specialization, as 0x0051cb7d.
// FUNCTION: STARFLEETOP 0x0051cc8b
template<> inline void std::vector<fn_0051cb7d_element>::insert( iterator _P, const_iterator _F, const_iterator _L )
{
	size_type _M = 0;
	_Distance( _F, _L, _M );
	if( _End - _Last < _M )
	{
		size_type _N = size() + ( _M < size() ? size() : _M );
		iterator _S = allocator.allocate( _N, (void *)0 );
		iterator _Q = _Ucopy( _First, _P, _S );
		_Q = _Ucopy( _F, _L, _Q );
		_Ucopy( _P, _Last, _Q );
		_Destroy( _First, _Last );
		allocator.deallocate( _First, _End - _First );
		_End = _S + _N;
		_Last = _S + size() + _M;
		_First = _S;
	}
	else if( _Last - _P < _M )
	{
		_Ucopy( _P, _Last, _P + _M );
		_Ucopy( _F + ( _Last - _P ), _L, _Last );
		copy( _F, _F + ( _Last - _P ), _P );
		_Last += _M;
	}
	else if( 0 < _M )
	{
		_Ucopy( _Last - _M, _Last, _Last );
		copy_backward( _P, _Last - _M, _Last );
		copy( _F, _L, _P );
		_Last += _M;
	}
}

// The library vector's range erase, called by 0x0051cb7d.
// MATCH-ONLY: the library's body as an inline specialization, as 0x0051cb7d.
// FUNCTION: STARFLEETOP 0x0051cf20
template<> inline std::vector<fn_0051cb7d_element>::iterator std::vector<fn_0051cb7d_element>::erase( iterator _F, iterator _L )
{
	iterator _S = copy( _L, end(), _F );
	_Destroy( _S, end() );
	_Last = _S;
	return (_F);
}

// HYPOTHESIS: the list's node allocator, as 0x00525bac; pointer-sized words stand in for the node
// type.
int* __stdcall fn_005d6b3c(int* a, int* b);

// HYPOTHESIS: the list is the one of the captains' requests (0x0051c2a0), by its 0x14-byte element.
// MATCH-ONLY: the library's single-element insert, the header's body written out as a
// specialization so that it has source lines in this unit and calls 0x005d6b3c by its name.
// FUNCTION: STARFLEETOP 0x0051cf6d
template<> std::list<tObject_0051c280_arg>::iterator std::list<tObject_0051c280_arg>::insert( iterator _P, const tObject_0051c280_arg& _X )
{
	_Nodeptr _S = _P._Mynode();
	_Acc::_Prev( _S ) = (_Nodeptr)fn_005d6b3c( (int*)_S, (int*)_Acc::_Prev( _S ) );
	_S = _Acc::_Prev( _S );
	_Acc::_Next( _Acc::_Prev( _S ) ) = _S;
	allocator.construct( &_Acc::_Value( _S ), _X );
	++_Size;
	return ( iterator( _S ) );
}

// MATCH-ONLY: never called; it makes VC6 emit the specialization above.
std::list<tObject_0051c280_arg>::iterator (std::list<tObject_0051c280_arg>::*g_fn_0051cf6d)( std::list<tObject_0051c280_arg>::iterator, const tObject_0051c280_arg& ) = &std::list<tObject_0051c280_arg>::insert;

// The library vector's fill insert for the target entries, called by 0x0051c6fc's push_back.
// MATCH-ONLY: the library's body as an inline specialization, as 0x0051cb7d.
// FUNCTION: STARFLEETOP 0x0051cfa8
template<> inline void std::vector<tObject_0051e3ac_entry>::insert( iterator _P, size_type _M, const tObject_0051e3ac_entry& _X )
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
