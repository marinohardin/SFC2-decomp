// Unit:      unsorted/fn_005F6000.cpp
// Functions: 0x005f6615 to 0x005f6cbb, 19 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

extern "C" int atexit(void (*func)(void));

#include "unsorted/fn_004859f4_tree.h"
#include "unsorted/fn_00485d7f_tree.h"
#include "Switch/Switch.h"
#include "unsorted/fn_005f4706_owner.h"
#include "unsorted/fn_0060a54d_class.h"
#include "unsorted/fn_0060a60e_owner.h"

// MATCH-ONLY: inline in the SDK, as in unsorted/tClientCharacter.cpp, which claims its
// out-of-line copy (0x00429a18); the header cannot define it while that unit does.
inline tOptex::tGuard::~tGuard()
{
	if (fNeedToLeave) {
		fOptex->Leave();
	}
}

// HYPOTHESIS: the object 0x0060a60e returns; only its tenth virtual function is known, which
// returns an address.
class fn_005f6615_source
{
public:
	virtual void vf00();
	virtual void vf01();
	virtual void vf02();
	virtual void vf03();
	virtual void vf04();
	virtual void vf05();
	virtual void vf06();
	virtual void vf07();
	virtual void vf08();
	virtual tSmartPtr<nSwitch::tAddress> vf09();
};

// FUNCTION: STARFLEETOP 0x005f6615
void fn_005f4706_target::fn_005f6615()
{
	tOptex::tGuard lock( &field_b8 );
	fn_005f6615_source* source = (fn_005f6615_source*) ( (fn_0060a60e_owner*) fn_00607d61() )->fn_0060a60e();
	field_cc->fn_00714000( source->vf09().Get(), 4, NULL );
	lock.Leave();
}

#include "unsorted/fn_0042a3f3_object.h"
#include "unsorted/fn_0042a480_object.h"
#include "unsorted/fn_0052e000_tree.h"
#include "unsorted/fn_005f45e5_owner.h"
#include "unsorted/tAccessPointer_0060422e.h"
#include "unsorted/tMetaClientPanel.h"
#include "unsorted/tObject_0092deb4.h"

// The folded operator* (0x00604259), claimed in tMetaClientPlayerListPanel__tRemoveItem.cpp.
template<> int& tAccessPointer< int, int >::operator*();

// MATCH-ONLY: the casts name the folded Done (0x005f4352) by its one symbol, as
// unsorted/fn_0058F000.cpp does.
template<> inline tAccessPointer< fn_0042a480_object, tSingleAccessWrapper< fn_0042a480_object > >::~tAccessPointer()
{
	reinterpret_cast< tAccessPointer_0060422e* >( this )->Done();
}

template<> inline tAccessPointer< tMetaMapHex, tSingleAccessWrapper< tMetaMapHex > >::~tAccessPointer()
{
	reinterpret_cast< tAccessPointer_0060422e* >( this )->Done();
}

// HYPOTHESIS: hands slot 20 whether the character is at a hex that has something for it.
// MATCH-ONLY: the casts name the folded operator* (0x00604259) and the map's iterator step
// (0x0052e144) by the symbols they are claimed with; 0x0042a3f3 is claimed as void, but this caller
// tests what it leaves in al.
// FUNCTION: STARFLEETOP 0x005f6693
void fn_005f45e5_target::fn_005f6693()
{
	bool (fn_0042a3f3_object::*test)() = (bool (fn_0042a3f3_object::*)()) &fn_0042a3f3_object::FUN_0042a3f3;
	fn_0042a480_object& character = (fn_0042a480_object&)*(tAccessPointer< int, int >&)gObject_0092deb4->fn_004d16b2();
	tMetaMapHex& hex = (tMetaMapHex&)*(tAccessPointer< int, int >&)character.FUN_0042ab08();

	bool found = false;
	for( fn_0052e144_Iterator it( ( (fn_0052e000_tree&)hex.fn_0053a2fc() ).m_head->left ); it.ptr != ( (fn_0052e000_tree&)hex.fn_0053a2fc() ).m_head; it.fn_0052e144() )
	{
		if( it.ptr->value.m_04 == character.FUN_0042aa4b() || character.FUN_0042a45f() )
			found = true;
	}

	( (tMetaClientPanel*)this )->fn_slot20( !( ( (fn_0042a3f3_object*)&character )->*test )() && found && ( hex.fn_0053a33c() > 0 || hex.fn_0053a35c() > 0 ) );
}

