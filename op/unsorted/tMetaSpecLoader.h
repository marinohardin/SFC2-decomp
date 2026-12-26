//	tMetaSpecLoader.h
//
//	Names from the exe's RTTI: tMetaSpecLoader::tCreateShipParams (vftable 0x007b1a64) and
//	tMetaSpecLoader::tMetaSpecSettings (vftable 0x007b333c, constructor 0x0058a777, destructor
//	0x0058aa27, deleting destructor 0x0058aa0b). Only the nested classes are declared.
//
#if !defined( tMetaSpecLoader_h )
#define tMetaSpecLoader_h

#pragma once

#include <string>
#include <vector>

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
		tCreateShipParams(int32u a1, int32u a2, int32u a3, int32u a4, int32u a5, int32u a6);
		// HYPOTHESIS: 0x0052ca57 passes it six values on its own object and uses no result.
		void fn_0058b394(int32u a1, int32u a2, int32u a3, int32u a4, int32u a5, int32u a6);

		virtual void StreamOut(nDataStore::tOutput& output) const;
		virtual void StreamIn(nDataStore::tInput& input);

		int32u field_0c;
		int32u field_10;
		int32u field_14;
		int32u field_18;
		int32u field_1c;
		int32u field_20;
	};

	// The vftable holds only the deleting destructor. The constructor 0x0058a777 clears 34
	// vectors in a row from +4 (each an allocator byte, then three pointers) and stores the
	// vftable last.
	class tMetaSpecSettings
	{
	public:
		// MATCH-ONLY: throw(), since 0x0058b3b9 sets no unwind state before the call.
		tMetaSpecSettings() throw();
		virtual ~tMetaSpecSettings();

		// HYPOTHESIS: called by 0x0058b3b9 on the new settings; not identified.
		void fn_0058ac34();
		// HYPOTHESIS: the second step of 0x0058ac34, at 0x0058ac45; not identified.
		void fn_0058ac45();

	protected:
		// The destructor 0x0058aa27 calls std::vector<std::string>'s destructor on each.
		std::vector<std::string> field_04;
		std::vector<std::string> field_14;
		std::vector<std::string> field_24;
		std::vector<std::string> field_34;
		std::vector<std::string> field_44;
		std::vector<std::string> field_54;
		std::vector<std::string> field_64;
		std::vector<std::string> field_74;
		std::vector<std::string> field_84;
		std::vector<std::string> field_94;
		std::vector<std::string> field_a4;
		std::vector<std::string> field_b4;
		std::vector<std::string> field_c4;
		std::vector<std::string> field_d4;
		std::vector<std::string> field_e4;
		std::vector<std::string> field_f4;
		std::vector<std::string> field_104;
		std::vector<std::string> field_114;
		std::vector<std::string> field_124;
		std::vector<std::string> field_134;
		std::vector<std::string> field_144;
		std::vector<std::string> field_154;
		std::vector<std::string> field_164;
		std::vector<std::string> field_174;
		std::vector<std::string> field_184;
		std::vector<std::string> field_194;
		std::vector<std::string> field_1a4;
		std::vector<std::string> field_1b4;
		std::vector<std::string> field_1c4;
		std::vector<std::string> field_1d4;
		std::vector<std::string> field_1e4;
		std::vector<std::string> field_1f4;
		std::vector<std::string> field_204;
		std::vector<std::string> field_214;
	};
};

typedef char tMetaSpecLoader_tCreateShipParams_size_is_0x24[ sizeof( tMetaSpecLoader::tCreateShipParams ) == 0x24 ? 1 : -1 ];
typedef char tMetaSpecLoader_tMetaSpecSettings_size_is_0x224[ sizeof( tMetaSpecLoader::tMetaSpecSettings ) == 0x224? 1 : -1 ];

#endif
