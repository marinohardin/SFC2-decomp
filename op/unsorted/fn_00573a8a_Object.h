//	fn_00573a8a_Object.h: the object that writes a data store buffer into an SQL statement.
// Evidence:  its functions at 0x00573882 to 0x00573a8a and calls from the SQL writers of tShip and
//            the character (original name and file unknown)

#ifndef fn_00573a8a_Object_h
#define fn_00573a8a_Object_h 1

#include <iosfwd>
#include <string>

#include "Common/DataStore/DataStoreBuffer.h"

// HYPOTHESIS: the symbol table gives no class. The parameter types are read from how 0x00573a8a
// passes them on and from tShip's calls: the statement, the names of the size column and of the
// data column, the data and a flag.
class fn_00573a8a_Object
{
public:
	// HYPOTHESIS: the form of an insert, without the column names.
	void fn_00573978( std::stringstream* param_1, const nDataStore::tBuffer* param_2, int param_3 );
	void fn_005738ec( std::stringstream* param_1, const byte* param_2, long param_3, int param_4 );
	void fn_005739a2( std::stringstream* param_1, std::string param_2, std::string param_3, long param_4, unsigned long param_5, int param_6 );
	void fn_00573a8a( std::stringstream* param_1, std::string param_2, std::string param_3, const nDataStore::tBuffer& param_4, int param_5 );
};

// The one instance, made at the first call and kept at 0x00c38744.
fn_00573a8a_Object *fn_00573882();

#endif	// fn_00573a8a_Object_h
