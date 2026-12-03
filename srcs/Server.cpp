#include "Server.hpp"
#include "Command.hpp"

Server::Server(int serverPort)
	: _serverPort(serverPort)
{
}

Server::~Server()
{

}

Server::Server(const Server& other)
	: _serverPort(other._serverPort)
{
}

Server& Server::operator=(const Server& other)
{
	if (this != &other)
	{
		_serverPort = other._serverPort;
	}
	return *this;
}

void Server::addCommandsReady()
{
	std::vector<Client*> clients = this->_clientManager.getAllClients();

	for (size_t i = 0; i < clients.size(); i++)
	{
		std::vector<std::string> commandsReady = clients[i]->getCommandsReady();
		for (size_t x = 0; x < commandsReady.size(); x ++)
			this->_commandManager.addNewCommand(clients[i], commandsReady[x]);
	}
}

int Server::start()
{
	int serverSocket = socket(AF_INET, SOCK_STREAM, 0);
	if (serverSocket < 0)
		return (perror("socket"), 1);

	int opt = 1;
	setsockopt(serverSocket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

	sockaddr_in serverAddress = {};
	serverAddress.sin_family = AF_INET;
	serverAddress.sin_port = htons(this->_serverPort);
	serverAddress.sin_addr.s_addr = INADDR_ANY;

	if (bind(serverSocket, (struct sockaddr*)&serverAddress,
		sizeof(serverAddress)) < 0)
		return (perror("bind"), 1);

	std::cout << "BIND OK" << std::endl;

	if (listen(serverSocket, 5) < 0)
		return (perror("listen"), 1);

	std::cout << "LISTEN OK" << std::endl;

	std::vector<pollfd> pollfds;

	pollfd tmpPollFd;
	tmpPollFd.fd = serverSocket;
	tmpPollFd.events = POLLIN;
	tmpPollFd.revents = 0;

	pollfds.push_back(tmpPollFd);

	while (true)
	{
		poll(pollfds.data(), pollfds.size(), 1000);

		for (size_t i = 0; i < pollfds.size(); i++)
		{
			if (pollfds[i].revents & POLLIN)
			{
				if (pollfds[i].fd == serverSocket)
				{
					int newClientFd = accept(serverSocket, NULL, NULL);

					tmpPollFd.fd = newClientFd;
					tmpPollFd.events = POLLIN;
					tmpPollFd.revents = 0;
					pollfds.push_back(tmpPollFd);
		
					
					this->_clientManager.addClient(newClientFd);
				}
				else
				{
					int clientFd = pollfds[i].fd;
					char buffer[1024];
					int bytesReceived = recv(clientFd, buffer, sizeof(buffer), 0);

					if (bytesReceived == 0)
					{
						std::cout << "Client disconnected: " << clientFd << std::endl;

						this->_clientManager.deleteClient(clientFd);

						// for (std::vector<Command>::iterator it = this->_commandQueue.begin(); it != this->_commandQueue.end();)
						// {
						// 	if (it->getOwner().getFd() == clientFd)
						// 		it = this->_commandQueue.erase(it);
						// 	else
						// 		++it;
						// }

						close(clientFd);
						pollfds.erase(pollfds.begin() + i);
						i--;
					}
					else if (bytesReceived < 0)
					{
						std::cerr << "recv error" << std::endl;
						close(clientFd);
						pollfds.erase(pollfds.begin() + i);
						i--;
					}
					else
					{
						buffer[bytesReceived] = '\0';
						Client* client = this->_clientManager.getClient(clientFd);
						client->fillBuffer(buffer, bytesReceived);
					}
				}
			}
		}
		this->addCommandsReady();
		this->_commandManager.execCommands();
	}
	close(serverSocket);
	return 0;
}

void Server::response(const std::string& resp, int fd) {
	send(fd, resp.c_str(), resp.size(), 0);
}

void Server::response(const std::string& resp, std::vector<int> fds) {

}

void Server::response(const std::string& resp, Channel& channel)
{

}

//   PRIVMSG #help :Hello everyone, I need some assistance.