//	tPoliticalTensionMatrix.h
//
//	A database object whose name and nested classes come from the exe's RTTI
//	(tPoliticalTensionMatrix, tPoliticalTensionVector vtable 0x00798214,
//	tPoliticalTension vtable 0x00798224).
//
#if !defined( tPoliticalTensionMatrix_h )
#define tPoliticalTensionMatrix_h

#include <string>
#include <vector>

#include "Common/BaseTypes.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/Streamable.h"
#include "Common/Database/DatabaseObject.h"
#include "unsorted/fn_0045cf63_owner.h"

// HYPOTHESIS: the matrix's own members and virtuals are not recovered.
class tPoliticalTensionMatrix : public nDatabase::tDatabaseObject
{
public:
	class tPoliticalTensionVector : public nDataStore::tStreamable
	{
	public:
		// Defined below the matrix: tools/manifest.py reads a class two levels deep only there.
		class tPoliticalTension;

		// 0x0053adef
		tPoliticalTensionVector();
		tPoliticalTensionVector( const tPoliticalTensionVector& source );
		// The destructor is implicit: 0x0042743e stores no vtable.

		virtual	void StreamOut( nDataStore::tOutput& output ) const;
		virtual	void StreamIn( nDataStore::tInput& input );

		// HYPOTHESIS: layout read from the copy constructor at 0x004273eb: one scalar,
		// then a 16-byte member copied out of line (0x00427740), taken as a std::vector.
		int32u								field_0xc;
		std::vector< tPoliticalTension >	field_0x10;
	};

	tPoliticalTensionMatrix();

	// HYPOTHESIS: a virtual of the matrix that returns a text of the original's data.
	const char* fn_0053b472() const;
	const char* fn_0053b46c() const;

	virtual	void StreamOut( nDataStore::tOutput& output ) const;
	virtual	void StreamIn( nDataStore::tInput& input );

	virtual void SQLFillInsertStream( std::stringstream* SQL, bool lastOne = false );
// SQL Operations
	virtual void SQLFillUpdateStream( std::stringstream* SQL, bool lastOne = false );

	// HYPOTHESIS: looks up the tension between two parties; false when there is none.
	bool fn_0053b478( int32 param_1, int32 param_2, tPoliticalTensionVector::tPoliticalTension& tension );
	// HYPOTHESIS: the text of a tension; the flag's meaning is not known.
	std::string fn_0053ba92( const tPoliticalTensionVector::tPoliticalTension& tension, bool param_2 );
	// HYPOTHESIS: builds the text fn_0053ba92 returns; signature from that caller.
	std::string fn_0053b4bf( const tPoliticalTensionVector::tPoliticalTension& tension, bool param_2 );
	// 0x0054e4dc, in unsorted/fn_0054E4DC.cpp.
	tPoliticalTensionMatrix& operator=( const tPoliticalTensionMatrix& other );
	// MATCH-ONLY: tMapCtlrS names the assignment this way, passing the other matrix's address
	// as a number.
	void fn_0054e4dc( unsigned long param_1 ) { *this = *(const tPoliticalTensionMatrix*)param_1; }

	// HYPOTHESIS: 0x0056571c destroys a local matrix by destroying a 16-byte member at +0x48
	// out of line (0x0045275f), then the base; the object is 0x60 bytes. Taken as the
	// matrix's vectors. The two words after it are floats: the constructor at 0x0053ae53
	// stores them from the x87 stack.
	std::vector< tPoliticalTensionVector >	field_0x48;
	float									field_0x58;
	float									field_0x5c;
};

// HYPOTHESIS: layout not recovered past the tStreamable base.
class tPoliticalTensionMatrix::tPoliticalTensionVector::tPoliticalTension : public nDataStore::tStreamable
{
public:
	// 0x0053ada7
	tPoliticalTension();
	// MATCH-ONLY: the implicit assignment, whose out-of-line body 0x0045cf63 is claimed on a
	// placeholder class; the casts name it.
	tPoliticalTension& operator=( const tPoliticalTension& other )
	{
		((fn_0045cf63_owner*)this)->fn_0045cf63( *(const fn_0045cf63_owner*)&other );
		return *this;
	}

	virtual	void StreamOut( nDataStore::tOutput& output ) const;
	virtual	void StreamIn( nDataStore::tInput& input );

	// The body at 0x00529b3b, which the exe shares between classes: reads the three members.
	void fn_00529b3b( nDataStore::tInput& input );

	// HYPOTHESIS: 0x18 bytes in all, from the element stride of the vector copy at
	// 0x00427740; the first two members' types are not recovered. 0x0053aee1 loads the
	// third on the x87 stack.
	int32u	field_0xc;
	int32u	field_0x10;
	float	field_0x14;
};

namespace nDataStore
{
// Defined in unsorted/fn_0053C000.cpp (0x0053c220).
template<> tInput& operator>>( tInput& input, std::vector< tPoliticalTensionMatrix::tPoliticalTensionVector::tPoliticalTension >& value );
// Defined in unsorted/fn_0053C000.cpp (0x0053c2b4).
template<> tInput& operator>>( tInput& input, std::vector< tPoliticalTensionMatrix::tPoliticalTensionVector >& value );
}

// Defined in unsorted/fn_0045C288.cpp (0x0045c707).
template<> std::vector< tPoliticalTensionMatrix::tPoliticalTensionVector::tPoliticalTension >& std::vector< tPoliticalTensionMatrix::tPoliticalTensionVector::tPoliticalTension >::operator=( const std::vector< tPoliticalTensionMatrix::tPoliticalTensionVector::tPoliticalTension >& _X );

#endif
