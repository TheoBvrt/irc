#ifndef NOTICE_HPP
# define NOTICE_HPP

# include "../Command_AJR.hpp"
# include "../ChannelManager.hpp"
# include "../Channel.hpp"
# include "../Responses.hpp"

class ClientManager;
class ChannelManager;

class Notice : public Command {
	private:

	public:
		Notice(Client* client, std::string command, std::vector<std::string> tokens);
		Notice(const Notice& other);
		Notice& operator=(const Notice& other);
		virtual ~Notice();

		void execute(ClientManager& clientManager,  ChannelManager& channelManager, std::vector<std::string> tokens);
};

#endif