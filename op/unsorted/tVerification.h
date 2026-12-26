//	unsorted/tVerification.h
//
//	tVerification, a streamable the client security initialize procedure holds. Its functions
//	are in unsorted/tVerification.cpp.
//
//	Name from the exe's RTTI (.?AVtVerification@@, derived from nDataStore::tStreamable). Its
//	vtable 0x007b1ec4 holds the scalar deleting destructor (0x0055fb62) and the two streaming
//	slots, StreamOut (0x005d09d7) and StreamIn (0x005d09e9); the constructors are 0x0055fae0 and
//	0x005d0933, the destructor 0x005d098d.

#if !defined( tVerification_h )
#define tVerification_h

#include "Common/BaseTypes.h"
#include "Common/DataStore/Streamable.h"
#include "Common/Crypto/CRC32.h"
#include "unsorted/fn_005d0e0c_tree.h"
#include "unsorted/fn_0055fd64_tree.h"

// 0x424 bytes: the distance between the two members of the client security initialize procedure
// (nAsyncClientSecurityProcedures::tInitialize) that follow its base.
class tVerification : public nDataStore::tStreamable
{
public:
	tVerification();
	tVerification( const tVerification& other );
	virtual ~tVerification();

	// Both hand the member at +0x0c and the stream to one routine (0x005d1101 out, 0x005d115f in).
	virtual	void StreamOut( nDataStore::tOutput& output ) const;
	virtual	void StreamIn( nDataStore::tInput& input );

	// HYPOTHESIS: 0x005d09fb files each file's CRC under its name in the map at +0x0c.
	void fn_005d09fb( const std::vector<std::string>& files );
	// HYPOTHESIS: another verification and a stream, both as ints; 0x005d037d passes its own on.
	bool fn_005d0aab( int a, int b );
	// Files the CRCs of a folder's files (param_1) that match a pattern (param_2).
	void fn_005d0bac( const std::string& param_1, const std::string& param_2 );

protected:
	// The constructor 0x005d0933 builds +0x0c with a map's _Tree::_Init (0x0055fd14) and +0x20 with
	// tCRC32's constructor; the destructor 0x005d098d destroys them in reverse. The map's nodes are
	// 0x24 bytes and its destructor (0x005d0dd4) erases them with 0x0055dd78, a map of string to int.
	// HYPOTHESIS: the names; no evidence gives them.
	std::map<std::string, int, fn_0055dd78_less> field_0c;
	tCRC32 field_20;
};

typedef char tVerification_size_is_0x424[sizeof(tVerification) == 0x424 ? 1 : -1];

// Stream the map out and in; defined in unsorted/fn_005D1000.cpp's range.
// HYPOTHESIS: the parameter types, from the two calls here.
nDataStore::tOutput& fn_005d1101( nDataStore::tOutput& output, const std::map<std::string, int, fn_0055dd78_less>& map );
nDataStore::tInput& fn_005d115f( nDataStore::tInput& input, std::map<std::string, int, fn_0055dd78_less>& map );

#endif
