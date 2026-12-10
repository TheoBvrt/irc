#ifndef CHANNEL_HPP
# define CHANNEL_HPP

# include "ft_irc.hpp"

class Channel {
	private:
		std::string _password;
		std::string _topic;
		std::string _name;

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
		Channel(const std::string& name);
		~Channel();
		Channel(const Channel& other);
		Channel& operator=(const Channel& other);

    	const std::string& getName() const;
		const std::string& getTopic() const;

		bool hasPassword() const;
		bool checkPassword(const std::string& password) const;

		int getUserLimit() const;
		std::size_t getMemberCount() const;
		void removeMember(int fd);
		const std::vector<int>& getMembers() const;

		bool hasMember(int fd) const;
		bool addMember(int fd);

		bool isOperator(int fd) const;
		bool addOperator(int fd);
		void removeOperator(int fd);

};

#endif


