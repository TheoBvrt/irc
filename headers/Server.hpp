#ifndef SERVER_HPP
# define SERVER_HPP

# include "ClientManager.hpp"
# include "CommandManager.hpp"
# include "ChannelManager.hpp"


class Channel;
class Command;

class Server {
	private:
		int _serverPort;
		std::string _password;
		ClientManager _clientManager;
		CommandManager _commandManager;
		ChannelManager _channelManager;
	public:
		Server(int serverPort);
		~Server();
		Server(const Server& other);
		Server& operator=(const Server& other);
		
		int start();
		void exec();
};

#endif