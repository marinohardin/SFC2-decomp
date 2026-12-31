//	GenericFile.h: the generic file's items, sections and entries.
//	The names and signatures are the SDK library's symbols (??1tGFItem@@UAE@XZ at 0x006fffd0,
//	??0tGFSection@@QAE@XZ at 0x007007d0, ??0tGFEntry@@... at 0x006ffea0, and the methods the
//	sdklib tables match). The slot order is the exe's vtables: tGFItem 0x007bb404 (11 slots),
//	tGFEntry 0x007bb3d0 (12), tGFSection 0x007bb434 (21). VC6 places overloaded virtuals
//	together in reverse order of declaration, so GetNext() and GetFirst() are declared before
//	their overloads that take a type.

#if !defined( GenericFile_h )
#define GenericFile_h

#pragma once

#include <iosfwd>
#include <string>

class tGFSection;
class tGFEntry;

// Size 0x1c: tGFSection's constructor (0x007007d0) builds the name at +0x4, clears +0x14 and
// +0x18, then its own member at +0x1c; tGFEntry's own members start at +0x1c too.
class tGFItem
{
public:
	// The values: tGFEntry::GetType answers 0 (0x0069f470), tGFSection::GetType 1 (0x004392a0;
	// 0x0069fdd0 is the SDK library's copy). The enumerator names are not known.
	enum eGFItemType
	{
	};

	// HYPOTHESIS: inline; tGFSection's constructor clears these members before its own.
	tGFItem();
	virtual ~tGFItem();																		// slot 0

	virtual tGFItem* FindItem( std::string name, eGFItemType type );						// slot 1
	virtual int GetSerialTextLength( std::string prefix ) = 0;								// slot 2
	virtual std::string GetSerialText( std::string* prefix ) = 0;							// slot 3
	virtual void ReadStream( std::istream* stream ) = 0;									// slot 4
	virtual void WriteStream( std::ostream* stream, std::string prefix ) = 0;				// slot 5
	virtual eGFItemType GetType() = 0;														// slot 6
	// Slot 8, answering field_0018: the game's copy is 0x005b51fd, the SDK library's 0x0066eb10.
	virtual tGFItem* GetNext();
	// Slot 7 (0x006ffe60): walks field_0018 for the next item of the type.
	virtual tGFItem* GetNext( eGFItemType type );
	// Slots 9 and 10 (0x005b5201, 0x005b5209) call slot 7 with 1 and 0.
	virtual tGFSection* GetNextSection();
	virtual tGFEntry* GetNextEntry();

	// The SDK library's 0x006f7410; the game has a copy of GetName at 0x005b6050.
	void Rename( std::string name );
	std::string GetName();

	// HYPOTHESIS: the name (~tGFItem 0x006fffd0 frees it; GetName copies it)
	std::string field_0004;
	// HYPOTHESIS: the section the item is in; only the constructor is seen to store it
	tGFSection* field_0014;
	// The next item (GetNext() answers it)
	tGFItem* field_0018;
};

// Size 0x30: the type at +0x1c (GetEntryType, the game's copy 0x0066eb40) and the value at
// +0x20 (GetEntryValue, the game's copy 0x00548c4f, reads both).
class tGFEntry : public tGFItem
{
public:
	// The enumerator names are the exe's assertion texts (eGFEntryType_String, eGFEntryType_Int,
	// eGFEntryType_Float), the values those the tSettings::GetValue overloads compare with
	// (0x006f7640, 0x006f7730, 0x006f75d0).
	enum eGFEntryType
	{
		eGFEntryType_Int = 0,
		eGFEntryType_Float = 1,
		eGFEntryType_String = 2
	};

	tGFEntry( std::string name, std::string value, eGFEntryType type );
	virtual ~tGFEntry();																	// slot 0

	virtual int GetSerialTextLength( std::string prefix );								// slot 2
	virtual std::string GetSerialText( std::string* prefix );							// slot 3
	// Slot 4 is a body the linker shares with other classes (0x00726ca0).
	virtual void ReadStream( std::istream* stream );									// slot 4
	virtual void WriteStream( std::ostream* stream, std::string prefix );				// slot 5
	virtual eGFItemType GetType();															// slot 6
	virtual eGFEntryType GetEntryType();													// slot 11

	std::string Set( std::string value, std::string type, eGFEntryType entryType );
	std::string Set( std::string value, eGFEntryType entryType );
	std::string GetEntryValue( eGFEntryType* type );
	// The game's copy 0x00548c4f takes both out-arguments (ret 0xc); the SDK library's symbol
	// ?GetEntryValue@tGFEntry@@...PAV23@PAW4eGFEntryType@1@@Z names this overload.
	std::string GetEntryValue( std::string* value, eGFEntryType* type );

	eGFEntryType field_001c;
	// HYPOTHESIS: the value
	std::string field_0020;
};

// Size 0x20: the first item below the section at +0x1c (GetFirst() answers it; the game's
// copy is 0x00754a9b), cleared by the constructor (0x007007d0).
class tGFSection : public tGFItem
{
public:
	tGFSection();
	tGFSection( std::string name );
	virtual ~tGFSection();																	// slot 0

	virtual tGFItem* FindItem( std::string name, eGFItemType type );						// slot 1
	virtual int GetSerialTextLength( std::string prefix );								// slot 2
	virtual std::string GetSerialText( std::string* prefix );							// slot 3
	virtual void ReadStream( std::istream* stream );									// slot 4
	virtual void WriteStream( std::ostream* stream, std::string prefix );				// slot 5
	virtual eGFItemType GetType();															// slot 6
	virtual void Empty();																	// slot 11
	virtual tGFItem* GetFirst();															// slot 13
	virtual tGFItem* GetFirst( eGFItemType type );											// slot 12
	// Slots 14 and 15 (0x005b5211, 0x005b5219) call slot 12 with 0 and 1.
	virtual tGFEntry* GetFirstEntry();
	virtual tGFSection* GetFirstSection();
	virtual int GetEntryCount();															// slot 16
	virtual int GetSectionCount();															// slot 17
	virtual bool DeleteItem( std::string name, eGFItemType type );							// slot 18
	// Slots 19 and 20 (0x005b5221, 0x005b5270) are not named by any symbol. They hand their
	// name to slot 18 with type 0 and type 1.
	virtual bool vfunction20( std::string name );
	virtual bool vfunction21( std::string name );

	tGFSection* FindSection( std::string name );
	tGFEntry* FindEntry( std::string name );
	tGFSection& Copy( tGFSection& other );
	tGFItem* AddItem( tGFItem* item );
	tGFEntry* AddEntry( std::string name, std::string value, tGFEntry::eGFEntryType type );
	tGFEntry* AddEntry( std::string line );
	tGFSection* AddSection( std::string name );
	bool GetEntry( std::string name, std::string* value, tGFEntry::eGFEntryType* type );

protected:
	tGFSection* CreateSubSection( std::string name );
	tGFEntry* CreateEntry( std::string name, std::string value, tGFEntry::eGFEntryType type );

public:
	tGFItem* field_001c;
};

typedef char tGFItem_size_is_0x1c[ sizeof( tGFItem ) == 0x1c ? 1 : -1 ];
typedef char tGFEntry_size_is_0x30[ sizeof( tGFEntry ) == 0x30 ? 1 : -1 ];
typedef char tGFSection_size_is_0x20[ sizeof( tGFSection ) == 0x20 ? 1 : -1 ];

#endif