#include "Meta/MetaDatabase/StoredProcedures/ShipProcedures/SellShipRequest.h"
#include "unsorted/c_00546027.h"
#include "unsorted/fn_004d16cf_owner.h"
#include "unsorted/fn_00558656_map.h"
#include "unsorted/fn_005580fe_Container.h"
#include "unsorted/fn_00591764_owner.h"
#include "unsorted/fn_005f6799_owner.h"
#include "unsorted/tServerWatchdog.h"

class tSupplyDockInfo;

// HYPOTHESIS: four classes with the body of 0x005ea9a3 (Done at 0x005f4352, then the tOptex at +0),
// so tAccessPointer instantiations; which ones is not identified. Their destructors are below.
class tObject_005f6b35
{
public:
	tOptex field_00;
	void* field_14;	// the guarded pointer
	const void* field_18;	// the wrapper that guards it
	~tObject_005f6b35();
};

class tObject_005f6b60
{
public:
	tOptex field_00;
	void* field_14;	// the guarded pointer
	const void* field_18;	// the wrapper that guards it
	~tObject_005f6b60();
};

class tObject_005f6bb6
{
public:
	tOptex field_00;
	void* field_14;	// the guarded pointer
	const void* field_18;	// the wrapper that guards it
	~tObject_005f6bb6();
};

class tObject_005f6be1
{
public:
	tOptex field_00;
	void* field_14;	// the guarded pointer
	const void* field_18;	// the wrapper that guards it
	~tObject_005f6be1();
};

template<> inline tAccessPointer< std::vector< int >, tSingleAccessWrapper< std::vector< int > > >::~tAccessPointer()
{
	reinterpret_cast< tAccessPointer_0060422e* >( this )->Done();
}

// MATCH-ONLY: the scoped lock, whose destructor the original calls (0x00429a18) though it expands the
// constructor: the forwarding calls take the compiler past its eight levels of inline expansion.
class fn_005f6799_guard
{
public:
	__forceinline fn_005f6799_guard( tOptex* optex ) : fOptex( optex )	{ fNeedToLeave = true; fOptex->Enter(); }
	__forceinline ~fn_005f6799_guard()	{ fn_leave2(); }

protected:
	__forceinline void fn_leave2()	{ fn_leave3(); }
	__forceinline void fn_leave3()	{ fn_leave4(); }
	__forceinline void fn_leave4()	{ fn_leave5(); }
	__forceinline void fn_leave5()	{ fn_leave6(); }
	__forceinline void fn_leave6()	{ fn_leave7(); }
	__forceinline void fn_leave7()	{ fn_leave8(); }
	__forceinline void fn_leave8()	{ typedef tOptex::tGuard tGuard; ( (tGuard*)this )->tGuard::~tGuard(); }

	bool	fNeedToLeave;
	tOptex*	fOptex;
};

// MATCH-ONLY: the SDK's access pointer, as fn_00602bc7_pointer in unsorted/tMetaClientPlayerListPanel.cpp:
// tnPointer names the instance whose destructor the original calls; the lock returns the pointer
// through a hidden argument, which the constructor passes itself. The forwarding calls make the
// compiler call the guard's constructor (0x0042a0e4) and destructor (0x00429a18).
template< typename tnPointer, typename tnType >
class fn_005f6799_pointer
{
public:
	typedef tSingleAccessWrapper< std::vector< int > > tWrapper;
	typedef tWrapper::iPtr (tWrapper::*tLock)();
	typedef void (tWrapper::*tLockInto)( void* result );
	typedef tWrapper::iPtr (fn_004d16cf_owner::*tOwnerLock)();
	typedef void (fn_004d16cf_owner::*tOwnerLockInto)( void* result );

