//	tNewsStory.cpp: tNewsStory, a news story as the server's database holds it.

#include "unsorted/tNewsStory.h"

// HYPOTHESIS: slot 9 of the table is SQLFieldNames, the virtual that follows SQLTableName in
// tDatabaseObject; the text it returns (at 0x0085c5bc) is a column list.
// FUNCTION: STARFLEETOP 0x00547100
const char* tNewsStory::SQLFieldNames() const
{
	return " ( ID, Locked, LockID, PersistenceLevel, UrgencyLevel, Category, IdiomSize, Idiom, NewsTime, TimeDetail, Color ) ";
}

// HYPOTHESIS: slot 8 of the table is SQLTableName; the text it returns (at 0x0085c630) is the
// table's name.
// FUNCTION: STARFLEETOP 0x00547106
const char* tNewsStory::SQLTableName() const
{
	return "NewsStory";
}
