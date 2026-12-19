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
void Part::execute(ClientManager& clientManager, ChannelManager& channelManager, std::vector<std::string> tokens)
{
	(void)clientManager;

	const std::string nick = _owner->getNickName();
	const int fd = _owner->getFd();

	if (tokens.empty())
	{
		response(ERR_NEEDMOREPARAMS(nick, "PART"), fd);
		return;
	}

	const std::string& name = tokens[0];
	const std::string reason = tokens.size() > 1 ? tokens[1] : "";

	Channel* channel = channelManager.findChannel(name);
	if (!channel)
	{
		response(ERR_NOSUCHCHANNEL(nick, name), fd);
		return;
	}

	if (!_owner->hasChannel(name) || !channel->hasMember(fd))
	{
		response(ERR_NOTONCHANNEL(nick, name), fd);
		return;
	}

	// diffusion à TOUS les membres
	response(RPL_PART(_owner->getPrefix(), name, reason), channel->getMembers());

	// retrait du channel et du client
	channel->removeMember(fd);
	channel->removeOperator(fd);
	_owner->removeChannel(name);
	
}