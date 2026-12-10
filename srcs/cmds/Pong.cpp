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

// syntax: Pong <server1> [<server2>]
void Pong::execute(ClientManager& clientManager,  ChannelManager& channelManager, std::vector<std::string> tokens) 
{
    (void)channelManager;
    if (tokens.empty())
    {
        response(ERR_NEEDMOREPARAMS(_owner->getNickName(), "PONG"), _owner->getFd());
        return;
    }

   response(RPL_PING(_owner->getNickName(), tokens[0]), _owner->getFd());	
}