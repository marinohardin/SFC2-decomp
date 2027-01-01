//	c_00684c00.h: the object 0x00684c00 builds.
// Evidence:  class (two of it side by side in tTextEdit, at +0x150 and +0x180; original file unknown)

#ifndef c_00684c00_h
#define c_00684c00_h 1

class tVisStateObject;
class tStream;
struct tRect;

// HYPOTHESIS: one of the object's twelve words; bit 29 is set by the constructor, and 0x00684cf0
// takes the other object's word where it is set.
struct c_00684c00_Element
{
	unsigned int field_00_0 : 29;
	unsigned int field_00_29 : 1;

#ifdef c_00684c00_from_words	// MATCH-ONLY: only the initializer at 0x006867c0 builds one from a word
	c_00684c00_Element() {}
	c_00684c00_Element( unsigned int word ) { *(unsigned int*)this = word; }
#endif
	bool fn_IsSet() const { return field_00_29; }	// HYPOTHESIS: an inline test; name unknown
};

// HYPOTHESIS: a 0x30-byte member of tTextButtonAsset, tTextEditAsset, tTextButton and tTextEdit;
// tTextEdit's constructor (0x00697160) builds two of them side by side, and its unwind states
// show no destructor.
class c_00684c00
{
public:
	c_00684c00();	// 0x00684c00
#ifdef c_00684c00_from_words	// MATCH-ONLY: only the initializer at 0x006867c0 expands it
	// HYPOTHESIS: a constructor from a table of words, expanded into the initializer of 0x00c69308.
	c_00684c00( const unsigned int *words )
	{
		for ( int i = 0; i < 4; i++ )
			for ( int j = 0; j < 3; j++ )
				field_00[ i ][ j ] = *words++;
	}
#endif
#ifdef c_00684c00_destructor	// MATCH-ONLY: only the asset factory's unwind states call one
	~c_00684c00();
#endif
	// HYPOTHESIS: the stream reader and writer, by their callers (0x00679f20 and 0x00679e10,
	// tTextEditAsset's 0x006983d0 and 0x00698300), which go on with the stream they return.
	tStream& fn_00684c30( tStream& s );
	tStream& fn_00684c90( tStream& s );
	// HYPOTHESIS: takes the global object handed to it when an asset is loaded (0x00686b50,
	// 0x00697230).
	void fn_00684cf0( const c_00684c00& x );
	// Draws the object's frame inside the area (0x006867f0); it reads the state flags at +0x68.
	void fn_00684d30( tVisStateObject *object, const tRect *area );

	c_00684c00_Element field_00[ 4 ][ 3 ];	// HYPOTHESIS: the two dimensions, from the nested loops
};

typedef char c_00684c00_size_is_0x30[ sizeof( c_00684c00 ) == 0x30 ? 1 : -1 ];

#endif	// c_00684c00_h
