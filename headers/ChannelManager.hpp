#ifndef CHANNEL_MANAGER_CPP
# define CHANNEL_MANAGER_CPP

# include "ft_irc.hpp"

class Channel;

class ChannelManager {
	private:
		std::vector<Channel*> _channels;
	public:
		ChannelManager();
		~ChannelManager();
		ChannelManager(const ChannelManager& other);
		ChannelManager& operator=(const ChannelManager& other);

		Channel* findChannel(const std::string& name) const;
    	Channel* createChannel(const std::string& name);

		std::vector<Channel*> getChannels();
};

#endif