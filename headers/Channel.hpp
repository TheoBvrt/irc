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
		std::vector<int> _invited;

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

		// --- nom / topic ---
		const std::string& getName() const;
		const std::string& getTopic() const;
		void setTopic(const std::string& topic);

		// --- membres ---
		std::size_t getMemberCount() const;
		const std::vector<int>& getMembers() const;
		bool hasMember(int fd) const;
		bool addMember(int fd);
		void removeMember(int fd);

		// --- operateurs (+o) ---
		bool isOperator(int fd) const;
		bool addOperator(int fd);
		void removeOperator(int fd);

		// --- voice (+v) ---
		bool isVoice(int fd) const;
		bool addVoice(int fd);
		void removeVoice(int fd);

		// --- invitations (+i) ---
		bool isInvited(int fd) const;
		void addInvite(int fd);
		void removeInvite(int fd);

		// --- cle pour entrer (+k) ---
		bool hasPassword() const;
		bool checkPassword(const std::string& password) const;
		const std::string& getPassword() const;
		void setPassword(const std::string& password);
		void removePassword();

		// --- limite users (+l) ---
		int getUserLimit() const;
		void setUserLimit(int limit);

		// --- drapeaux simples : i t m n p s ---
		static bool isFlagMode(char mode);
		bool setFlag(char mode, bool value);     // true si l'etat a change
		bool isInviteOnly() const;               // +i
		bool isTopicRestricted() const;          // +t
		bool isModerated() const;                // +m
		bool isNoExternal() const;               // +n

		std::string getModeString() const;
};

#endif