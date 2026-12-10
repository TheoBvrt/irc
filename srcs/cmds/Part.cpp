#include "Part.hpp"

Part::Part(Client* client, std::string command, std::vector<std::string> tokens)
	: Command(client, command, tokens) {
}

Part::Part(const Part& other)
	: Command(other) {
}

Part& Part::operator=(const Part& other) {
	if (this != &other) {
		Command::operator=(other);
	}
	return *this;
}

Part::~Part() {
}

// syntax: PART <channels> [<message>]
void Part::execute(ClientManager& clientManager,
                   ChannelManager& channelManager,
                   std::vector<std::string> tokens)
{
    (void)clientManager;

    if (tokens.empty())
    {
        response(ERR_NEEDMOREPARAMS(_owner->getNickName(), "PART"),
                 _owner->getFd());
        return;
    }

    const std::string& name = tokens[0];
    Channel* channel = channelManager.findChannel(name);

    if (!channel || !_owner->hasChannel(name))
    {
        response(ERR_NEEDMOREPARAMS(_owner->getNickName(), "PART"),
                 _owner->getFd());
        return;
    }

    _owner->removeChannel(name);

    response(RPL_PART(_owner->getNickName(), name), _owner->getFd());

}
