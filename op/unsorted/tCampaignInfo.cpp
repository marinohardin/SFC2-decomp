#define DATASTORE_OUT_OF_LINE_WRITE	// MATCH-ONLY: StreamOut calls the out-of-line writes (0x0042a0fc, 0x0042a116)
#define DATASTORE_OUT_OF_LINE_READ	// MATCH-ONLY: StreamIn calls the out-of-line reads (0x0042a377, 0x0042a397)
#define DATASTORE_OUT_OF_LINE_READ_STRING
#include <stdlib.h>
#include "unsorted/tCampaignInfo.h"
#include "unsorted/fn_00402d77_Obj.h"
#include "unsorted/tObject_0042772f.h"
#include "Common/GenericFile.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"

// HYPOTHESIS: the version text both version members start with; its name is not known.
extern const char *g_0085c9d0;

// FUNCTION: STARFLEETOP 0x005484bd
tCampaignInfo::tCampaignInfo()
    : tDatabaseObject(3),
      m_48(""),
      m_58(""),
      m_68(""),
      m_78(""),
      m_88(""),
      m_b8(0),
      m_bc(0),
      m_c0(0),
      m_d4(""),
      m_e4(""),
      m_f4(0),
      m_138(0),
      m_13c(0),
      m_140(0),
      m_144(0),
      m_148(g_0085c9d0),
      m_158(g_0085c9d0)
{
    fObjectVersion = 3;
}

// Reads the campaign's file: the texts and numbers of the top section, then the "Missions" and
// "Races" sections, whose entries fill the two lists.
// MATCH-ONLY: the casts name the folded push_backs the original calls.
// FUNCTION: STARFLEETOP 0x005486ff
tCampaignInfo::tCampaignInfo(std::istream &in)
    : tDatabaseObject(3),
      m_48(""),
      m_58(""),
      m_68(""),
      m_78(""),
      m_88(""),
      m_b8(0),
      m_bc(0),
      m_c0(0),
      m_d4(""),
      m_e4(""),
      m_f4(0),
      m_138(0),
      m_13c(0),
      m_140(0),
      m_144(0),
      m_148(g_0085c9d0),
      m_158(g_0085c9d0)
{
    fObjectVersion = 3;

    tGFSection file;
    std::string value;
    file.ReadStream(&in);

    file.GetEntry("Name", &m_48, 0);
    file.GetEntry("Description", &m_58, 0);
    file.GetEntry("EarlyMapName", &m_68, 0);
    file.GetEntry("MidMapName", &m_78, 0);
    file.GetEntry("LateMapName", &m_88, 0);
    m_d4 = m_48;

    file.GetEntry("DifficultyLevel", &value, 0);
    m_bc = atoi(value.c_str());
    file.GetEntry("Era", &value, 0);
    m_b8 = atoi(value.c_str());
    file.GetEntry("TriggerPrestige", &value, 0);
    m_c0 = atoi(value.c_str());
    file.GetEntry("TriggerMission", &m_c4, 0);

    tGFSection *section = file.FindSection("Missions");
    if (section != 0)
    {
        for (tGFEntry *entry = section->GetFirstEntry(); entry != 0; entry = entry->GetNextEntry())
        {
            entry->GetEntryValue(&value, 0);
            ((fn_00402d77_Obj *)&m_98)->fn_00402d77(value);
        }
    }

    section = file.FindSection("Races");
    if (section != 0)
    {
        for (tGFEntry *entry = section->GetFirstEntry(); entry != 0; entry = entry->GetNextEntry())
        {
            entry->GetEntryValue(&value, 0);
            ((tObject_0042772f *)&m_a8)->fn_0042772f(atoi(value.c_str()));
        }
    }

    file.GetEntry("ServerPassword", &m_f8, 0);
}

// The game's copy of tGFEntry's method lies among tCampaignInfo's code.
// FUNCTION: STARFLEETOP 0x00548c4f
std::string tGFEntry::GetEntryValue( std::string* value, eGFEntryType* type )
{
	if( type != 0 )
	{
		*type = field_001c;
	}
	if( value != 0 )
	{
		*value = field_0020;
	}
	return field_0020;
}

// The game's copy of tGFSection's method lies here too. 1 is tGFSection::GetType's answer.
// FUNCTION: STARFLEETOP 0x00548cab
tGFSection* tGFSection::FindSection( std::string name )
{
	return (tGFSection*) FindItem( name, (eGFItemType) 1 );
}

namespace nDataStore
{
// MATCH-ONLY: declared before its first use, as an explicit specialization must be; defined at
// 0x0054491b.
template<>
tOutput& operator<<( tOutput& output, const std::vector< std::string >& value );
}

// HYPOTHESIS: the vector writer for the list at +0xa8; the symbol table has no name for it.
nDataStore::tOutput &fn_0054a96f(nDataStore::tOutput &output, const std::vector<long> &value);

