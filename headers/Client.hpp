#ifndef CLIENT_HPP
# define CLIENT_HPP

# include "ft_irc.hpp"

class Server;

class Client {
	private:
		int _fd;

		std::string _buffer;
		std::string _nickName;
		std::string _userName;
		std::string _realName;
		std::string _hostName;
		std::string _ipAddress;

		bool _isInvisible;
		bool _isRegistered;
		bool _isAuthentifcated;

		std::vector<std::string> _commandsReady; // on supprime ça ?
		std::vector<std::string> _channels;

	public:
		Client(const int fd);
		~Client();
		Client(const Client& other);
		Client& operator=(const Client& other);

		int getFd(void) const;
		
		void fillBuffer(const char buffer[1024], int bytesReceived);
		std::vector<std::string> getCommandsReady();


		const std::string& getBuffer() const;
		const std::string& getNickName() const;
		const std::string& getUserName() const;
		const std::string& getRealName() const;
		const std::string& getHostName() const;
		const std::string& getIpAddress() const;

		bool isInvisible() const;
		bool isRegistered() const;
		bool isAuthentificated() const;
		void setBuffer(const std::string& buffer);
		void setNickName(const std::string& nickName);
		void setUserName(const std::string& userName);
		void setRealName(const std::string& realName);
		void setHostName(const std::string& hostName);
		void setIpAddress(const std::string& ipAddress);

		void setInvisible(bool invisible);
		void setRegistered(bool registered);
		void setAuthentificated(bool authentificated);

		const std::vector<std::string>& getChannels() const;
		bool hasChannel(const std::string& name) const;
		void addChannel(const std::string& name);
		void removeChannel(const std::string& name);

		std::string getPrefix() const;

};

#endif