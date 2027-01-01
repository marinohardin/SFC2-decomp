#include "Switch/AsyncProcedure.h"
#include "unsorted/tPoliticalTensionMatrix.h"
#include "Switch/Switch.h"
#include "unsorted/c_00546027.h"
#include "unsorted/nSwitch__tRequestWithResponse.h"

#include "unsorted/nStoredProcedureArguments__tTakeCensusRequest.h"
#include "Common/Thread/ThreadPool.h"
// MATCH-ONLY: tAsyncProcedure::fn_00719490 is folded with tThreadPool::GetThreadCount (0x00719490), the
// name the SDK library gives the address; the casts below reach the body under it.
#line 8
// The class is in unsorted/nStoredProcedureArguments__tTakeCensusRequest.h; empty lines keep the line numbers.















#include "unsorted/nStoredProcedureArguments__tMoveAIRequest.h"
// The class is in unsorted/nStoredProcedureArguments__tMoveAIRequest.h; empty lines keep the line numbers.









#include "unsorted/nAsyncMapProcedures__tTurnBreak.h"
// The class is in unsorted/nAsyncMapProcedures__tTurnBreak.h; empty lines keep the line numbers.
#line 42 "nAsyncMapProcedures__tTurnBreak.cpp"
// The vector's destructor is out of line (0x0045275f, in unsorted/fn_0045275F.cpp).
template<> std::vector< tPoliticalTensionMatrix::tPoliticalTensionVector >::~vector();
// So is the copy constructor (0x00572ac3), which the matrix's implicit one calls.
#include "unsorted/fn_00572ac3_vector.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Meta/Servers/Economy/AsyncEconomyProcedures/tEconomyRelayS.h"
#include "Meta/Servers/Map/MapCtlrS.h"
#include "unsorted/fn_0046180d_Vector.h"
#include "unsorted/fn_005717f7_vector.h"
#include "unsorted/fn_00571b81_vector.h"
#include "unsorted/fn_005b776b_owner.h"
#include "unsorted/fn_005c478f_Holder.h"
#include "unsorted/nStoredProcedureArguments__tGetPoliticalTensionMatrixRequest.h"
#include "unsorted/nStoredProcedureArguments__tUpdatePoliticalTensionMatrixRequest__tUpdatePoliticalTensionMatrixResponse.h"
#include "unsorted/tHexPoint.h"
#include "unsorted/tMetaClientMapPanel.h"	// tMetaClientMapQueue, whose name 0x0058c2e1 has

// The copy unsorted/fn_00402000.cpp defines (0x00402d42).
template<> std::vector<std::string>::~vector();

// MATCH-ONLY: calls the string vector's copy constructor by the name its body is claimed under.
template<> inline std::vector<std::string>::vector( const std::vector<std::string>& _X )
{
    ( (fn_0046180d_Vector*)this )->fn_0046180d_Vector::fn_0046180d_Vector( (const fn_0046180d_Vector&)_X );
}

// MATCH-ONLY: the library vector's copy constructor, claimed under the other type's name (0x00571b81).
inline fn_005717f7_vector::fn_005717f7_vector( const fn_00571b81_vector& x )
{
    ( (fn_00571b81_vector*)this )->fn_00571b81_vector::fn_00571b81_vector( x );
}

// FUNCTION: STARFLEETOP 0x005b446b
// FUNCTION: STARFLEETOP 0x005b4487
nAsyncMapProcedures::tTurnBreak::~tTurnBreak()
{
}

namespace nAsyncMapProcedures {

// The callback for message 1, the turn announcement: keeps it, gives the relay its turn and asks
// for the political tension matrix.
// MATCH-ONLY: the casts reach the announcement's clock (0x0055e60f), its turn (0x0055f269), the
// relay's 0x005a2b23 and the procedure's address (0x00719490) by the names the symbol table has.
// FUNCTION: STARFLEETOP 0x005b4520
void nAsyncMapProcedures::tTurnBreak::fn_005b4520( const nDataStore::tBuffer* buffer )
{
    nDataStore::tInput input( buffer );
    input >> field_b4_object;

    ( (tEconomyRelayS*)field_44 )->fn_005a2b23( ( (tHexPoint*)( (c_00427db2*)&field_b4_object )->fn_0055e60f() )->fn_0055f269() );

    fn_00719050();

    nStoredProcedureArguments::tGetPoliticalTensionMatrixRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 2 ) );
    field_1c->fn_00714020( field_4c.Get(), 0x14, &request );
}

// The callback for message 2, the political tension matrix: keeps it, lowers its tensions
// (0x005b46d2) and sends it back as an update.
// MATCH-ONLY: the casts reach the response's matrix (+0x10, 0x0058c2e1) and the procedure's
// address (0x00719490) by the names the symbol table has.
// FUNCTION: STARFLEETOP 0x005b45d6
void nAsyncMapProcedures::tTurnBreak::fn_005b45d6( const nDataStore::tBuffer* buffer )
{
    nStoredProcedureArguments::tGetPoliticalTensionMatrixRequest::tGetPoliticalTensionMatrixResponse response;
    nDataStore::tInput input( buffer );
    input >> response;

    field_50 = (const tPoliticalTensionMatrix&)( (tMetaClientMapQueue&)response ).fn_0058c2e1();
    fn_005b46d2();

    fn_00719050();

    nStoredProcedureArguments::tUpdatePoliticalTensionMatrixRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 3 ), field_50 );
    field_1c->fn_00714020( field_4c.Get(), 0x15, &request );
}

