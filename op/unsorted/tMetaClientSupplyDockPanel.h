//	unsorted/tMetaClientSupplyDockPanel.h
//
//	tMetaClientSupplyDockPanel, the metaclient's supply dock panel. Its functions are in
//	unsorted/tMetaClientSupplyDockPanel.cpp; its creator is in
//	unsorted/tMetaClientSupplyDockPanelCreator.cpp.
//
//	Name from the exe's RTTI (.?AVtMetaClientSupplyDockPanel@@, derived from tMetaClientPanel).
//	Its vtable 0x007b57b4 keeps tMetaClientPanel's (0x007b619c) slots 0 to 2, 5 to 9, 11 to 13,
//	16, 17 and 20, and replaces slots 3 (0x005f5155), 4 (0x005f5222), 14 (0x005f55f4),
//	15 (0x005f5848), 18 (0x005f54c6), 19 (0x005f5594) and the destructor (slot 10, 0x005f4ff2).
//	0x1cc bytes: the creator's operator new (0x005f6d72).

#if !defined( tMetaClientSupplyDockPanel_h )
#define tMetaClientSupplyDockPanel_h

#include <map>
#include <string>

#include "Common/BaseTypes.h"
#include "Common/Thread/SingleAccessWrapper.h"
#include "unsorted/fn_004d2636_object.h"
#include "unsorted/tMetaClientPanel.h"

class fn_00558656_map;
class tSupplyDockShipInfo;

#ifdef tMetaClientSupplyDockPanel_constructor	// MATCH-ONLY: set by unsorted/tMetaClientSupplyDockPanel.cpp alone
#include "unsorted/tObject_00583828.h"

// MATCH-ONLY: the panel's wrappers. The exe folds their constructors from a pointer with the one
// claimed as tObject_00583828's, which builds the optex too, so each member is built through that
// name, as unsorted/tMetaClientShipPanelCreator.h does.
template< typename tPtrType >
class fn_005f4e14_wrapper
{
public:
	class tLock
	{
	public:
		tLock( void* pointer ) { ( (tObject_00583828*)( (void**)this - 1 ) )->tObject_00583828::tObject_00583828( pointer ); }
		__forceinline ~tLock() { ( (tOptex*)this )->~tOptex(); }

		char	field_00[sizeof(tOptex)];
	};

	fn_005f4e14_wrapper( tPtrType* pointer ) : field_04( pointer ) {}
	__forceinline ~fn_005f4e14_wrapper() { ( (tSingleAccessWrapper< tPtrType >*)this )->Delete(); }

	tPtrType*	field_00;
	tLock	field_04;
};
#define tMetaClientSupplyDockPanel_wrapper fn_005f4e14_wrapper
#else
#define tMetaClientSupplyDockPanel_wrapper tSingleAccessWrapper
#endif

class tMetaClientSupplyDockPanel :public tMetaClientPanel
{
public:
	tMetaClientSupplyDockPanel();
	virtual ~tMetaClientSupplyDockPanel();			// STARFLEETOP 0x005f500e

	// HYPOTHESIS: the overrides take the base's signatures; their bodies are not written yet.
	virtual bool	fn_slot3( void );					// 0x005f5155
	virtual void	fn_slot4( void );					// 0x005f5222
	virtual void	fn_slot14( long, long, long, long, long, long, long, long );	// 0x005f55f4
	virtual void	fn_slot15( void );					// 0x005f5848
	virtual void	fn_slot18( void );					// 0x005f54c6
	virtual void	fn_slot19( void );					// 0x005f5594

	// 0x005f5222 stores these four member pointers in callbacks. RTTI at
	// vftable 0x007b580c gives tMetaClientSupplyDockPanel and tAsyncProcedure**.
	void fn_005f5336( nSwitch::tAsyncProcedure** procedure );
	void fn_005f539a( nSwitch::tAsyncProcedure** procedure );
	void fn_005f53fe( nSwitch::tAsyncProcedure** procedure );
	void fn_005f5462( nSwitch::tAsyncProcedure** procedure );

	void fn_005f5b18();
	void fn_005f6055();
	void fn_005f61db();
	void fn_005f6364();

protected:
	// +0xd8: the 0x64-byte object whose destructor is 0x004d2636 (tMetaClientShipPanel holds
	// one at +0xe0). HYPOTHESIS: its place, which only the destructor 0x005f500e shows.
	fn_004d2636_object	field_d8;
	// HYPOTHESIS: the pointee; the destructor releases it as it does fShipRelay.
	tSmartPtr<nSwitch::tAddress>	field_13c;
	// Named by the assertion text of 0x005f6055. HYPOTHESIS: a smart pointer, as
	// tMetaClientShipPanel's fEconomyRelayID.
	tSmartPtr<nSwitch::tAddress>	fShipRelay;
	// The constructor stores at +0x144 a new block of three pointers, each set to 0; +0x148 is the
	// index of the ship shown.
	tSupplyDockShipInfo**	field_144;
	int32	field_148;
	// HYPOTHESIS: the number of ships, which 0x005f59f7 checks an index against.
	int32	field_14c;
	// HYPOTHESIS: the pointee, the ships' map that 0x005f6799 fills; its Delete is 0x005f6c0c.
	tMetaClientSupplyDockPanel_wrapper< fn_00558656_map >	field_150;
	// +0x168: not recovered.
	int32	field_168;
	// +0x16c, +0x184 and +0x19c: their Delete bodies 0x004858f3 (twice) and 0x00485924 end the
	// pointee with the _Tree destructor of std::map< std::string, double > (0x004859bc) and of
	// std::map< std::string, float > (0x00485d47), then each destroys the tOptex at its +4.
	tMetaClientSupplyDockPanel_wrapper< std::map< std::string, double > >	field_16c;
	tMetaClientSupplyDockPanel_wrapper< std::map< std::string, double > >	field_184;
	tMetaClientSupplyDockPanel_wrapper< std::map< std::string, float > >	field_19c;
	// HYPOTHESIS: the pointee, the flag 0x005f6799 sets; its Delete (0x005f6c3d) frees it without
	// a destructor.
	tMetaClientSupplyDockPanel_wrapper< bool >	field_1b4;
};

typedef char tMetaClientSupplyDockPanel_size_is_0x1cc[sizeof(tMetaClientSupplyDockPanel) == 0x1cc ? 1 : -1];

#endif
