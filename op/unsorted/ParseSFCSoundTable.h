#if !defined( ParseSFCSoundTable_h )
#define ParseSFCSoundTable_h

// HYPOTHESIS: size 0x1c, from the first member of ParseSFCSoundTable the destructor frees. The
// vtable (0x007aaf4c) is not fully declared: only the slots ParseSFCSoundTable's declaration
// needs are here, and which of them the base introduces is a guess apart from slots 3 to 9,
// which ParseSFCSoundTable inherits.
class ParseTabData
{
public:
	ParseTabData();
	~ParseTabData();

	// HYPOTHESIS: parses the named table
	virtual void vfunction1( const char *param_1 );
	virtual char vfunction2( const char *param_1 );
	// HYPOTHESIS: takes a key and the kind of its value; ParseSFCSoundTable's constructor
	// (0x0050e577) calls it once per key
	virtual void vfunction3( long param_1, long param_2 );
	virtual void vfunction4( char param_1 );
	virtual void vfunction5( char param_1 );
	virtual void vfunction6( char param_1 );
	virtual void vfunction7();
	virtual void vfunction8();
	virtual void vfunction9();
	// HYPOTHESIS: takes the key, a byte it clears for a new row, and three more values; answers a
	// row (0x0050ea68 passes it on to fn_0050e6b2)
	virtual char *vfunction10( const char *param_1, char *param_2, long param_3, long param_4, long param_5 );

	// HYPOTHESIS: the first row of the parsed table (0x0050e7f1); next row at +0x4 of a row,
	// next node of the same row at +0x8, key at +0x10, value at +0x14
	char *field_0004;
	char pad_0008[0x8];
	// HYPOTHESIS: two flags ParseSFCSoundTable's constructor sets
	char field_0010;
	char field_0011;
	// 0x0050df70 stores the third byte flag at +0x12.
	char field_0012;
	char pad_0013[0x9];
};

// HYPOTHESIS: size 0x3c, from its place in tSndMgr_Miles (+0x1f24 up to the next member at
// +0x1f60); most fields are not known yet. The vtable (0x007aaf98) has 21 slots. Only the
// slots tSndMgr_Miles calls carry parameters.
class ParseSFCSoundTable : public ParseTabData
{
public:
	ParseSFCSoundTable();
	~ParseSFCSoundTable();

	virtual void vfunction1( const char *param_1 );
	virtual char vfunction2( const char *param_1 );
	virtual char *vfunction10( const char *param_1, char *param_2, long param_3, long param_4, long param_5 );

	// HYPOTHESIS: slots 11 to 19 take a sound id; tSndMgr_Miles::vfunction29 (0x0050f2fc) reads
	// from them the file name, a looping flag, a priority, two ranges and a group with its limit.
	virtual const char *vfunction11( long param_1 );
	virtual long vfunction12( long param_1 );
	virtual char vfunction13( long param_1 );
	virtual long vfunction14( long param_1 );
	virtual long vfunction15( long param_1 );
	virtual char vfunction16( long param_1, unsigned long *param_2, unsigned long *param_3 );
	virtual char vfunction17( long param_1, unsigned long *param_2, unsigned long *param_3 );
	virtual long vfunction18( long param_1 );
	virtual unsigned long vfunction19( long param_1, char *param_2 );
	// HYPOTHESIS: takes a 1-based chain number of field_0024; answers the value under key 5
	virtual long vfunction20( unsigned long param_1 );
	// HYPOTHESIS: takes the two zip directories of tSndMgr_Miles (sounds, voice)
	virtual void vfunction21( void *param_1, void *param_2 );

	// HYPOTHESIS: a member of this class (0x0050e7f1 calls it with its own this); takes the value
	// under key 13 of a row (0x0050e7f1) or the chain count field_002c (0x0050ea68), and the row.
	// The return type is not known.
	void fn_0050e6b2( long param_1, char *param_2 );

	// HYPOTHESIS: a member of this class; it lies among its functions and reads +0x1c and +0x20.
	// Returns the node of chain param_1 whose key is param_2.
	char *fn_0050e84e( unsigned long param_1, long param_2 );

	// HYPOTHESIS: two blocks the destructor frees. The first holds field_0020 chain heads
	// (0x0050e84e); the node type is not known (next node at +0x8, key at +0x10).
	char *field_001c;
	unsigned long field_0020;
	char *field_0024;
	unsigned long field_0028;
	// HYPOTHESIS: the number of chain heads in field_0024 (0x0050ea3b); nodes as in field_001c.
	unsigned long field_002c;
	char field_0030;
	char pad_0031[0x3];
	// HYPOTHESIS: the two zip directories vfunction21 (0x0050eafb) stores
	void *field_0034;
	void *field_0038;
};

#endif
