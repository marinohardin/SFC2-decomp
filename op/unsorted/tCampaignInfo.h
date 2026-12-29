//	tCampaignInfo.h: tCampaignInfo and the member types its assignment uses.
// Evidence:  class (RTTI; original file unknown)

#ifndef tCampaignInfo_h
#define tCampaignInfo_h 1

#include <iosfwd>
#include <memory>
#include <string>
#include <vector>
#include "Common/Database/DatabaseObject.h"
#include "unsorted/fn_00571b81_vector.h"
#include "unsorted/fn_005717f7_vector.h"
#include "unsorted/tCurrentTime.h"

// MATCH-ONLY: left out of fn_005D6000.cpp, where the two declarations swap two register loads in
// 0x005d6617.
#ifndef TCAMPAIGNINFO_NO_VECTOR_HELPERS
// Defined in unsorted/tHelpSettings_00604EFD.cpp.
template<>
std::vector<long> &std::vector<long>::operator=(const std::vector<long> &_X);

// MATCH-ONLY: the linker folded this destructor with the one claimed on fn_005717f7_vector
// (0x00571a7a); tCampaignInfo's destructor calls it under that name.
template<> inline std::vector<long>::~vector()
{
	( (fn_005717f7_vector*)this )->fn_005717f7_vector::~fn_005717f7_vector();
}
#endif

// HYPOTHESIS: a database class. The size (0x168) comes from the stack layout in 0x0046062e,
// the destructor is at 0x0042ceae, and the members are placed by the assignment at 0x00460736;
// their names are not known. 0x0056c414 reads the starting date index at +0xb8 and the clock at
// +0x108, a tCurrentTime (its assignment is 0x0045be62); 0x0056e124 streams the object from +8.
class tCampaignInfo : public nDatabase::tDatabaseObject
{
public:
    tCampaignInfo();
    // HYPOTHESIS: constructed from a stream at 0x005486ff; 0x0042cd23 builds one from the
    // campaign file.
    tCampaignInfo(std::istream &in);
    // HYPOTHESIS: 0x00461528 copies a campaign info through the base's copy constructor
    // (0x006fa6d0) and then each text member.
    tCampaignInfo(const tCampaignInfo &other);
    // No destructor is declared: 0x0042ceae stores no vftable, as only the implicit one does. It
    // and the deleting destructor 0x004617f1 are claimed by symbol in the units that hold their
    // addresses.
    // Overrides, as the SDK's tDatabaseObject declares them; the executable's vtables hold
    // tCampaignInfo's own code at: tStreamable's StreamOut 0x00548cf8 and StreamIn 0x00548e75
    // (slot 0 of that vtable, 0x00461927, is the destructor's thunk), and the allocated-class
    // vtable's SQLFillInsertStream 0x005492dc, SQLFillUpdateStream 0x005497c3, SQLTableName
    // 0x00549d84 and SQLFieldNames 0x00549d8a.
    virtual void StreamOut(nDataStore::tOutput &output) const;
    virtual void StreamIn(nDataStore::tInput &input);
    virtual void SQLFillInsertStream(std::stringstream *SQL, bool lastOne = false);
    virtual void SQLFillUpdateStream(std::stringstream *SQL, bool lastOne = false);
    virtual const char *SQLTableName() const;
    virtual const char *SQLFieldNames() const;
    tCampaignInfo &operator=(const tCampaignInfo &other);
    // HYPOTHESIS: 0x0054a8d4 lies in tCampaignInfo's own code and returns a text member.
    const std::string &fn_0054a8d4();
    // HYPOTHESIS: 0x005db524 fills a campaign info from a server's keys: it calls these, which lie
    // beside tCampaignInfo's own code, on one with a text each.
    void fn_00549e03(const std::string &text);
    void fn_00549e1a(const std::string &text);
    void fn_00549f3a(const std::string &text);
    void fn_00549f51(const std::string &text);
    void fn_0054a04e(const std::string &text);
    // HYPOTHESIS: 0x0054a075 compares two objects through tCampaignInfo's getters; 0x0054a8cf is
    // one of them, a jump to the shared getter 0x00543514. 0x0054a27f orders two the same way.
    bool fn_0054a075(tCampaignInfo &other);
    bool fn_0054a27f(tCampaignInfo &other);
    int fn_0054a8cf();

    std::string m_48;
    std::string m_58;
    std::string m_68;
    std::string m_78;
    std::string m_88;
    std::vector<std::string> m_98;
    // HYPOTHESIS: the element type. The constructor (0x005484bd) builds a vector here; its
    // assignment (0x00604f1d) is not the one of a vector of int (0x0042ae1b).
    std::vector<long> m_a8;
    long m_b8;
    long m_bc;
    long m_c0;
    std::string m_c4;
    std::string m_d4;
    std::string m_e4;
    long m_f4;
    std::string m_f8;
    tCurrentTime m_108;
    long m_138;
    long m_13c;
    long m_140;
    long m_144;
    std::string m_148;
    std::string m_158;
};

// The size comes from the stack layout in 0x0046062e (see above); the members end with the
// string at 0x158.
typedef char tCampaignInfo_size_is_0x168[sizeof(tCampaignInfo) == 0x168 ? 1 : -1];

#endif
