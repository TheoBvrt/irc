#ifndef PRIVMSG_HPP
# define PRIVMSG_HPP

# include "../Command_AJR.hpp"
# include "../ChannelManager.hpp"
# include "../Channel.hpp"
# include "../Responses.hpp"

class ClientManager;
class ChannelManager;

class Privmsg : public Command {
	private:

	public:
		Privmsg(Client* client, std::string command, std::vector<std::string> tokens);
		Privmsg(const Privmsg& other);
		Privmsg& operator=(const Privmsg& other);
		virtual ~Privmsg();

		void execute(ClientManager& clientManager,  ChannelManager& channelManager, std::vector<std::string> tokens);
};

#endif