	__forceinline fn_005f6799_pointer( tWrapper& wrapper )	{ ( wrapper.*(tLockInto)(tLock)&tWrapper::Lock )( this ); }
	__forceinline fn_005f6799_pointer( fn_004d16cf_owner& owner )	{ ( owner.*(tOwnerLockInto)(tOwnerLock)&fn_004d16cf_owner::fn_004d16cf )( this ); }
	__forceinline ~fn_005f6799_pointer()	{ ( (tnPointer*)this )->~tnPointer(); }

	__forceinline tnType& operator*()	{ return *fn_access2(); }
	__forceinline void Done()	{ ( (tAccessPointer_0060422e*)this )->Done(); }

protected:
	__forceinline tnType* fn_access2()	{ return fn_access3(); }
	__forceinline tnType* fn_access3()	{ return fn_access4(); }
	__forceinline tnType* fn_access4()	{ return fn_access5(); }
	__forceinline tnType* fn_access5()	{ return fn_access6(); }
	__forceinline tnType* fn_access6()	{ return fn_access7(); }
	__forceinline tnType* fn_access7()	{ return fn_access8(); }
	__forceinline tnType* fn_access8()
	{
		tOptex::tGuard guard( (tOptex*)fAccess );
		return fPointer;
	}

	int32u	fAccess[ sizeof( tOptex ) / sizeof( int32u ) ];
	tnType*	fPointer;
	const void*	fPointerGuard;
};

// HYPOTHESIS: the library map around each tree, whose inline assignment hands on to the tree's.
template< typename tnTree >
class fn_005f6799_map
{
public:
	fn_005f6799_map& operator=( const fn_005f6799_map& other )	{ m_tree = other.m_tree; return *this; }

	tnTree	m_tree;
};

// Takes over the ships and the three maps of the object 0x004d16cf locks.
// HYPOTHESIS: that object is a tSupplyDockInfo: the ships at +0x0c and the maps at +0x1c, +0x30 and
// +0x44 are at its members' offsets.
// MATCH-ONLY: the casts name the folded accessors and operator* by the symbols they are claimed with.
// FUNCTION: STARFLEETOP 0x005f6799
void fn_005f6799_owner::fn_005f6799()
{
	typedef tSingleAccessWrapper< std::vector< int > > tWrapper;
	typedef tWrapper::iPtr (tWrapper::*tLock)();
	typedef tObject_005f6bb6 (tWrapper::*tLockLast)();
	typedef fn_005f6799_map< fn_004859f4_tree > tMap;
	typedef fn_005f6799_map< fn_00485d7f_tree > tMapLast;

	fn_005f6799_guard guard( &field_b8 );

	fn_005f6799_pointer< tObject_005f6b35, bool > changed( field_1b4 );
	*changed = true;

	fn_005f6799_pointer< tObject_005f6be1, tSupplyDockInfo > info( *(fn_004d16cf_owner*)gObject_0092deb4 );
	std::vector< tShip >& ships = *(std::vector< tShip >*)( (c_00427db2&)*info ).fn_0055e60f();
	const tMap& first = (const tMap&)( (nStoredProcedureArguments::tSellShipRequest&)*info ).fn_0055e613();
	const tMap& second = *(const tMap*)( (fn_00591764_owner&)*info ).fn_00591764();
	const tMapLast& third = *(const tMapLast*)((tServerWatchdog&)*info ).tServerWatchdog::vfunction7();

	fn_005f6799_pointer< tObject_005f6b60, fn_00558656_map > shown( field_150 );
	( (fn_005580fe_Container&)*shown ).fn_005586d9();
	for( std::vector< tShip >::iterator it = ships.begin(); it != ships.end(); ++it )
	{
		tShip& ship = ( *shown ).fn_00558656( it->GetID() );
		ship = *it;
		( (tStoresState::tMissileInfo*)const_cast< c_00427db2& >( ( (c_00546027&)ship ).fn_005462e5() ).fn_0055e60f() )->fn_00451818();
	}
	shown.Done();

	*(fn_005f6799_pointer< tObject_005f6b35, tMap >&)field_16c.Lock() = first;
	(tMap&)*(tAccessPointer< int, int >&)field_184.Lock() = second;
	(tMapLast&)*(tAccessPointer< int, int >&)( field_19c.*(tLockLast)(tLock)&tWrapper::Lock )() = third;

	info.Done();
	changed.Done();
}

