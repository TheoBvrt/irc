#include "Privmsg.hpp"

Privmsg::Privmsg(Client* client, std::string command, std::vector<std::string> tokens)
	: Command(client, command, tokens) {
}

Privmsg::Privmsg(const Privmsg& other)
	: Command(other) {
}

Privmsg& Privmsg::operator=(const Privmsg& other) {
	if (this != &other) {
		Command::operator=(other);
	}
	return *this;
}

Privmsg::~Privmsg() {
}

// syntax: PRIVMSG <msgtarget> :<message>

void Privmsg::execute(ClientManager& clientManager, ChannelManager& channelManager, std::vector<std::string> tokens)
{
	const std::string nick = _owner->getNickName();
	const int fd = _owner->getFd();

	if (tokens.empty() || tokens[0].empty())
	{
		response(ERR_NORECIPIENT(nick, "PRIVMSG"), fd);
		return;
	}

	if (tokens.size() < 2 || tokens[1].empty())
	{
		response(ERR_NOTEXTTOSEND(nick), fd);
		return;
	}

	const std::string& target = tokens[0];
	const std::string& message = tokens[1];

	if (target[0] == '#')
	{
		Channel* channel = channelManager.findChannel(target);

		if (!channel)
		{
			response(ERR_NOSUCHCHANNEL(nick, target), fd);
			return;
		}

		// +n : seuls les membres peuvent écrire dans le channel
		if (!channel->hasMember(fd))
		{
			response(ERR_CANNOTSENDTOCHAN(nick, target), fd);
			return;
		}

		std::vector<int> recipients;
		const std::vector<int>& members = channel->getMembers();

		for (std::vector<int>::const_iterator it = members.begin();
				it != members.end(); ++it)
		{
			if (*it != fd)
				recipients.push_back(*it);
		}

		response(RPL_PRIVMSG(_owner->getPrefix(), target, message),
				recipients);
		return;
	}

	Client* dest = clientManager.getClient(target);
	if (!dest)
	{
		response(ERR_NOSUCHNICK(nick, target), fd);
		return;
	}

	response(RPL_PRIVMSG(_owner->getPrefix(), target, message),
			dest->getFd());
}