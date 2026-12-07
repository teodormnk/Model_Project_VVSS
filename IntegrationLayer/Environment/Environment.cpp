#include "Environment.h"

Environment* Environment::getInstance()
{
	if (m_instance == nullptr)
	{
		m_instance = new Environment();
	}
	return m_instance;
}

std::string Environment::getValue(const std::string& key) const
{
	std::ifstream file("/Users/teodormnk/Facultate/An_III/Sem_I/Laboratoare/VVSS/Laboratoare/Laborator/.env");
	if (!file.is_open())
		throw FileNotFoundException(".env file not found");
	std::string line;
	//while (!file.eof()) file >> line;
	while (std::getline(file, line))
	{
		if (line.empty()) continue;
		if (line[0] == '#') continue;
		if (line.rfind(key + '=', 0) == 0)
			return line.substr(key.size() + 1);
	}

	throw FileNotFoundException("Key not found");
}