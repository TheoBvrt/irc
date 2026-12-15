#ifndef COMMAND_MANAGER_HPP
# define COMMAND_MANAGER_HPP

# include "ft_irc.hpp"
# include "User.hpp"
# include "Pass.hpp"
# include "Nick.hpp"
# include "Join.hpp"
# include "Kick.hpp"
# include "Notice.hpp"
# include "Part.hpp"
# include "Ping.hpp"
# include "Privmsg.hpp"
# include "Pong.hpp"

class Command;
class Client;
class ClientManager;
class ChannelManager;

class CommandManager {
	private:
		Command* commandDispatcher(Client* client, std::string command, std::vector<std::string> tokens);

	public:
		CommandManager();
		~CommandManager();
		CommandManager& operator=(const CommandManager& other);
		CommandManager(const CommandManager& other);

		void execCommands(Client* client, std::string commandLine, ClientManager& clientManager, ChannelManager& channelManager);
		//void execCommands();
};

#endif