#ifndef MODE_HPP
# define MODE_HPP

# include "../Command_AJR.hpp"
# include "../ChannelManager.hpp"
# include "../Channel.hpp"
# include "../Responses.hpp"

class ClientManager;
class ChannelManager;

class Mode : public Command {
	private:

	public:
		Mode(Client* client, std::string command, std::vector<std::string> tokens);
		Mode(const Mode& other);
		Mode& operator=(const Mode& other);
		virtual ~Mode();

		void execute(ClientManager& clientManager,  ChannelManager& channelManager, std::vector<std::string> tokens);
};

#endif