// FUNCTION: STARFLEETOP 0x005b46d2
void nAsyncMapProcedures::tTurnBreak::fn_005b46d2()
{
    typedef tPoliticalTensionMatrix::tPoliticalTensionVector tVector;
    typedef tVector::tPoliticalTension tTension;
    std::vector<tVector>& vectors = field_50.field_0x48;

    for (std::vector<tVector>::iterator row = vectors.begin(); row != vectors.end(); ++row) {
        const int adjustment = fn_005b4775(row->field_0xc);

        for (std::vector<tTension>::iterator entry = row->field_0x10.begin();
             entry != row->field_0x10.end(); ++entry) {
            entry->field_0x10 -= adjustment;
            if (static_cast<int>(entry->field_0x10) < 0)
                entry->field_0x10 = 0;
        }
    }

    for (row = vectors.begin(); row != vectors.end(); ++row) {
        int maximum = 0;
        for (std::vector<tTension>::iterator entry = row->field_0x10.begin();
             entry != row->field_0x10.end(); ++entry) {
            // The slot is declared int32u; the original compares it signed.
            if (static_cast<int>(entry->field_0x10) > maximum)
                maximum = static_cast<int>(entry->field_0x10);
        }
        // HYPOTHESIS: 0.0 models the x87 comparison against a double.
        for (entry = row->field_0x10.begin();
             entry != row->field_0x10.end(); ++entry) {
            const float ratio = maximum > 0.0
                ? static_cast<float>(static_cast<int>(entry->field_0x10)) / maximum : 0.0f;
            *reinterpret_cast<float*>(&entry->field_0x14) = ratio; // HYPOTHESIS: fstp writes a float into the slot declared int32u.
        }
    }
}

// Looks up an empire's number by the names in the map settings and returns the value listed at the
// same place, or 10 when no name has that number.
// HYPOTHESIS: field_b0 is the map controller, which 0x005baa25 is claimed on; what the values mean
// is not recovered.
// MATCH-ONLY: the casts reach the settings (0x005b776b) and their two lists (0x005c4852,
// 0x005c486f) by the names those functions are claimed under.
// FUNCTION: STARFLEETOP 0x005b4775
int nAsyncMapProcedures::tTurnBreak::fn_005b4775( int32u param_1 )
{
    std::vector<std::string> names( *(const std::vector<std::string>*)( (fn_005c478f_Holder*)( (fn_005b776b_owner*)field_b0 )->fn_005b776b() )->FUN_005c4852() );
    fn_005717f7_vector values( *(const fn_00571b81_vector*)( (fn_005c478f_Holder*)( (fn_005b776b_owner*)field_b0 )->fn_005b776b() )->FUN_005c486f() );

    int index = 0;
    bool found = false;
    for (std::vector<std::string>::iterator name = names.begin(); name != names.end(); ++name) {
        if (param_1 == ( (tMapCtlrS*)field_b0 )->fn_005baa25(*name)) {
            found = true;
            break;
        }
        ++index;
    }

    int result = 10;
    if (found)
        result = (int)values.m_first[index];
    return result;
}

// The callback for message 3, the answer to the update: hands the matrix to the map controller when
// the response carries no error, and goes on to the census.
// MATCH-ONLY: the cast reaches the response's result (0x006fd600) by the name the symbol table has.
// FUNCTION: STARFLEETOP 0x005b4830
void nAsyncMapProcedures::tTurnBreak::fn_005b4830( const nDataStore::tBuffer* buffer )
{
    nStoredProcedureArguments::tUpdatePoliticalTensionMatrixRequest::tUpdatePoliticalTensionMatrixResponse response;
    nDataStore::tInput input( buffer );
    input >> response;

    if( !( (nException::tBaseException&)response ).tBaseException::GetFile() )
        ( (tMapCtlrS*)field_b0 )->fn_005b9f12( (unsigned long)&field_50 );

    fn_005b48c5();
}

// FUNCTION: STARFLEETOP 0x005b48c5
void nAsyncMapProcedures::tTurnBreak::fn_005b48c5()
{
    fn_00719050();

    // 0x00719490 takes no arguments. Both requests pass the result of
    // 0x00719580 after the reply address.
    nStoredProcedureArguments::tTakeCensusRequest request((nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580(4), -1, -1);
    field_1c->fn_00714020(field_4c.Get(), 0xf, &request);
}

// FUNCTION: STARFLEETOP 0x005b4932
void nAsyncMapProcedures::tTurnBreak::fn_005b4932( const nDataStore::tBuffer* buffer )
{
    fn_005b493a();
}

// FUNCTION: STARFLEETOP 0x005b493a
void nAsyncMapProcedures::tTurnBreak::fn_005b493a()
{
    fn_00719050();


    nStoredProcedureArguments::tMoveAIRequest request((nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580(5));
    field_1c->fn_00714020(field_4c.Get(), 0x10, &request);
}

// FUNCTION: STARFLEETOP 0x005b49a3
void nAsyncMapProcedures::tTurnBreak::fn_005b49a3( const nDataStore::tBuffer* buffer )
{
    fn_005b49ab();
}

// FUNCTION: STARFLEETOP 0x005b49ab
void nAsyncMapProcedures::tTurnBreak::fn_005b49ab()
{
    fn_00719050();

    // HYPOTHESIS: 0x0055e60f is a folded accessor, known in the symbol table under another class.
    if (field_b0->fn_005bbbcb(reinterpret_cast<c_00427db2*>(field_b4)->fn_0055e60f()))
        field_1c->fn_00714000(field_4c.Get(), 0x1c, NULL);
}

}

#include "unsorted/fn_0054f4d9_owner.h"

// MATCH-ONLY: the cast names the class 0x0054f4d9 is claimed on.
// FUNCTION: STARFLEETOP 0x005b49df
void nAsyncMapProcedures::tTurnBreak::vfunction5()
{
    ( (fn_0054f4d9_owner*)&field_b4_object )->fn_0054f4d9();
}
