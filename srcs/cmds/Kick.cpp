#include "Kick.hpp"

Kick::Kick(Client* client, std::string command, std::vector<std::string> tokens)
	: Command(client, command, tokens) {
}

Kick::Kick(const Kick& other)
	: Command(other) {
}

Kick& Kick::operator=(const Kick& other) {
	if (this != &other) {
		Command::operator=(other);
	}
	return *this;
}

Kick::~Kick() {
}

// syntax: KICK <channel> <client> :[<message>]

void Kick::execute(ClientManager& clientManager, ChannelManager& channelManager, std::vector<std::string> tokens)
{
	const std::string nick = _owner->getNickName();
	const int fd = _owner->getFd();

	if (tokens.size() < 2)
	{
		response(ERR_NEEDMOREPARAMS(nick, "KICK"), fd);
		return;
	}

	const std::string& name = tokens[0];
	const std::string& targetName = tokens[1];
	const std::string reason = tokens.size() > 2 ? tokens[2] : "No reason specified";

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

	if (!channel->isOperator(fd))
	{
		response(ERR_CHANOPRIVSNEEDED(nick, name), fd);
		return;
	}

	Client* target = clientManager.getClient(targetName);
	if (!target)
	{
		response(ERR_NOSUCHNICK(nick, targetName), fd);
		return;
	}

	if (!channel->hasMember(target->getFd()))
	{
		response(ERR_USERNOTINCHANNEL(nick, target->getNickName(), name), fd);
		return;
	}

	// diffusé à tous les membres
	const std::vector<int>& members = channel->getMembers();
	for (std::vector<int>::const_iterator it = members.begin(); it != members.end(); ++it)
	{
		response(RPL_KICK(_owner->getPrefix(),
				name,
				target->getNickName(),
				reason),
				*it);
	}

	// remove
	channel->removeMember(target->getFd());
	channel->removeOperator(target->getFd());
	target->removeChannel(name);
}