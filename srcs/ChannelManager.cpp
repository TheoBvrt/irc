#include "ChannelManager.hpp"
#include "Channel.hpp"

ChannelManager::ChannelManager() {

}

ChannelManager::~ChannelManager() {

}

ChannelManager::ChannelManager(const ChannelManager& other) {
	_channels = other._channels;
}

ChannelManager& ChannelManager::operator=(const ChannelManager& other) {
	if (this != &other) {
		_channels = other._channels;
	}
	return *this;
}

Channel* ChannelManager::findChannel(const std::string& name) const
{
    for (std::vector<Channel*>::const_iterator it = _channels.begin();
         it != _channels.end(); ++it)
    {
        if ((*it)->getName() == name)
            return *it;
    }
    return NULL;
}

Channel* ChannelManager::createChannel(const std::string& name)
{
    Channel* channel = new Channel(name);
    _channels.push_back(channel);
    return channel;
}

std::vector<Channel*> ChannelManager::getChannels() {
	return _channels;
}