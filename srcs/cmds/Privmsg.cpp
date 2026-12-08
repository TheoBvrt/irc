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
    if (tokens.size() < 2 || tokens[0].empty() || tokens[1].empty())
    {
        response(ERR_NEEDMOREPARAMS(_owner->getNickName(), "PRIVMSG"),
                 _owner->getFd());
        return;
    }

    const std::string& target = tokens[0];

    std::string message;
    for (std::size_t i = 1; i < tokens.size(); ++i)
    {
        if (!message.empty())
            message += " ";
        message += tokens[i];
    }

    if (!message.empty() && message[0] == ':')
        message.erase(0, 1);

    if (message.empty())
    {
        response(ERR_NEEDMOREPARAMS(_owner->getNickName(), "PRIVMSG"),
                 _owner->getFd());
        return;
    }

    if (target[0] == '#')
    {
        Channel* channel = channelManager.findChannel(target);

        if (!channel)
        {
            response(ERR_NOSUCHCHANNEL(_owner->getNickName(), target),
                     _owner->getFd());
            return;
        }

        std::vector<int> recipients;
        const std::vector<int>& members = channel->getMembers();

        for (std::vector<int>::const_iterator it = members.begin();
             it != members.end(); ++it)
        {
            if (*it != _owner->getFd())
                recipients.push_back(*it);
        }

        response(RPL_PRIVMSG(_owner->getNickName(), target, message),
                 recipients);
        return;
    }

    Client* dest = clientManager.getClient(target);
    if (!dest)
    {
        response(ERR_NOSUCHNICK(_owner->getNickName(), target),
                 _owner->getFd());
        return;
    }

    response(RPL_PRIVMSG(_owner->getNickName(), target, message),
             dest->getFd());
}
