//	fn_005d8703_ptr.h
//
//	The smart pointer nSwitch::tSwitch::fn_00714190 returns.
//
#if !defined( fn_005d8703_ptr_h )
#define fn_005d8703_ptr_h

#include "Common/SmartPtr.h"

// HYPOTHESIS: a tSmartPtr to a class with its tRefCount at offset 0; the class it points at is not
// recovered. Its assignment is the copy claimed for tRefCount (0x005d8f63).
// MATCH-ONLY: a class of its own, so that its destructor is called out of line (0x005d8703).
// A unit whose original calls the constructors by the names the symbol table has for tLanguageTag
// (0x007227b0, 0x00722050) names that base in FN_005D8703_PTR_BASE.
#ifdef FN_005D8703_PTR_BASE
#define FN_005D8703_PTR_CONSTRUCTORS
#else
#define FN_005D8703_PTR_BASE tSmartPtr< tRefCount >
#endif
class fn_005d8703_ptr : public FN_005D8703_PTR_BASE
{
public:
	fn_005d8703_ptr() {}
#ifdef FN_005D8703_PTR_CONSTRUCTORS
	__forceinline fn_005d8703_ptr( tLanguageTag* pObject ) : FN_005D8703_PTR_BASE( pObject ) {}
	fn_005d8703_ptr( const fn_005d8703_ptr& copy ) : FN_005D8703_PTR_BASE( copy ) {}
	tLanguageTag* operator=( tLanguageTag* pPtr ) { return FN_005D8703_PTR_BASE::operator=( pPtr ); }
#endif
	~fn_005d8703_ptr();
};

#endif
