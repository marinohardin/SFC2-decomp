#define XTREE_OUT_OF_LINE_INSERT	// MATCH-ONLY: the tree's insert is called, never emitted here
#define XSTRING_OUT_OF_LINE_COPY_BUFFER	// MATCH-ONLY: _Copy of basic_string is called, never emitted here
#define DATASTORE_OUT_OF_LINE_BUFFER_GET	// MATCH-ONLY: tBuffer::Get is the out-of-line copy in fn_0042A000.cpp (0x0042a31c)
#define DATASTORE_OUT_OF_LINE_BUFFER_READ	// MATCH-ONLY: no unit defines tBuffer::Read (0x00428313) yet; a consumer keeps the original code until one does
#define XTREE_OUT_OF_LINE_ERASE	// MATCH-ONLY: the lookup's single-element erase is the copy in unsorted/fn_006F98A0.cpp (0x006f9ad0)
#include "Common/DataStore/Streamable.h"
#include "Common/Crypto/CRC32.h"
#include "Common/DataStore/DataStoreInput.h"
#include <typeinfo.h>
// MATCH-ONLY: the lookup's insert (0x006f98a0) is there too; VC6 still emits the library's copy of it here.
typedef nDataStore::tStreamable::iObjectIDInfoLookup::_Imp fn_006f98a0_tree;
template<> fn_006f98a0_tree::_Pairib fn_006f98a0_tree::insert( const value_type& _V );
namespace nDataStore
{
// FUNCTION: STARFLEETOP 0x006f8b00
tStreamable::tCRCFailed::tCRCFailed( const std::string& toObject, const std::string& forObject, const char* file, int32 lineNumber )
: tBaseException( "tStreamable::tCRCFailed", file, lineNumber )
{
	try
	{
		fToObject = toObject;
		fForObject = forObject;
	}
	catch( ... )
	{
	}
}
// The destructor is implicit (base and member destructors); the vftable brings both in.
// FUNCTION: STARFLEETOP 0x006f8cb0 ??_GtCRCFailed@tStreamable@nDataStore@@UAEPAXI@Z

// FUNCTION: STARFLEETOP 0x006f8cd0 ??1tCRCFailed@tStreamable@nDataStore@@UAE@XZ

// FUNCTION: STARFLEETOP 0x006f8d50
void tStreamable::tCRCFailed::ReportException( const char* caughtDescription )
{
	tBaseException::ReportException( caughtDescription );
}

// FUNCTION: STARFLEETOP 0x006f8e90
tStreamable::tObjectIDInfo::tObjectIDInfo()
: fCRC( 0xffffffff )
{
}

// FUNCTION: STARFLEETOP 0x006f8eb0
tStreamable::tStreamable( iObjectVersion versionNumber )
: fObjectID( 0xffffffff )
, fObjectVersion( versionNumber )
{
}

// FUNCTION: STARFLEETOP 0x006f8ed0
tStreamable::~tStreamable()
{
}

// The inlined basic_string::_Freeze and _Tidy lack the toolchain's _FROZEN test (the library
// difference noted at 0x00708820); the rest of 0x006f8ee0 lines up.
// FUNCTION: STARFLEETOP 0x006f8ee0
tStreamable::iObjectID tStreamable::GetObjectID() const
{
	if( fObjectID == tCRC32::kDefaultSeed )
	{
		const type_info& objectType = typeid( *this );

		tObjectIDInfo* idInfo = &fObjectIDInfoLookup[ &objectType ];

		if( idInfo->fCRC == tCRC32::kDefaultSeed )
		{
			tCRC32 crc;
			std::string name = objectType.raw_name();
			idInfo->fObjectName = objectType.name();
			idInfo->fCRC = crc.UpdateCRC( tCRC32::kDefaultSeed, name.begin(), name.size() );
		}

		fObjectID = idInfo->fCRC;
	}

	return fObjectID;
}

// FUNCTION: STARFLEETOP 0x006f9130
tStreamable::iObjectVersion tStreamable::GetVersion() const
{
	return fObjectVersion;
}

#line 102
// FUNCTION: STARFLEETOP 0x006f9140
nDataStore::tInput& operator>>( nDataStore::tInput& input, tStreamable& object )
{

	tStreamable::iObjectID objID;

	tStreamable::iObjectVersion defaultVer = object.GetVersion();

	if( input.CheckFlags( tInput::kReadVersion ) )
	{
		input >> object.fObjectVersion;
	}
	else
	{
		object.fObjectVersion = 0;
	}

	if( input.CheckFlags( tInput::kDefaultVersion ) )
	{
		object.fObjectVersion = defaultVer;
	}

	if( input.CheckFlags( tInput::kReadCRC ) )
	{
		input >> objID;

		if( input.CheckFlags( tInput::kValidateCRC ) && objID != object.GetObjectID() )
		{


			const type_info& objectType = typeid( object );
			std::string objectName = objectType.name();
			std::string packetFor;

			for( tStreamable::iObjectIDInfoLookup::iterator i = tStreamable::fObjectIDInfoLookup.begin();
				 i != tStreamable::fObjectIDInfoLookup.end();
				 i++ )
			{
				if( i->second.fCRC == objID )
				{
					packetFor = i->second.fObjectName;
					break;
				}
			}

			throw tStreamable::tCRCFailed( objectName, packetFor, __FILE__, __LINE__ );
		}
	}

	object.StreamIn( input );

	return input;
}
#line 143
// MATCH-ONLY: defined here, not in address order; placed earlier it changes the copy constructor.
// FUNCTION: STARFLEETOP 0x006f8d90
// FUNCTION: STARFLEETOP 0x006f8d70
tStreamable::iObjectIDInfoLookup tStreamable::fObjectIDInfoLookup;

// HYPOTHESIS: the compiler's implicit memberwise copy constructor, written out. The inlined
// basic_string::assign of fForObject lacks the toolchain's _FROZEN test (the library difference
// noted at 0x00708820); the rest lines up.
// FUNCTION: STARFLEETOP 0x006f92c0
tStreamable::tCRCFailed::tCRCFailed( const tCRCFailed& other )
: tBaseException( other )
, fToObject( other.fToObject )
, fForObject( other.fForObject )
{
}

};

// MATCH-ONLY: included after fObjectIDInfoLookup, whose initializer symbols shift when the
// header's inline functions come first; the CRC write below is inlined.
#define DATASTORE_INLINE_NUMBER_WRITE
#include "Common/DataStore/DataStoreOutput.h"

namespace nDataStore
{

// FUNCTION: STARFLEETOP 0x006f9420
nDataStore::tOutput& operator<<( nDataStore::tOutput& output, const tStreamable& object )
{
	if( output.CheckFlags( tOutput::kOutputVersion ) )
	{
		output << object.GetVersion();
	}

	if( output.CheckFlags( tOutput::kOutputCRC ) )
	{
		output << object.GetObjectID();
	}

	object.StreamOut( output );

	return output;
}

};
