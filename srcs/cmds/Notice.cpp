#include "Notice.hpp"

Notice::Notice(Client* client, std::string command, std::vector<std::string> tokens)
	: Command(client, command, tokens) {
}

Notice::Notice(const Notice& other)
	: Command(other) {
}

Notice& Notice::operator=(const Notice& other) {
	if (this != &other) {
		Command::operator=(other);
	}
	return *this;
}

Notice::~Notice() {
}

// syntax: NOTICE <msgtarget> <message>

void Notice::execute(ClientManager& clientManager, ChannelManager& channelManager, std::vector<std::string> tokens)
{
    if (tokens.size() < 2 || tokens[0].empty() || tokens[1].empty())
        return;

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
        return;

    if (target[0] == '#')
    {
        Channel* channel = channelManager.findChannel(target);
        if (!channel)
            return;

        if (!channel->hasMember(_owner->getFd()))
            return;

        std::vector<int> recipients;
        const std::vector<int>& members = channel->getMembers();

        for (std::vector<int>::const_iterator it = members.begin();
             it != members.end(); ++it)
        {
            if (*it != _owner->getFd())
                recipients.push_back(*it);
        }

        response(RPL_NOTICE(_owner->getPrefix(), target, message), recipients);
        return;
    }

    Client* dest = clientManager.getClient(target);
    if (!dest)
        return;

    response(RPL_NOTICE(_owner->getPrefix(), target, message), dest->getFd());
}
