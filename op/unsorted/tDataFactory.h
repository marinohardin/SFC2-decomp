//	unsorted/tDataFactory.h
//
//	tDataFactory, a generic-file section the servers read their data through. Its functions are in
//	unsorted/tDataFactory.cpp and unsorted/fn_005B5000.cpp.
//
//	Name from the exe's RTTI (.?AVtDataFactory@@, derived from tGFSection). Its vtable 0x007b41b8
//	keeps tGFSection's slots and replaces the destructor (slot 0, 0x005b52bf), ReadStream (slot 4,
//	0x005b5309) and WriteStream (slot 5, 0x005b566b). The constructor is 0x005b5190; the
//	destructor 0x005b52fe sets the vtable and calls tGFSection's, so no member of its own has a
//	destructor.

#if !defined( tDataFactory_h )
#define tDataFactory_h

#include "Common/BaseTypes.h"
#include "Common/GenericFile.h"

class tDataFactory : public tGFSection
{
public:
	// HYPOTHESIS: the parameter's type; the constructor only hands its 4 bytes to 0x005b52db.
	tDataFactory( const char* param_1 );
	virtual ~tDataFactory();

	// HYPOTHESIS: a member (called on this), not named by any symbol.
	void fn_005b52db( const char* param_1 );

	virtual void ReadStream( std::istream* stream );									// slot 4
	virtual void WriteStream( std::ostream* stream, std::string prefix );				// slot 5

protected:
	// HYPOTHESIS: not recovered; the size is the class recovery's estimate.
	int8u field_20[0x3c - 0x20];
};

// HYPOTHESIS: 0x3c bytes, the class recovery's estimate (no allocation seen).
typedef char tDataFactory_size_is_0x3c[sizeof(tDataFactory) == 0x3c ? 1 : -1];

#endif
