#include "Ping.hpp"

Ping::Ping(Client* client, std::string command, std::vector<std::string> tokens)
	: Command(client, command, tokens) {
}

Ping::Ping(const Ping& other)
	: Command(other) {
}

Ping& Ping::operator=(const Ping& other) {
	if (this != &other) {
		Command::operator=(other);
	}
	return *this;
}

Ping::~Ping() {
}

// syntax: PING <server1> [<server2>]
void Ping::execute(ClientManager& clientManager,  ChannelManager& channelManager, std::vector<std::string> tokens) 
{
    (void)channelManager;
    if (tokens.empty())
    {
        response(ERR_NEEDMOREPARAMS(_owner->getNickName(), "PING"), _owner->getFd());
        return;
    }

   response(RPL_PING(_owner->getNickName(), tokens[0]), _owner->getFd());	
}