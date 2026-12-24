//	tNewsStory.h: tNewsStory, a news story as the server's database holds it.

#if !defined( tNewsStory_h )
#define tNewsStory_h

#pragma once

#include "Common/Database/DatabaseObject.h"
#include "unsorted/tIdiom.h"

// The class and its base are the exe's RTTI (tNewsStory, nDatabase::tQuery<tNewsStory>,
// nDatabase::tMemberEval<tNewsStory,nDatabase::tID const&,...>). Its own members are not known yet.
class tNewsStory : public nDatabase::tDatabaseObject
{
public:
	// The nested class and its base are the exe's RTTI (tNewsStory::tDetailTime, vtable
	// 0x007b0c5c). HYPOTHESIS: two longs at +0xc and +0x10, read from the copy 0x0056d91b inlines.
	class tDetailTime : public nDataStore::tStreamable
	{
	public:
		tDetailTime();
		tDetailTime( long field0C, long field10 );
		virtual ~tDetailTime();

		virtual	void StreamOut( nDataStore::tOutput& output ) const;
		virtual	void StreamIn( nDataStore::tInput& input );

		// HYPOTHESIS: an equality and an ordering test on two detail times.
		char fn_0054695e( const tDetailTime& other ) const;
		bool fn_00546986( const tDetailTime& other ) const;

		long fField0C;
		long fField10;
	};

	// bodies at 0x005469a4, 0x00546b40 and 0x00546a0c
	tNewsStory();
	tNewsStory( const tNewsStory& other );
	// HYPOTHESIS: the parameter names, from the columns the three bytes are written to.
	tNewsStory( const std::string& text, int8s category, int8s urgency, int8s persistence, unsigned int color );
	tNewsStory( const tIdiom& idiom, int8s category, int8s urgency, int8s persistence, unsigned int color );
// MATCH-ONLY: the original's destructor (0x00546a0c) is the implicit one; its own unit leaves
// the declaration out so that the compiler makes it.
#if !defined( TNEWSSTORY_IMPLICIT_DESTRUCTOR )
	virtual ~tNewsStory();
#endif

	virtual	void StreamOut( nDataStore::tOutput& output ) const;
	virtual	void StreamIn( nDataStore::tInput& input );

	virtual void SQLFillInsertStream( std::stringstream* SQL, bool lastOne = false );
	virtual void SQLFillUpdateStream( std::stringstream* SQL, bool lastOne = false );
	virtual const char* SQLTableName() const;
	virtual const char* SQLFieldNames() const;

	// HYPOTHESIS: a non-virtual accessor that returns a tID; 0x0056d874 queries on it.
	const nDatabase::tID& fn_00572b2b() const;
	// HYPOTHESIS: a non-virtual accessor that returns the story's time; 0x0056d91b queries on it.
	tDetailTime fn_0054745f() const;
	// HYPOTHESIS: two bytes that 0x005de1b8 and 0x005de222 sort stories by, and the text
	// 0x005de0cf compares for an ASCII flag.
	char fn_00547448() const;
	char fn_0054744c() const;
	class fn_0040651e_type* fn_00547450( int ascii ) const;
	// HYPOTHESIS: a member of this class, from its place among the class's functions and the two
	// words it writes, which are those of fDetailTime (+0x74 and +0x78).
	void fn_0054715e( long field0C, long field10 );
	// HYPOTHESIS: sets the story's time from the clock and the performance counter.
	void fn_0054710c();
	// HYPOTHESIS: a member of this class, since it reads the category (+0x4a) and the urgency (+0x49);
	// it returns the color the settings give for the pair, as RGB packs it.
	unsigned long fn_0054716f() const;

	// HYPOTHESIS: the record is 0x80 bytes (0x0056ffe3 steps back one element by 0x80). This
	// byte and the next two are written as the columns PersistenceLevel, UrgencyLevel and Category.
	int8s fField48;
	// HYPOTHESIS: the two bytes 0x00547448 and 0x0054744c return.
	int8s fField49;
	int8s fField4a;
	// The text 0x00547450 selects a language from (it calls tIdiom's selector on +0x4c).
	tIdiom fIdiom;
	// HYPOTHESIS: the story's time, an embedded detail time at +0x68 (0x0054745f copies it out).
	tDetailTime fDetailTime;
	// HYPOTHESIS: the column Color; 0x00546c77 reads four bytes. The SQL functions write it through
	// 0x0053f34e, not the signed long's 0x0041a2f0, so it is taken as unsigned; int or long is open.
	unsigned int fField7c;
};

// HYPOTHESIS: the text type returned by tNewsStory::fn_00547450; 0x0040651e compares two.
class fn_0040651e_type
{
public:
	int fn_0040651e( fn_0040651e_type* other );
};

#endif
