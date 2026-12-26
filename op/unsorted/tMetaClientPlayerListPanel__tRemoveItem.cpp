#include "Common/Thread/Optex.h"
#include "Common/Thread/AccessPointer.h"

// HYPOTHESIS: the original is tMetaClientPlayerListPanel::tRemoveItem; the outer class is declared
// only in another unit and has no header yet, so the item class stands alone here. Only what this
// destructor touches is declared: a cleanup member at 0x0060432e and a tOptex at +0x4.
// HYPOTHESIS: a word at +0, then a tOptex member at +0x4.
#include "unsorted/tRemoveItem.h"










#include <vector>
#include "unsorted/tClientCharacter.h"
#include "unsorted/tMetaClientPlayerListPanel.h"

// HYPOTHESIS: a tClientCharacter followed by a flag byte, by its copy (0x006042c7) and the
// assignment inlined in the vector's erase (0x00603e41); the members' names are not known.
class tMetaClientPlayerListPanel::tAddRemoveItem : public tClientCharacter
{
public:
	tAddRemoveItem(const tAddRemoveItem &other) : tClientCharacter(other), field_f8(other.field_f8) {}

	tAddRemoveItem &operator=(const tAddRemoveItem &other)
	{
		fn_0042984d(other);
		field_f8 = other.field_f8;
		return *this;
	}

	char field_f8;
};

// The library's vector range erase for this element.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x00603e41
template<> std::vector< tMetaClientPlayerListPanel::tAddRemoveItem >::iterator
std::vector< tMetaClientPlayerListPanel::tAddRemoveItem >::erase( iterator first, iterator last )
{
	tMetaClientPlayerListPanel::tAddRemoveItem *s = std::copy( last, _Last, first );
	_Destroy( s, _Last );
	_Last = s;
	return first;
}

// The library's vector insert of a count of copies for this element.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x00603ef0
template<> void std::vector< tMetaClientPlayerListPanel::tAddRemoveItem >::insert( iterator _P, size_type _M, const tMetaClientPlayerListPanel::tAddRemoveItem& _X )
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

// FUNCTION: STARFLEETOP 0x006041a1
tRemoveItem::~tRemoveItem()
{
	fn_0060432e();
}

// HYPOTHESIS: a sibling item class of tRemoveItem with the same layout; its cleanup member is at 0x0060435f.
#include "unsorted/tRemoveItem_0060435f.h"










// FUNCTION: STARFLEETOP 0x006041d0
tRemoveItem_0060435f::~tRemoveItem_0060435f()
{
	fn_0060435f();
}

// HYPOTHESIS: a third sibling item class with the same layout; its cleanup member is at 0x00604390.
#include "unsorted/tRemoveItem_00604390.h"










// FUNCTION: STARFLEETOP 0x006041ff
tRemoveItem_00604390::~tRemoveItem_00604390()
{
	fn_00604390();
}

// The SDK's inline tOptex destructor, the same body tClientCharacter.cpp claims as the game's
// copy (0x004296c8). The original sets no unwind state before calling it at 0x00604290.
// MATCH-ONLY: the SDK declares no throw(); the build otherwise keeps the unwind state store
// (as in unsorted/tPlayerInfoPanel.cpp).
// HYPOTHESIS: it belongs in Common/Thread/Optex.h, shared by the units, once they can move.
inline tOptex::~tOptex() throw()
{
	if (fUse != tThreadState::kIgnoreThreadObject) {
		if (fUseCriticalSections && fpSharedInfo != NULL)
			::DeleteCriticalSection(&fpSharedInfo->fCriticalSection);
		if (fEvent != NULL)
			::CloseHandle(fEvent);
		if (fFileMapping == NULL) {
			delete fpSharedInfo;
		} else {
			::UnmapViewOfFile(fpSharedInfo);
			::CloseHandle(fFileMapping);
		}
	}
}

// tAccessPointer_0060422e is in unsorted/tAccessPointer_0060422e.h; empty lines keep the line numbers.
#include "unsorted/tAccessPointer_0060422e.h"








// FUNCTION: STARFLEETOP 0x0060422e
tAccessPointer_0060422e::~tAccessPointer_0060422e()
{
	Done();
}

// HYPOTHESIS: another instantiation of the SDK's tAccessPointer destructor, by its body (Done at
// 0x005f4352, shared through identical code folding, then the tOptex at +0); the instantiation
// written here is arbitrary.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// MATCH-ONLY: the cast names the folded Done by its one symbol, declared on the class above.
// FUNCTION: STARFLEETOP 0x00604271
template<> tAccessPointer< int, int >::~tAccessPointer()
{
	reinterpret_cast<tAccessPointer_0060422e*>(this)->Done();
}

// HYPOTHESIS: operator* is shared by every instantiation through identical code folding; the
// instantiation written here is arbitrary.
// FUNCTION: STARFLEETOP 0x00604259
template<>
int& tAccessPointer< int, int >::operator*()
{
	fAccess.Enter();
	int* result = fPointer;
	fAccess.Leave();
	return *result;
}

// HYPOTHESIS: one more instantiation of the SDK's tAccessPointer destructor, by the same body as
// 0x00604271; the instantiation written here is arbitrary.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// MATCH-ONLY: the cast names the folded Done by its one symbol, declared on the class above.
// FUNCTION: STARFLEETOP 0x0060429c
template<> tAccessPointer< const int, int >::~tAccessPointer()
{
	reinterpret_cast<tAccessPointer_0060422e*>(this)->Done();
}

// The library's _Construct for one element.
// MATCH-ONLY: written as a specialization so it has source lines here.
namespace std {
// FUNCTION: STARFLEETOP 0x006042c7
void _Construct( tMetaClientPlayerListPanel::tAddRemoveItem *_P,
	const tMetaClientPlayerListPanel::tAddRemoveItem &_V )
{
	new ((void *)_P) tMetaClientPlayerListPanel::tAddRemoveItem( _V );
}
}

// FUNCTION: STARFLEETOP 0x0060430d ??_GtAddRemoveItem@tMetaClientPlayerListPanel@@UAEPAXI@Z

// FUNCTION: STARFLEETOP 0x00604329 ??1tAddRemoveItem@tMetaClientPlayerListPanel@@UAE@XZ

// MATCH-ONLY: exists only to make this unit emit the library and compiler-made functions above;
// not a function of the original.
void fn_emit_00603e41( std::vector<tMetaClientPlayerListPanel::tAddRemoveItem> *items )
{
	items->erase( items->begin(), items->end() );
	items->insert( items->end(), 1, *items->begin() );
}
