//	tSupplyDockInfo.h
// Evidence:  class (RTTI name; original file unknown)

#ifndef tSupplyDockInfo_h
#define tSupplyDockInfo_h 1

#include "Common/DataStore/DataStorePre.h"
#include "Common/DataStore/Streamable.h"

#include <functional>
#include <map>
#include <memory>
#include <string>
#include <vector>

class tShip;

// HYPOTHESIS: each reads one value from the stream and returns the stream; the value types are
// not known yet.
nDataStore::tInput& fn_0053e8db(nDataStore::tInput& input, void* value);
nDataStore::tInput& fn_0055977b(nDataStore::tInput& input, void* value);
nDataStore::tInput& fn_0055a236(nDataStore::tInput& input, void* value);

// HYPOTHESIS: the same four values moved through the stream by the next vtable slot. Slot order
// (destructor, StreamOut, StreamIn) and the symbol table's lead for 0x0053e950 suggest this set
// reads and the set above writes.
nDataStore::tInput& fn_005597df(nDataStore::tInput& input, void* value);
nDataStore::tInput& fn_0055a297(nDataStore::tInput& input, void* value);

// HYPOTHESIS: a 0x14-byte container whose constructor is inlined and ends in an out-of-line
// initializer (0x004857c8). It keeps an allocator and a comparison first and a flag at +0x0c;
// its real name and element type are unknown.
class fn_004857c8_Table
{
	public:
		fn_004857c8_Table(const std::less<int>& compare = std::less<int>(), const std::allocator<int>& al = std::allocator<int>())
			: m_00(al), m_01(compare), m_0c(false)
		{
			fn_004857c8();
		}
		~fn_004857c8_Table();
		void fn_004857c8();
#if defined( SUPPLY_DOCK_INFO_ASSIGN )
		// MATCH-ONLY: assigns as the map it stands for does, through the tree's assignment (0x005f6a3f).
		fn_004857c8_Table& operator=(const fn_004857c8_Table& other)
		{
			*(fn_004859f4_tree*)this = *(const fn_004859f4_tree*)&other;
			return *this;
		}
#endif

	private:
		std::allocator<int> m_00;
		std::less<int> m_01;
		void* m_04;
		void* m_08;
		bool m_0c;
		unsigned int m_10;
};

// HYPOTHESIS: the same shape as fn_004857c8_Table with another initializer (0x00485818).
class fn_00485818_Table
{
	public:
		fn_00485818_Table(const std::less<int>& compare = std::less<int>(), const std::allocator<int>& al = std::allocator<int>())
			: m_00(al), m_01(compare), m_0c(false)
		{
			fn_00485818();
		}
		~fn_00485818_Table();
		void fn_00485818();
#if defined( SUPPLY_DOCK_INFO_ASSIGN )
		// MATCH-ONLY: as above, through the other tree's assignment (0x005f6a7b).
		fn_00485818_Table& operator=(const fn_00485818_Table& other)
		{
			*(fn_00485d7f_tree*)this = *(const fn_00485d7f_tree*)&other;
			return *this;
		}
#endif

	private:
		std::allocator<int> m_00;
		std::less<int> m_01;
		void* m_04;
		void* m_08;
		bool m_0c;
		unsigned int m_10;
};

// MATCH-ONLY: the destructors the original calls out of line.
typedef std::map<std::string, double>::_Imp fn_00558d27_doubleTree;
typedef std::map<std::string, float>::_Imp fn_00558d27_floatTree;
template<> fn_00558d27_doubleTree::~_Tree();
template<> fn_00558d27_floatTree::~_Tree();
template<> std::vector<tShip>::~vector();

// HYPOTHESIS: the three containers are std::map<std::string, double> twice and
// std::map<std::string, float>, from the tree destructors their destruction calls.
inline fn_004857c8_Table::~fn_004857c8_Table()
{
	((fn_00558d27_doubleTree*)this)->~_Tree();
}

inline fn_00485818_Table::~fn_00485818_Table()
{
	((fn_00558d27_floatTree*)this)->~_Tree();
}

// HYPOTHESIS: 0x58 bytes, from the allocation in tSFCPlayer's constructor.
// No destructor is declared: the original's (0x00558d27) is the compiler's implicit one.
class tSupplyDockInfo : public nDataStore::tStreamable
{
	public:
		tSupplyDockInfo();
		// HYPOTHESIS: vtable slots 1 and 2 of the base; the bodies in this unit are still declared
		// under their address names below.
		virtual void StreamOut(nDataStore::tOutput& output) const;
		virtual void StreamIn(nDataStore::tInput& input);
		void fn_005916f8(nDataStore::tInput& input);
		void fn_0059172e(nDataStore::tInput& input);

	private:
		std::vector<tShip> m_0c;
		fn_004857c8_Table m_1c;
		fn_004857c8_Table m_30;
		fn_00485818_Table m_44;
};

#endif // tSupplyDockInfo_h