// MATCH-ONLY: defined here because StreamOut inlines the signed write but calls the unsigned one
// (0x00535919); DATASTORE_INLINE_NUMBER_WRITE in DataStoreOutput.h makes both inline.
inline nDataStore::tOutput& nDataStore::tOutput::operator<<( int32s value )
{
	Write( (const byte*)&value, sizeof( value ) );

	return *this;
}

// HYPOTHESIS: the casts; the original calls the unsigned writer for these two members.
// FUNCTION: STARFLEETOP 0x00548cf8
void tCampaignInfo::StreamOut(nDataStore::tOutput &output) const
{
    tDatabaseObject::StreamOut(output);
    fn_0054a96f(output << m_48 << m_58 << m_68 << m_78 << m_88 << m_98, m_a8)
        << m_b8 << m_bc << m_c0 << m_c4 << m_d4 << m_e4 << m_f4 << m_f8 << m_108
        << m_138 << m_13c << (int32u)m_140 << (int32u)m_144 << m_148 << m_158;
}

namespace nDataStore
{
// Defined in unsorted/fn_00544000.cpp (0x00544970).
template<>
tInput& operator>>( tInput& input, std::vector< std::string >& value );
}

// Defined in unsorted/fn_0054A000.cpp: the reader for the list at +0xa8.
nDataStore::tInput &fn_0054a9c5(nDataStore::tInput &input, std::vector<long> &value);

inline nDataStore::tInput& nDataStore::tInput::operator>>( int32s& value )
{
	Read( (byte*)&value, sizeof( value ) );

	return *this;
}

// Reads any version of the object: 1 added the clock and the player counts, 2 the server's
// password, 3 the two version texts.
// FUNCTION: STARFLEETOP 0x00548e75
void tCampaignInfo::StreamIn(nDataStore::tInput &input)
{
    tDatabaseObject::StreamIn(input);

    iObjectVersion version = fObjectVersion;
    fObjectVersion = 3;

    switch (version)
    {
    case 3:
        fn_0054a9c5(input >> m_48 >> m_58 >> m_68 >> m_78 >> m_88 >> m_98, m_a8)
            >> m_b8 >> m_bc >> m_c0 >> m_c4 >> m_d4 >> m_e4 >> m_f4 >> m_f8 >> m_108
            >> m_138 >> m_13c >> m_140 >> m_144 >> m_148 >> m_158;
        break;
    case 2:
        fn_0054a9c5(input >> m_48 >> m_58 >> m_68 >> m_78 >> m_88 >> m_98, m_a8)
            >> m_b8 >> m_bc >> m_c0 >> m_c4 >> m_d4 >> m_e4 >> m_f4 >> m_f8 >> m_108
            >> m_138 >> m_13c >> m_140 >> m_144;
        m_148 = "0.0";
        m_158 = "0.0";
        break;
    case 1:
        fn_0054a9c5(input >> m_48 >> m_58 >> m_68 >> m_78 >> m_88 >> m_98, m_a8)
            >> m_b8 >> m_bc >> m_c0 >> m_c4 >> m_d4 >> m_e4 >> m_f4 >> m_108
            >> m_138 >> m_13c >> m_140 >> m_144;
        m_148 = "0.0";
        m_158 = "0.0";
        break;
    case 0:
        fn_0054a9c5(input >> m_48 >> m_58 >> m_68 >> m_78 >> m_88 >> m_98, m_a8)
            >> m_d4 >> m_b8 >> m_bc >> m_e4 >> m_f4 >> m_c0 >> m_c4;
        m_148 = "0.0";
        m_158 = "0.0";
        break;
    }
}

#include "unsorted/fn_00573a8a_Object.h"
#include "unsorted/fn_0053f5ad_owner.h"

std::ostream& __cdecl fn_00404e8a( std::ostream& os, const std::string& str );	// the string inserter (unsorted/fn_00404000.cpp)

// The SDK's inline destructors of the buffer and its writer, expanded into the SQL function below
// as in the original.
inline nDataStore::tOutput::~tOutput()
{
	Close( fCleanUpBuffer );
}

// MATCH-ONLY: the linker folded this destructor with the one claimed on fn_005717f7_vector
// (0x00571a7a); the SQL function calls it under that name.
template<> inline std::vector< byte >::~vector()
{
	( (fn_005717f7_vector*)this )->fn_005717f7_vector::~fn_005717f7_vector();
}

inline nDataStore::tBuffer::~tBuffer()
{
}

