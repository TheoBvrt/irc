#include "ChannelManager.hpp"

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

std::vector<Channel*> ChannelManager::getChannels() {
	return _channels;
}