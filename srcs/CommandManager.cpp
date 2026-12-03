#include "CommandManager.hpp"

CommandManager::CommandManager()
{
}

CommandManager::CommandManager(const CommandManager& other)
{
	(void)other;
}

CommandManager& CommandManager::operator=(const CommandManager& other) {
	if (this != &other) {
		this->_commandQueue = other._commandQueue;
	}
	return *this;
}

CommandManager::~CommandManager() {
	for (size_t i = 0; i < this->_commandQueue.size(); i++)
		delete  this->_commandQueue[i];

	 this->_commandQueue.clear();
}

Command* CommandManager::commandDispatcher(Client* client, std::string command, std::vector<std::string> tokens) {
	if (command == "USER")
		return (new User(client, command, tokens));
	// if (str == "PASS")
	// 	return PASS;
	// if (str == "NICK")
	// 	return NICK;
	// if (str == "USER")
	// 	return new User(client, command, tokens);
	// if (str == "QUIT")
	// 	return QUIT;
	// if (str == "PING")
	// 	return PING;
	// if (str == "PONG")
	// 	return PONG;
	return (NULL);
}


void CommandManager::addNewCommand(Client* client, std::string commandLine)
{
	std::istringstream iss(commandLine);
	std::string word;
	bool isLastArg = false;

	std::vector<std::string> tokens;
	std::string command;

	while (iss >> word)
	{
		if (isLastArg == false)
		{
			if (word[0] == ':')
			{
				isLastArg = true;
				word.erase(0, 1);
			}
			tokens.push_back(word);
		}
		else
			tokens.back().append(" " + word);
	}

	command = tokens[0];
	tokens.erase(tokens.begin());

	Command* newCommand = this->commandDispatcher(client, command, tokens);

	if (newCommand == NULL)
		throw std::invalid_argument("Unknown command (" + command + ")");

	this->_commandQueue.push_back(newCommand);
}


void CommandManager::execCommands()
{
	while (this->_commandQueue.size() != 0)
	{
		Command* tmp = this->_commandQueue.front();
		tmp->execute();
		tmp->printCommand();
		std::cout << std::endl;
		delete(tmp);
		this->_commandQueue.erase(_commandQueue.begin());
	}
}