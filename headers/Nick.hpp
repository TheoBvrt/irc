#ifndef NICK_HPP
# define NICK_HPP

# include "Command_AJR.hpp"

class ClientManager;
class ChannelManager;

class Nick : public Command {
	private:

	public:
		Nick(Client* client, std::string command, std::vector<std::string> tokens);
		Nick(const Nick& other);
		Nick& operator=(const Nick& other);
		virtual ~Nick();

		void execute(ClientManager& clientManager, ChannelManager& channelManager, std::vector<std::string> tokens);
};

#endif