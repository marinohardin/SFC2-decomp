#include "unsorted/tCampaignInfo.h"
#include "Common/GenericFile.h"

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
