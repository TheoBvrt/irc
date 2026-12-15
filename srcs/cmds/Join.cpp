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
void Join::execute(ClientManager& clientManager,
		ChannelManager& channelManager,
		std::vector<std::string> tokens)
{
	(void)clientManager;

	if (tokens.empty())
	{
		response(ERR_NEEDMOREPARAMS(_owner->getNickName(), "JOIN"),
				_owner->getFd());
		return;
	}

	const std::string& name = tokens[0];
	const std::string pass = tokens.size() > 1 ? tokens[1] : "";

	Channel* channel = channelManager.findChannel(name);

	if (!channel)
		channel = channelManager.createChannel(name);

	if (_owner->hasChannel(name))
		return;

	const int limit = channel->getUserLimit();
	if (limit > 0 &&
			channel->getMemberCount() >= static_cast<std::size_t>(limit))
	{
		response(ERR_CHANNELISFULL(_owner->getNickName(), name),
				_owner->getFd());
		return;
	}

	if (channel->hasPassword() && !channel->checkPassword(pass))
	{
		response(ERR_BADCHANNELKEY(_owner->getNickName(), name),
				_owner->getFd());
		return;
	}

	if (!channel->addMember(_owner->getFd()))
		return;

	_owner->addChannel(name);

	response(RPL_JOIN(_owner->getNickName(), _owner->getUserName() ,name), _owner->getFd());
	response(":server 331 " + _owner->getNickName() + " " + name + " :No topic is set\r\n", _owner->getFd());
	response(":server 353 " + _owner->getNickName() + " = " + name + " :@" + _owner->getNickName() + "\r\n", _owner->getFd());
	std::cout << RPL_JOIN(_owner->getNickName(), _owner->getUserName() ,name) << std::endl;
}