// FUNCTION: STARFLEETOP 0x005f6a3f
fn_004859f4_tree& fn_004859f4_tree::operator=( const fn_004859f4_tree& other )
{
	if( this != &other )
	{
		fn_004859f4( iterator( m_head->left ), iterator( m_head ) );
		// HYPOTHESIS: the byte at +1 is the tree's comparison object.
		m_00[1] = other.m_00[1];
		fn_00558f02( other );
	}
	return *this;
}

// HYPOTHESIS: ecx points at a pointer or integer base; its class is unknown, so it is a free __fastcall.
// FUNCTION: STARFLEETOP 0x005f6a75
int __fastcall fn_005f6a75(int* base)
{
	return *base + 0x10;
}

// FUNCTION: STARFLEETOP 0x005f6a7b
fn_00485d7f_tree& fn_00485d7f_tree::operator=( const fn_00485d7f_tree& other )
{
	if( this != &other )
	{
		fn_00485d7f( iterator( m_head->left ), iterator( m_head ) );
		// HYPOTHESIS: the byte at +1 is the tree's comparison object.
		m_00[1] = other.m_00[1];
		fn_00558f64( other );
	}
	return *this;
}

// The class of 0x005f6ab1 is in unsorted/fn_005f6ab1_object.h; empty lines keep the line numbers.
#include "unsorted/fn_005f6ab1_object.h"












// FUNCTION: STARFLEETOP 0x005f6ab1
fn_005f6ab1_object::fn_005f6ab1_object(const char& parg, char marg, const char& al)
{
	m_0 = al;
	m_1 = parg;
	m_c = marg;
	fn_0055b48a();
}

#include "unsorted/tAccessPointer_0060422e.h"

// MATCH-ONLY: the SDK's inline tOptex destructor restated with throw(), as in unsorted/fn_005EA000.cpp;
// without it the build stores an unwind state the original does not.
inline tOptex::~tOptex() throw() { if (fUse != tThreadState::kIgnoreThreadObject) { if (fUseCriticalSections && fpSharedInfo != NULL) ::DeleteCriticalSection(&fpSharedInfo->fCriticalSection); if (fEvent != NULL) ::CloseHandle(fEvent); if (fFileMapping == NULL) { delete fpSharedInfo; } else { ::UnmapViewOfFile(fpSharedInfo); ::CloseHandle(fFileMapping); } } }

// HYPOTHESIS: the wrappers of 0x005f6c0c and 0x005f6c3d (a pointer at +0, a tOptex at +4), as
// the class of 0x005ea858; their Delete is called with ecx only.
struct fn_005f6c0c_owner;
void __fastcall fn_005f6c0c(fn_005f6c0c_owner* owner);
void __fastcall fn_005f6c3d(void* owner);

class tObject_005f6ad7
{
public:
	~tObject_005f6ad7();
	void* m_00;
	tOptex m_04;
};

// FUNCTION: STARFLEETOP 0x005f6ad7
tObject_005f6ad7::~tObject_005f6ad7()
{
	fn_005f6c0c(reinterpret_cast<fn_005f6c0c_owner*>(this));
}

class tObject_005f6b06
{
public:
	~tObject_005f6b06();
	void* m_00;
	tOptex m_04;
};

