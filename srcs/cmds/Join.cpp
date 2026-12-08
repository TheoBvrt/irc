#include "Join.hpp"

Join::Join(Client* client, std::string command, std::vector<std::string> tokens)
	: Command(client, command, tokens) {
}

Join::Join(const Join& other)
	: Command(other) {
}

Join& Join::operator=(const Join& other) {
	if (this != &other) {
		Command::operator=(other);
	}
	return *this;
}

Join::~Join() {
}

// syntax: JOIN <channels> [<keys>]
void Join::execute(ClientManager& clientManager, std::vector<std::string> tokens) 
{
    if (tokens.empty())
    {
        response(ERR_NEEDMOREPARAMS(_owner->getNickName(), "JOIN"), _owner->getFd());
        return;
    }

    //std::string name = "JOIN";
    //std::string pass = tokens.size() > 1 ? tokens[1] : "";

    Channel *channel = tokens;
	if (channel) 
    {
		client->reply(ERR_TOOMANYCHANNELS(client->get_nickname(), name));
		return;
	}

    channel = _srv->get_channel(name);
	if (!channel)
		channel = _srv->create_channel(name, pass, client);

    if (channel->get_limit() > 0 && channel->get_size() >= channel->get_limit())
    {
		client->reply(ERR_CHANNELISFULL(client->get_nickname(), name));
		return;
	}

    if (channel->get_key() != pass) 
    {
		client->reply(ERR_BADCHANNELKEY(client->get_nickname(), name));
		return;
	}

	client->join(channel);
}