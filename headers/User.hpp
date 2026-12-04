#ifndef USER_HPP
# define USER_HPP

# include "Command.hpp"

class ClientManager;
class ChannelManager;

class User : public Command {
	private:

	public:
		User(Client* client, std::string command, std::vector<std::string> tokens);
		User(const User& other);
		User& operator=(const User& other);
		virtual ~User();

		void execute(ClientManager& clientManager, ChannelManager& channelManager);
};

#endif