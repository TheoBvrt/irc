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
void Join::execute(ClientManager& clientManager, ChannelManager& channelManager, std::vector<std::string> tokens)
{
	const std::string nick = _owner->getNickName();
	const int fd = _owner->getFd();

	if (tokens.empty())
	{
		response(ERR_NEEDMOREPARAMS(nick, "JOIN"), fd);
		return;
	}

	const std::string& name = tokens[0];
	const std::string pass = tokens.size() > 1 ? tokens[1] : "";

	// nom de channel valide
	if (name.size() < 2 || name[0] != '#')
	{
		response(ERR_BADCHANMASK(nick, name), fd);
		return;
	}

	// déjà dans le channel
	if (_owner->hasChannel(name))
		return;

	Channel* channel = channelManager.findChannel(name);
	bool isNew = false;

	if (!channel)
	{
		channel = channelManager.createChannel(name);
		isNew = true;
	}

	const int limit = channel->getUserLimit();
	if (limit > 0 &&
			channel->getMemberCount() >= static_cast<std::size_t>(limit))
	{
		response(ERR_CHANNELISFULL(nick, name), fd);
		return;
	}

	if (channel->hasPassword() && !channel->checkPassword(pass))
	{
		response(ERR_BADCHANNELKEY(nick, name), fd);
		return;
	}

	if (!channel->addMember(fd))
		return;

	if (isNew)
		channel->addOperator(fd);   // le créateur devient opérateur

	_owner->addChannel(name);

	//JOIN diffusé à tous les membres
	response(RPL_JOIN(_owner->getPrefix(), name), channel->getMembers());

	//topic (pas encore de topic géré)
	response(RPL_NOTOPIC(nick, name), fd);

	//liste de tous les membres
	std::string users;
	const std::vector<int>& members = channel->getMembers();
	for (std::vector<int>::const_iterator it = members.begin();
			it != members.end(); ++it)
	{
		Client* c = clientManager.getClient(*it);
		if (!c)
			continue;
		if (!users.empty())
			users += " ";
		if (channel->isOperator(*it))
			users += "@";
		users += c->getNickName();
	}
	response(RPL_NAMREPLY(nick, name, users), fd);
	response(RPL_ENDOFNAMES(nick, name), fd);
}