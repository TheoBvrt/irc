#ifndef SERVER_HPP
# define SERVER_HPP

# include "ClientManager.hpp"
# include "CommandManager.hpp"

class Command;
class Server {
	private:
		int _serverPort;
		ClientManager _clientManager;
		CommandManager _commandManager;
	public:
		Server(int serverPort);
		~Server();
		Server(const Server& other);
		Server& operator=(const Server& other);
		
		int start();
		void addCommandToQueue(const int fd, const std::string cmd);
};

#endif