// Unit:      unsorted/fn_0040FA40.cpp
// Functions: 0x0040fa40 to 0x0040fb3f, 2 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include <windows.h>
#include <string.h>
#include <string>
#include "unsorted/fn_00403d05_String.h"

bool fn_0040fb3f(std::string &program);

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the exit registration VC6 writes for a global object with an empty destructor
// (the lone `ret` at 0x004bd431). Written as a function: the object's empty initializer has no
// address of its own, so the definition cannot carry the claim.
// FUNCTION: STARFLEETOP 0x0040fa34
void fn_0040fa34()
{
	atexit(fn_004bd431);
}

// Opens an address in the web browser registered for HTML files.
// FUNCTION: STARFLEETOP 0x0040fa40
bool fn_0040fa40(const std::string &name, unsigned short n)
{
	std::string program;
	char commandLine[0x2000] = " ";

	fn_0040fb3f(program);
	bool opened = false;
	if (program.size() != 0)
	{
		lstrcatA(commandLine, name.c_str());

		STARTUPINFOA startup;
		PROCESS_INFORMATION process;
		memset(&startup, 0, sizeof(startup));
		startup.cb = sizeof(startup);
		startup.dwFlags = STARTF_USESHOWWINDOW;
		startup.wShowWindow = n;
		bool result = CreateProcessA(program.c_str(), commandLine, NULL, NULL, FALSE, 0, NULL, NULL,
			&startup, &process) != 0;
		if (result)
		{
			CloseHandle(process.hThread);
			CloseHandle(process.hProcess);
		}
		opened = result;
	}
	return opened;
}

// Finds the program registered to open HTML files: its path without quotes or arguments.
// FUNCTION: STARFLEETOP 0x0040fb3f
bool fn_0040fb3f(std::string &program)
{
	bool result;
	std::string text;
	char value[MAX_PATH];
	DWORD size = MAX_PATH;
	HKEY key;

	program.erase();
	do
	{
		if (RegOpenKeyExA(HKEY_CLASSES_ROOT, ".html", 0, KEY_QUERY_VALUE, &key) != ERROR_SUCCESS)
		{
			result = false;
			break;
		}
		LONG status = RegQueryValueExA(key, "", NULL, NULL, (BYTE *)value, &size);
		RegCloseKey(key);
		if (status != ERROR_SUCCESS)
		{
			result = false;
			break;
		}

		text = value;
		text += "\\shell\\open\\command";
		if (RegOpenKeyExA(HKEY_CLASSES_ROOT, text.c_str(), 0, KEY_QUERY_VALUE, &key) != ERROR_SUCCESS)
		{
			result = false;
			break;
		}
		size = MAX_PATH;
		status = RegQueryValueExA(key, "", NULL, NULL, (BYTE *)value, &size);
		RegCloseKey(key);
		if (status != ERROR_SUCCESS)
		{
			result = false;
			break;
		}

		text = value;
		// HYPOTHESIS: each search is std::string::find(const char *), whose body is claimed on
		// the stand-in class.
		if (((const fn_00403d05_String *)&text)->fn_00403d05("\"", 0, strlen("\"")) == 0)
		{
			text.erase(0, 1);
			size_t pos = ((const fn_00403d05_String *)&text)->fn_00403d05("\"", 0, strlen("\""));
			if (pos != -1)
				text.erase(pos);

			char path[MAX_PATH];
			DWORD length = GetShortPathNameA(text.c_str(), path, MAX_PATH);
			if (length == 0 || length >= MAX_PATH)
			{
				result = false;
				break;
			}
			program = path;
		}
		else
		{
			size_t pos = ((const fn_00403d05_String *)&text)->fn_00403d05(" ", 0, strlen(" "));
			if (pos == -1)
				pos = ((const fn_00403d05_String *)&text)->fn_00403d05("\"", 0, strlen("\""));
			if (pos == -1)
			{
				result = false;
				break;
			}
			text.erase(pos);
			program = text;
		}
		result = program.size() > 0;
	} while (0);
	return result;
}