// FUNCTION: STARFLEETOP 0x005f6b06
tObject_005f6b06::~tObject_005f6b06()
{
	fn_005f6c3d(this);
}

// HYPOTHESIS: the body of 0x005ea9a3 (Done at 0x005f4352, then the tOptex at +0), so a
// tAccessPointer instantiation; which one is not identified. Done is folded, hence the cast.
// FUNCTION: STARFLEETOP 0x005f6b35
tObject_005f6b35::~tObject_005f6b35()
{
	reinterpret_cast<tAccessPointer_0060422e*>(this)->Done();
}

// HYPOTHESIS: the body of 0x005ea9a3 (Done at 0x005f4352, then the tOptex at +0), so a
// tAccessPointer instantiation; which one is not identified. Done is folded, hence the cast.
// FUNCTION: STARFLEETOP 0x005f6b60
tObject_005f6b60::~tObject_005f6b60()
{
	reinterpret_cast<tAccessPointer_0060422e*>(this)->Done();
}

// HYPOTHESIS: the body of 0x005ea9a3 (Done at 0x005f4352, then the tOptex at +0), so a
// tAccessPointer instantiation; which one is not identified. Done is folded, hence the cast.
class tObject_005f6b8b
{
public:
	tOptex field_00;
	~tObject_005f6b8b();
};

// FUNCTION: STARFLEETOP 0x005f6b8b
tObject_005f6b8b::~tObject_005f6b8b()
{
	reinterpret_cast<tAccessPointer_0060422e*>(this)->Done();
}

// HYPOTHESIS: the body of 0x005ea9a3 (Done at 0x005f4352, then the tOptex at +0), so a
// tAccessPointer instantiation; which one is not identified. Done is folded, hence the cast.
// FUNCTION: STARFLEETOP 0x005f6bb6
tObject_005f6bb6::~tObject_005f6bb6()
{
	reinterpret_cast<tAccessPointer_0060422e*>(this)->Done();
}

// HYPOTHESIS: the body of 0x005ea9a3 (Done at 0x005f4352, then the tOptex at +0), so a
// tAccessPointer instantiation; which one is not identified. Done is folded, hence the cast.
// FUNCTION: STARFLEETOP 0x005f6be1
tObject_005f6be1::~tObject_005f6be1()
{
	reinterpret_cast<tAccessPointer_0060422e*>(this)->Done();
}

// HYPOTHESIS: a pointer at +0 and a tOptex at +4, as the class of 0x005ea887; neither it nor the
// pointee is named. The pointee's cleanup is fn_005580f9 (ecx only), so it is called by that name.
void __fastcall fn_005580f9(void* object);

struct fn_005f6c0c_owner
{
	void* m_00;
	tOptex m_04;
};

// FUNCTION: STARFLEETOP 0x005f6c0c
void __fastcall fn_005f6c0c(fn_005f6c0c_owner* owner)
{
	owner->m_04.Enter();
	void* object = owner->m_00;
	if (object != NULL) {
		fn_005580f9(object);
		::operator delete(object);
		owner->m_00 = NULL;
	}
	owner->m_04.Leave();
}

// FUNCTION: STARFLEETOP 0x005f6c3d
void __fastcall fn_005f6c3d(void* owner)
{
	fn_005f6c0c_owner* wrapper = reinterpret_cast<fn_005f6c0c_owner*>(owner);
	wrapper->m_04.Enter();
	if (wrapper->m_00 != NULL) {
		::operator delete(wrapper->m_00);
		wrapper->m_00 = NULL;
	}
	wrapper->m_04.Leave();
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x005f6ca3
void fn_005f6ca3()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x005f6caf
void fn_005f6caf()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x005f6cbb
void fn_005f6cbb()
{
	atexit(fn_004bd431);
}

#include "Tiger/tvectormath.h"

// HYPOTHESIS: a global tMatrix at 0x00c39960; its name is not known.
// FUNCTION: STARFLEETOP 0x005f6ccc
tMatrix g_00c39960;
