#ifndef PING_HPP
# define PING_HPP

# include "../Command_AJR.hpp"


class ClientManager;
class ChannelManager;

class Ping : public Command {
	private:

	public:
		Ping(Client* client, std::string command, std::vector<std::string> tokens);
		Ping(const Ping& other);
		Ping& operator=(const Ping& other);
		virtual ~Ping();

		void execute(ClientManager& clientManager,  ChannelManager& channelManager, std::vector<std::string> tokens);
};

#endif