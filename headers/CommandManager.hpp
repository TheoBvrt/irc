#ifndef COMMAND_MANAGER_HPP
# define COMMAND_MANAGER_HPP

# include "ft_irc.hpp"
# include "User.hpp"

class Command;
class Client;

class CommandManager {
	private:
		std::vector<Command*> _commandQueue;
		Command* commandDispatcher(Client* client, std::string command, std::vector<std::string> tokens);

	public:
		CommandManager();
		~CommandManager();
		CommandManager& operator=(const CommandManager& other);
		CommandManager(const CommandManager& other);

		void addNewCommand(Client* client, std::string commandLine);
		void execCommands();
};

#endif