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
	// Members that do not use this: ReadStream and 0x005b5ae0 load ecx for the calls.
	int fn_005b50e0( std::string name );
	int fn_005b5136( std::string name );
	// Members: ReadStream calls the first and the third on its own this, 0x005b8538 the second on its
	// tDataFactory, and the third and the fourth call each other.
	bool fn_005b56d5( int type );
	tGFSection* fn_005b5a32( std::string name );
	bool fn_005b5a9e( std::istream* stream, tGFSection* section, tGFSection* context );
	bool fn_005b5ae0( std::istream* stream, tGFSection* section, tGFSection* context );	// true (0x005b600a) or false (0x005b6010)

	virtual void ReadStream( std::istream* stream );									// slot 4
	virtual void WriteStream( std::ostream* stream, std::string prefix );				// slot 5

protected:
	// HYPOTHESIS: names not recovered; the layout is what ReadStream (0x005b5309) uses, the size the
	// room 0x005b793a leaves for the object in its frame.
	int32 field_20;				// "Data/Offsets/Data": where the data starts in the stream
	int32 field_24;				// the stream's place while a text is read
	int32 field_28;				// "Data/Offsets/Text": where the texts start, counted from field_20
	tGFSection* field_2c;
	tGFSection* field_30;
	tGFSection* field_34;
	tGFSection* field_38;
	int32 field_3c[4];			// "Data/Sizes/...", in the order of the names at 0x0086fea4, as fn_005b5136 gives it
	char field_4c[0x100];		// one value as read from the stream
	int* field_14c;				// this and the next point at field_4c (0x005b5309)
	float* field_150;
};

// HYPOTHESIS: 0x154 bytes: 0x005b793a has one as a local variable, and the next variable in its
// frame starts that far above it.
typedef char tDataFactory_size_is_0x154[sizeof(tDataFactory) == 0x154 ? 1 : -1];

#endif
