#ifndef PASS_HPP
# define PASS_HPP

# include "Command_AJR.hpp"

class ClientManager;
class ChannelManager;

class Pass : public Command {
	private:

	public:
		Pass(Client* client, std::string command, std::vector<std::string> tokens);
		Pass(const Pass& other);
		Pass& operator=(const Pass& other);
		virtual ~Pass();

		void execute(ClientManager& clientManager, ChannelManager& channelManager, std::vector<std::string> tokens);
};

#endif