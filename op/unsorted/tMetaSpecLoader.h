//	tMetaSpecLoader.h
//
//	Names from the exe's RTTI: tMetaSpecLoader::tCreateShipParams (vftable 0x007b1a64) and
//	tMetaSpecLoader::tMetaSpecSettings (vftable 0x007b333c, constructor 0x0058a777, destructor
//	0x0058aa27, deleting destructor 0x0058aa0b). Only the nested classes are declared.
//
#if !defined( tMetaSpecLoader_h )
#define tMetaSpecLoader_h

#pragma once

#include "Common/DataStore/Streamable.h"

// HYPOTHESIS: the member names and types of tCreateShipParams are unknown; the copy constructor
// 0x00557912 copies six dwords after the tStreamable base.
class tMetaSpecLoader
{
public:
	class tCreateShipParams : public nDataStore::tStreamable
	{
	public:
		tCreateShipParams();
		tCreateShipParams(int param_1);

		virtual void StreamOut(nDataStore::tOutput& output) const;
		virtual void StreamIn(nDataStore::tInput& input);

		int32u field_0c;
		int32u field_10;
		int32u field_14;
		int32u field_18;
		int32u field_1c;
		int32u field_20;
	};

	// The vftable holds only the deleting destructor. The constructor 0x0058a777 clears 35
	// vectors in a row from +4 (each an allocator byte, then three pointers) and stores the
	// vftable last.
	class tMetaSpecSettings
	{
	public:
		tMetaSpecSettings();
		virtual ~tMetaSpecSettings();

	protected:
		// HYPOTHESIS: 35 std::vector members (0x10 bytes each); their element types are not
		// recovered.
		int8u field_04[0x230];
	};
};

typedef char tMetaSpecLoader_tCreateShipParams_size_is_0x24[ sizeof( tMetaSpecLoader::tCreateShipParams ) == 0x24 ? 1 : -1 ];
typedef char tMetaSpecLoader_tMetaSpecSettings_size_is_0x234[ sizeof( tMetaSpecLoader::tMetaSpecSettings ) == 0x234 ? 1 : -1 ];

#endif
