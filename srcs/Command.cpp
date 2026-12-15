#include "Command_AJR.hpp"

Command::Command(Client* client, std::string command, std::vector<std::string> tokens)
	: _owner(client), _command(command), _tokens(tokens)
{
}

Command::~Command()
{
}

Command::Command(const Command& other)
	: _owner(other._owner),
		_command(other._command),
		_tokens(other._tokens)
{
}

Command& Command::operator=(const Command& other)
{
	if (this != &other)
	{
		_command = other._command;
		_tokens = other._tokens;
	}
	return (*this);
}

Client* Command::getOwner() {
	return this->_owner;
}

void Command::printCommand() const {
	std::cout << this->_command << " ";
	for (size_t i = 0; i < this->_tokens.size(); i++)
	{
		std::cout << this->_tokens[i] << " ";
	}
}

void Command::response(const std::string& resp, int fd) {
	send(fd, resp.c_str(), resp.size(), 0);
}

void Command::response(const std::string& resp, std::vector<int> fds) {

}

void Command::response(const std::string& resp, Channel& channel)
{

}