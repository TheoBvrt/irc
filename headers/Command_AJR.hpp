#ifndef COMMAND_AJR_HPP
# define COMMAND_AJR_HPP

# include "ft_irc.hpp"
# include "Client.hpp"
# include "ClientManager.hpp"
# include "Responses.hpp"

class Client;
class Channel;
class ClientManager;
class ChannelManager;

class Command {
	protected:
		Client* _owner;
		std::string _command;
		std::vector<std::string> _tokens;

		void response(const std::string& resp, int fd);
		void response(const std::string& resp, Channel& channel);
		void response(const std::string& resp, std::vector<int> fds);

	public:
		Command(Client* client, std::string command, std::vector<std::string> tokens);
		virtual ~Command();
		Command(const Command& other);
		Command& operator=(const Command& other);

		Client* getOwner();
		void printCommand() const;

		virtual void execute(ClientManager& clientManager, ChannelManager& channelManager, std::vector<std::string> tokens) = 0;

};

#endif