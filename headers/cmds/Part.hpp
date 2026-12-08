#ifndef PART_HPP
# define PART_HPP

# include "../Command_AJR.hpp"
# include "../ChannelManager.hpp"
# include "../Channel.hpp"
# include "../Responses.hpp"

class ClientManager;
class ChannelManager;

class Part : public Command {
	private:

	public:
		Part(Client* client, std::string command, std::vector<std::string> tokens);
		Part(const Part& other);
		Part& operator=(const Part& other);
		virtual ~Part();

		void execute(ClientManager& clientManager,  ChannelManager& channelManager, std::vector<std::string> tokens);
};

#endif