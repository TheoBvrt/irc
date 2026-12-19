#include "Pong.hpp"

Pong::Pong(Client* client, std::string command, std::vector<std::string> tokens)
	: Command(client, command, tokens) {
}

Pong::Pong(const Pong& other)
	: Command(other) {
}

Pong& Pong::operator=(const Pong& other) {
	if (this != &other) {
		Command::operator=(other);
	}
	return *this;
}

Pong::~Pong() {
}

// syntax: rien à renvoyer
void Pong::execute(ClientManager& clientManager,  ChannelManager& channelManager, std::vector<std::string> tokens) 
{
	(void)channelManager;
	(void)clientManager;
	(void)tokens;
	return;
}