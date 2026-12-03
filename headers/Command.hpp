#ifndef COMMAND_HPP
# define COMMAND_HPP

# include "ft_irc.hpp"

class Client;

class Command {
	protected:
		Client* _owner;
		std::string _command;
		std::vector<std::string> _tokens;

	public:
		Command(Client* client, std::string command,  std::vector<std::string> tokens);
		virtual ~Command();
		Command(const Command& other);
		Command& operator=(const Command& other);

		Client* getOwner();
		void printCommand() const;

		virtual void execute() = 0;

};

#endif