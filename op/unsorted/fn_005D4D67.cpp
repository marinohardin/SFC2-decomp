#include <string>

// HYPOTHESIS: the class of 0x005d4ecf is not known; only the string at +0x48 is shown.
class fn_005d4ecf_Object
{
public:
	bool fn_005d4ecf(const std::string& name) const;

	char m_00[0x48];
	std::string m_48;
};

// FUNCTION: STARFLEETOP 0x005d4ecf
bool fn_005d4ecf_Object::fn_005d4ecf(const std::string& name) const
{
	return m_48.compare(name) == 0;
}
