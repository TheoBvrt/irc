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
	}
	return *this;
}

CommandManager::~CommandManager() {
}

Command* CommandManager::commandDispatcher(Client* client, std::string command, std::vector<std::string> tokens) {
	if (command == "USER")
		return (new User(client, command, tokens));
	if (command == "PASS")
		return (new Pass(client, command, tokens));
	if (command == "NICK")
		return (new Nick(client, command, tokens));
	if (command == "JOIN")
		return (new Join(client, command, tokens));
	if (command == "KICK")
		return (new Kick(client, command, tokens));
	if (command == "NOTICE")
		return (new Notice(client, command, tokens));
	if (command == "PART")
		return (new Part(client, command, tokens));
	if (command == "PING")
		return (new Ping(client, command, tokens));
	if (command == "PONG")
		return (new Pong(client, command, tokens));
	if (command == "PRIVMSG")
		return (new Privmsg(client, command, tokens));
	return (NULL);
}


void CommandManager::execCommands(Client* client, std::string commandLine, ClientManager& clientManager, ChannelManager& channelManager)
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

	newCommand->printCommand();
	std::cout << std::endl;
	newCommand->execute(clientManager, channelManager, tokens);
}
