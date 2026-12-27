//	fn_005faf63_map.h: the map whose operator[] is 0x005faf63.
// Evidence:  shape (original file unknown)

#ifndef fn_005faf63_map_h
#define fn_005faf63_map_h 1

#include <map>
#include <string>

// HYPOTHESIS: the operator[] of the map from string to int whose tree insert is 0x005fb2cd.
class fn_005faf63_map
{
public:
	typedef std::_Tree<std::string, std::pair<const std::string, int>, std::map<std::string, int>::_Kfn,
		std::less<std::string>, std::allocator<int> > tTree;

	int& fn_005faf63(const std::string& key);

	tTree m_0x00;
};

#endif // fn_005faf63_map_h
