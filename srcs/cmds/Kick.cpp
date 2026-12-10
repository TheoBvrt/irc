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

void Kick::execute(ClientManager& clientManager,
                   ChannelManager& channelManager,
                   std::vector<std::string> tokens)
{
    if (tokens.size() < 2)
    {
        response(ERR_NEEDMOREPARAMS(_owner->getNickName(), "KICK"),
                 _owner->getFd());
        return;
    }

    const std::string& name = tokens[0];
    const std::string& targetName = tokens[1];

    std::string reason = "No reason specified";
    if (tokens.size() > 2)
    {
        reason.clear();
        for (std::size_t i = 2; i < tokens.size(); ++i)
        {
            if (!reason.empty())
                reason += " ";
            reason += tokens[i];
        }
    }

    Channel* channel = channelManager.findChannel(name);
    if (!channel || !_owner->hasChannel(name))
    {
        response(ERR_NOTONCHANNEL(_owner->getNickName(), name),
                 _owner->getFd());
        return;
    }

    if (!channel->isOperator(_owner->getFd()))
    {
        response(ERR_CHANOPRIVSNEEDED(_owner->getNickName(), name),
                 _owner->getFd());
        return;
    }

    Client* target = clientManager.getClient(targetName);
    if (!target)
    {
        response(ERR_NOSUCHNICK(_owner->getNickName(), targetName), _owner->getFd());
        return;
    }

    if (!channel->hasMember(target->getFd()))
    {
        response(ERR_USERNOTINCHANNEL(_owner->getNickName(), target->getNickName(), name),
                 _owner->getFd());
        return;
    }

    const std::vector<int>& members = channel->getMembers();

    for (std::vector<int>::const_iterator it = members.begin(); it != members.end(); ++it)
    {
        response(RPL_KICK(_owner->getNickName(),
                        name,
                        target->getNickName(),
                        reason),
                *it);
    }

    channel->removeMember(target->getFd());
    channel->removeOperator(target->getFd());
    target->removeChannel(name);

}
