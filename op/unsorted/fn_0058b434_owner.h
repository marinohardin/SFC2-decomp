//	fn_0058b434_owner.h: the class whose destructor is 0x0058b434, shared with the unit of 0x0052b1f2.
// Evidence:  its own destructor (original name and file unknown)

#ifndef fn_0058b434_owner_h
#define fn_0058b434_owner_h 1

#include <vector>
#include "Common/DataStore/Streamable.h"
#include "unsorted/tSpecEntry.h"
#include "unsorted/tFighterSpecEntry.h"
#include "unsorted/tMetaSpecLoader.h"

// HYPOTHESIS: a 0x30-byte streamable member with nothing of its own to destroy; its class is not
// known.
class fn_0058b434_member : public nDataStore::tStreamable
{
public:
	virtual void StreamOut( nDataStore::tOutput& output ) const;
	virtual void StreamIn( nDataStore::tInput& input );

	char pad0c[0x30 - 0x0c];
};

// HYPOTHESIS: the class is not known; only what its destructor destroys is declared.
class fn_0058b434_owner
{
public:
	~fn_0058b434_owner();

	std::vector< tSpecEntry >			field_00;
	std::vector< tFighterSpecEntry >	field_10;
	fn_0058b434_member					field_20;
	tMetaSpecLoader::tMetaSpecSettings	field_50;
};

#endif // fn_0058b434_owner_h
