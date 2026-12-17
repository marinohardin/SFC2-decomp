//	nStoredProcedureArguments__tRequestChangeHexAttribute__tPlayLoad.h
//
//	Names from the exe's RTTI: the request (.?AVtRequestChangeHexAttribute@nStoredProcedureArguments@@,
//	vftable 0x007b11c4, constructors 0x0054eb26 and 0x0054eb87, destructor 0x0054ec20) and its
//	nested tPlayLoad (vftable 0x007b11d4, constructors 0x0054ecce, 0x0054ed22 and 0x0054ed45,
//	destructor 0x0054ed70). Both have nDataStore::tStreamable as their only base and three
//	vftable slots. The request is declared nowhere else, so it is declared here with its
//	nested class.
//
#if !defined( nStoredProcedureArguments__tRequestChangeHexAttribute__tPlayLoad_h )
#define nStoredProcedureArguments__tRequestChangeHexAttribute__tPlayLoad_h

#include "Common/DataStore/Streamable.h"
#include "unsorted/tHexPoint.h"

namespace nStoredProcedureArguments { class tRequestChangeHexAttribute; }

// Defined by its qualified name, so the nested class reads under its full name too.
class nStoredProcedureArguments::tRequestChangeHexAttribute : public nDataStore::tStreamable
	{
	public:
		class tPlayLoad : public nDataStore::tStreamable
		{
		public:
			// HYPOTHESIS: one of the three constructors takes no argument; the others'
			// arguments are not recovered.
			tPlayLoad();
			tPlayLoad( long a, long b, long c );
			virtual ~tPlayLoad();

			// Slots 1 and 2 (0x00529b18, 0x00529b3b) are bodies the exe shares with other
			// classes: three dwords at +0xc, +0x10 and +0x14 through operator<<( int32u )
			// (0x00535919), read back with operator>>( long& ) (0x00535998).
			virtual	void StreamOut( nDataStore::tOutput& output ) const;
			virtual	void StreamIn( nDataStore::tInput& input );

		protected:
			// HYPOTHESIS: signedness and meaning.
			long field_0c;
			long field_10;
			long field_14;
		};

		tRequestChangeHexAttribute();
		// HYPOTHESIS: the two longs' meaning; 0x0054eb87 copies the play load and the hex.
		tRequestChangeHexAttribute( long a, long b, const tPlayLoad& playLoad, const tHexPoint& hex );
		virtual ~tRequestChangeHexAttribute();

		// 0x0054ec6a: the dwords at +0xc and +0x10 through operator<<( int32u ), then the
		// streamables at +0x14 and +0x2c through the tStreamable operator; 0x0054ec9b reads
		// them back. Neither calls a base.
		virtual	void StreamOut( nDataStore::tOutput& output ) const;
		virtual	void StreamIn( nDataStore::tInput& input );

		// 0x0054ecce: returns a copy of the play load at +0x14 through the hidden return
		// pointer; the copy is the implicit copy constructor, inlined.
		tPlayLoad fn_0054ecce() const;

		// 0x0054ed07: the same for the hex point at +0x2c, through tHexPoint's copy
		// constructor (0x005b6973).
		// HYPOTHESIS: a member of the request, from its use of +0x2c.
		tHexPoint fn_0054ed07() const;

	protected:
		long field_0c;
		long field_10;
		// HYPOTHESIS: the play load, 0x18 bytes, exactly the space up to +0x2c.
		tPlayLoad field_14;
		// HYPOTHESIS: the type and so the class's size; a hex attribute change names a hex.
		tHexPoint field_2c;
	};

typedef char nStoredProcedureArguments_tRequestChangeHexAttribute_tPlayLoad_size_is_0x18[ sizeof( nStoredProcedureArguments::tRequestChangeHexAttribute::tPlayLoad ) == 0x18 ? 1 : -1 ];
// HYPOTHESIS: the size, from the type of the member at +0x2c.
typedef char nStoredProcedureArguments_tRequestChangeHexAttribute_size_is_0x40[ sizeof( nStoredProcedureArguments::tRequestChangeHexAttribute ) == 0x40 ? 1 : -1 ];

#endif