// FUNCTION: STARFLEETOP 0x005492dc
void tCampaignInfo::SQLFillInsertStream(std::stringstream *SQL, bool lastOne)
{
    nDataStore::tBuffer buffer;
    nDataStore::tOutput output(&buffer);

    tDatabaseObject::SQLFillInsertStream(SQL);

    fn_00404e8a(fn_00404e8a(fn_00404e8a(fn_00404e8a(fn_00404e8a(*SQL
        << "'", fn_006fc200(m_48))
        << "', '", fn_006fc200(m_58))
        << "', '", fn_006fc200(m_68))
        << "', '", fn_006fc200(m_78))
        << "', '", fn_006fc200(m_88))
        << "', ";

    output << m_98;
    fn_00573882()->fn_00573978(SQL, &buffer, 0);
    buffer.Clear();

    fn_0054a96f(output, m_a8);
    fn_00573882()->fn_00573978(SQL, &buffer, 0);
    buffer.Clear();

    fn_00404e8a(fn_00404e8a(fn_00404e8a(fn_00404e8a(*SQL
        << m_b8 << ", " << m_bc << ", " << m_c0
        << ", '", fn_006fc200(m_c4))
        << "', '", fn_006fc200(m_d4))
        << "', '", fn_006fc200(m_e4))
        << "', " << m_f4
        << ", '", fn_006fc200(m_f8))
        << "', ";

    output << m_108;
    fn_00573882()->fn_00573978(SQL, &buffer, 0);
    // MATCH-ONLY: buffer.Clear(), which the original expanded only here, down to the call of the
    // clear() of the vector at +0x08; that one is claimed on fn_0053f5ad_owner (0x0053f461).
    ((fn_0053f5ad_owner *)((char *)&buffer + 0x08))->fn_0053f461();

    fn_00404e8a(fn_00404e8a(*SQL
        << m_138 << ", " << m_13c << ", " << m_140 << ", " << m_144
        << ", '", fn_006fc200(m_148))
        << "', '", fn_006fc200(m_158))
        << "' )";
}

// FUNCTION: STARFLEETOP 0x005497c3
void tCampaignInfo::SQLFillUpdateStream(std::stringstream *SQL, bool lastOne)
{
    nDataStore::tBuffer buffer;
    nDataStore::tOutput output(&buffer);

    tDatabaseObject::SQLFillUpdateStream(SQL, lastOne);

    fn_00404e8a(fn_00404e8a(fn_00404e8a(fn_00404e8a(fn_00404e8a(*SQL
        << "TemplateName='", fn_006fc200(m_48))
        << "', Description='", fn_006fc200(m_58))
        << "', EarlyMapName='", fn_006fc200(m_68))
        << "', MidMapName='", fn_006fc200(m_78))
        << "', LateMapName='", fn_006fc200(m_88))
        << "', ";

    output << m_98;
    fn_00573882()->fn_00573a8a(SQL, "MissionListSize", "MissionList", buffer, 0);
    buffer.Clear();

    fn_0054a96f(output, m_a8);
    fn_00573882()->fn_00573a8a(SQL, "RaceListSize", "RaceList", buffer, 0);
    buffer.Clear();

    fn_00404e8a(fn_00404e8a(fn_00404e8a(fn_00404e8a(*SQL
        << "CampaignEra=" << m_b8 << ", CampaignDifficulty=" << m_bc << ", TriggerPrestige=" << m_c0
        << ", TriggerMission='", fn_006fc200(m_c4))
        << "', CampaignName='", fn_006fc200(m_d4))
        << "', CharacterName='", fn_006fc200(m_e4))
        << "', CharacterRace=" << m_f4
        << ", ServerPassword='", fn_006fc200(m_f8))
        << "', ";

    output << m_108;
    fn_00573882()->fn_00573a8a(SQL, "CurrentTimeSize", "CurrentTime", buffer, 0);
    // MATCH-ONLY: buffer.Clear(), expanded only here as in SQLFillInsertStream above.
    ((fn_0053f5ad_owner *)((char *)&buffer + 0x08))->fn_0053f461();

    fn_00404e8a(fn_00404e8a(*SQL
        << "PlayersCurrent=" << m_138 << ", PlayersMax=" << m_13c
        << ", PlayersLoggedOnCurrent=" << m_140 << ", PlayersLoggedOnMax=" << m_144
        << ", ServerVersion='", fn_006fc200(m_148))
        << "', ValidClientVersion='", fn_006fc200(m_158))
        << "'";
}

// FUNCTION: STARFLEETOP 0x00549d84
const char *tCampaignInfo::SQLTableName() const
{
    return "CampaignInfo";
}

// FUNCTION: STARFLEETOP 0x00549d8a
const char *tCampaignInfo::SQLFieldNames() const
{
    return " ( ID, Locked, LockID, TemplateName, Description, EarlyMapName, MidMapName, LateMapName, MissionListSize, MissionList, RaceListSize, RaceList, CampaignEra, CampaignDifficulty, TriggerPrestige, TriggerMission, CampaignName, CharacterName, CharacterRace, ServerPassword, CurrentTimeSize, CurrentTime, PlayersCurrent, PlayersMax, PlayersLoggedOnCurrent, PlayersLoggedOnMax, ServerVersion, ValidClientVersion ) ";
}
