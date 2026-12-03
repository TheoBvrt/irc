#ifndef CHANNEL_HPP
# define CHANNEL_HPP

# include "ft_irc.hpp"

class Channel {
	private:
		std::string _password;
		std::string _topic;

		std::vector<int> _operators;
		std::vector<int> _voice;
		std::vector<int> _member;
		std::vector<int> _bannedMember;

		int _userLimits;

		bool _p;
		bool _s;
		bool _i;
		bool _m;
		bool _n;
		bool _t;
	
	public:
		Channel();
		~Channel();
		Channel(const Channel& other);
		Channel& operator=(const Channel& other);
};

#endif


