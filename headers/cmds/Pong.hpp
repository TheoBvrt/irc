#ifndef PONG_HPP
# define PONG_HPP

# include "../Command_AJR.hpp"


class ClientManager;
class ChannelManager;

class Pong : public Command {
	private:

	public:
		Pong(Client* client, std::string command, std::vector<std::string> tokens);
		Pong(const Pong& other);
		Pong& operator=(const Pong& other);
		virtual ~Pong();

		void execute(ClientManager& clientManager,  ChannelManager& channelManager, std::vector<std::string> tokens);
};

#endif