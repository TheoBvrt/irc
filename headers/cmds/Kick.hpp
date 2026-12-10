#ifndef KICK_HPP
# define KICK_HPP

# include "../Command_AJR.hpp"
# include "../ChannelManager.hpp"
# include "../Channel.hpp"
# include "../Responses.hpp"

class ClientManager;
class ChannelManager;

class Kick : public Command {
	private:

	public:
		Kick(Client* client, std::string command, std::vector<std::string> tokens);
		Kick(const Kick& other);
		Kick& operator=(const Kick& other);
		virtual ~Kick();

		void execute(ClientManager& clientManager,  ChannelManager& channelManager, std::vector<std::string> tokens);
};

#endif