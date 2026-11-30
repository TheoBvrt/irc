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
	bool isLastArg = false;

	while (iss >> word)
	{
		if (isLastArg == false)
		{
			if (word[0] == ':')
			{
				isLastArg = true;
				word.erase(0, 1);
			}
			this->_tokens.push_back(word);
		}
		else
			this->_tokens.back().append(" " + word);
	}

	this->_commandType = stringToCommandType(this->_tokens[0]);
	this->_tokens.erase(this->_tokens.begin());
}

const Client& Command::getOwner() {
	return this->_owner;
}

void Command::printCommand() const {
	std::cout << commandTypeToString(this->_commandType) << " ";
	for (size_t i = 0; i < this->_tokens.size(); i++)
	{
		std::cout << this->_tokens[i] << " ";
	}
}