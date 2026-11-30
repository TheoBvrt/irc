#ifndef COMMAND_HPP
# define COMMAND_HPP

# include "ft_irc.hpp"

class Client;

class Command {
	private:
		const Client& _owner;
		CommandType _commandType; 
		std::vector<std::string> _tokens;

		void parseCommand(std::string command);
	public:
		Command(const Client& client, std::string command);
		~Command();
		Command(const Command& other);
		Command& operator=(const Command& other);

		const Client& getOwner();
		void printCommand() const;
};

#endif