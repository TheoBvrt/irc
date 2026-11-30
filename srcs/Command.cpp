#include "Command.hpp"

Command::Command(const Client& client, std::string command)
	: _owner(client)
{
	this->parseCommand(command);

	std::cout << "new command node : " << commandTypeToString(this->_commandType) << std::endl;
}

Command::~Command()
{
}

Command::Command(const Command& other)
	: _owner(other._owner),
		_commandType(other._commandType),
		_tokens(other._tokens)
{
}

Command& Command::operator=(const Command& other)
{
	if (this != &other)
	{
		_commandType = other._commandType;
		_tokens = other._tokens;
	}
	return (*this);
}

void Command::parseCommand(std::string command)
{
	std::istringstream iss(command);
	std::string word;

	while (iss >> word)
		this->_tokens.push_back(word);

	if (this->_tokens[0][0] == ':')
		this->_commandType = stringToCommandType(this->_tokens[1]);
	else
		this->_commandType = stringToCommandType(this->_tokens[1]);
}