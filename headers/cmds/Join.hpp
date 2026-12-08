#ifndef JOIN_HPP
# define JOIN_HPP

# include "../Command_AJR.hpp"
# include "../ChannelManager.hpp"
# include "../Channel.hpp"
# include "../Responses.hpp"

class ClientManager;
class ChannelManager;

class Join : public Command {
	private:

	public:
		Join(Client* client, std::string command, std::vector<std::string> tokens);
		Join(const Join& other);
		Join& operator=(const Join& other);
		virtual ~Join();

		void execute(ClientManager& clientManager,  ChannelManager& channelManager, std::vector<std::string> tokens);
};

#endif