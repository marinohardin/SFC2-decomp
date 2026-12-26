//	fn_005f745f_object.h: the queues behind one lock, and the values they hold; shared with fn_005F745F.cpp.
// Evidence:  calls (original name and file unknown)

#ifndef fn_005f745f_object_h
#define fn_005f745f_object_h 1

#include <string>
#include "Common/Thread/Optex.h"
#include "unsorted/fn_0055fe12_value.h"

// HYPOTHESIS: the object at +0x04 of fn_005f745f_object; 0x005f77c6 takes one argument whose
// type is not known.
// HYPOTHESIS: the queued entry: 0x18 bytes on the stack, its copy constructor is 0x005f7526
// and its destructor inlines to the string's _Tidy (0x005da20a); +0x10 and +0x14 are not known.
struct fn_005f74a6_entry
{
	fn_005f74a6_entry( const fn_005f74a6_entry& other );
	fn_005f74a6_entry( const std::string& value, int a, int b );

	std::string field_00;
	int field_10;
	int field_14;
};

// HYPOTHESIS: a queue of entries: 0x005f77a7 reads the last entry, 0x005f7897 destroys and drops it.
class fn_005f77c6_object
{
public:
	// MATCH-ONLY: the library container's default constructor, inline.
	explicit fn_005f77c6_object( const std::allocator<fn_005f74a6_entry>& al = std::allocator<fn_005f74a6_entry>() )
		: field_00( al ), field_04( 0 ), field_08( 0 ), field_0c( 0 ), field_10( 0 ) {}
	void FUN_005f77c6( const fn_005f74a6_entry& value );
	fn_005f74a6_entry& FUN_005f77a7();
	void FUN_005f7897();
	~fn_005f77c6_object();
	// HYPOTHESIS: frees the block map; the original calls 0x005d97c1, a body shared with the
	// queue in unsorted/fn_005D913F.cpp, whose class is declared only in that unit.
	void FUN_005d97c1();
	void FUN_005f7afe( unsigned int count ); // HYPOTHESIS: grows the block map
	// HYPOTHESIS: reports a length error (the analysis names it for length_error)
	void FUN_005f7f20();

	std::allocator<fn_005f74a6_entry> field_00;
	fn_005f74a6_entry** field_04; // HYPOTHESIS: the map of blocks of 170 entries
	unsigned int field_08; // HYPOTHESIS: the map size
	unsigned int field_0c; // HYPOTHESIS: the index of the first entry
	unsigned int field_10; // HYPOTHESIS: the entry count; 0x005f76d5 tests it
};

// HYPOTHESIS: the object at +0x18 of fn_005f745f_object, a queue of strings; 0x005f7961 takes
// one argument whose type is not known, 0x005f7902 drops the front.
class fn_005f7961_object
{
public:
	// MATCH-ONLY: the library container's default constructor, inline.
	explicit fn_005f7961_object( const std::allocator<fn_0055fe12_value>& al = std::allocator<fn_0055fe12_value>() )
		: field_00( al ), field_04( 0 ), field_08( 0 ), field_0c( 0 ), field_10( 0 ) {}
	void FUN_005f7961( const fn_0055fe12_value& value );
	void FUN_005f7902();
	void FUN_005f7c9d( unsigned int count ); // HYPOTHESIS: grows the block map
	~fn_005f7961_object();
	void FUN_005f7c4b(); // HYPOTHESIS: destroys and drops the last value
	// HYPOTHESIS: frees the block map; the same shared body as in fn_005f77c6_object.
	void FUN_005d97c1();
	// HYPOTHESIS: reports a length error (the analysis names it for length_error)
	void FUN_005f7f7a();

	std::allocator<fn_0055fe12_value> field_00;
	fn_0055fe12_value** field_04; // HYPOTHESIS: the map of blocks of 204 values
	unsigned int field_08; // HYPOTHESIS: the map size
	unsigned int field_0c; // HYPOTHESIS: the index of the first value
	unsigned int field_10; // HYPOTHESIS: the value count; 0x005f76f8 tests it
};

// HYPOTHESIS: the 4-byte value queued at +0x2c of fn_005f745f_object; 0x005f767d returns it
// through a hidden pointer, so it is not a plain int.
struct fn_005f7a4b_value
{
	fn_005f7a4b_value& operator=( const fn_005f7a4b_value& other );

	int field_00;
};

// HYPOTHESIS: the object at +0x2c of fn_005f745f_object; 0x005f7a6a takes its argument by
// reference, its type is not known; 0x005f7a4b reads the last value, 0x005f7aeb drops one.
class fn_005f7a6a_object
{
public:
	void FUN_005f7a6a( const int& value );
	fn_005f7a4b_value& FUN_005f7a4b();
	void FUN_005f7aeb();
	void FUN_005f7dea( unsigned int count ); // HYPOTHESIS: grows the block map
	// HYPOTHESIS: reports a length error (the analysis names it for length_error)
	void FUN_005f7fd4();

	byte field_00[0x04];
	fn_005f7a4b_value** field_04; // HYPOTHESIS: the map of blocks
	unsigned int field_08; // HYPOTHESIS: the map size
	unsigned int field_0c; // HYPOTHESIS: the index of the first value
	unsigned int field_10; // HYPOTHESIS: the value count; 0x005f771b tests it
};

// HYPOTHESIS: a container guarded by the lock at +0x40; only the members used here are placed.
class fn_005f745f_object
{
public:
	void FUN_005f745f( const fn_005f74a6_entry& value );
	fn_005f74a6_entry FUN_005f74a6();
	void FUN_005f755c( const fn_0055fe12_value& value );
	fn_0055fe12_value FUN_005f75a3();
	void FUN_005f7635( int value );
	fn_005f7a4b_value FUN_005f767d();
	bool FUN_005f76d5();
	bool FUN_005f76f8();
	bool FUN_005f771b();

	byte field_00[0x04];
	fn_005f77c6_object field_04;
	fn_005f7961_object field_18;
	fn_005f7a6a_object field_2c;
	tOptex field_40;
};

#endif	// fn_005f745f_object_h
