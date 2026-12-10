#include "User.hpp"

User::User(Client* client, std::string command, std::vector<std::string> tokens)
	: Command(client, command, tokens) {
}

User::User(const User& other)
	: Command(other) {
}

User& User::operator=(const User& other) {
	if (this != &other) {
		Command::operator=(other);
	}
	return *this;
}

User::~User() {
}

void User::execute(ClientManager& clientManager, ChannelManager& channelManager, std::vector<std::string> tokens) {
	if (!this->_owner->isAuthentificated()) {
		response(":irc.42lausanne.com 464 chris :Password Incorrect\r\n", this->_owner->getFd());
		return ;
	}

	this->_owner->setUserName(this->_tokens[0]);
	this->_owner->setRealName(this->_tokens.back());

	if (!this->_owner->getNickName().empty())
	{
		this->_owner->setRegistered(true);
		response(":irc.42lausanne.com 001 thbouver :Welcome to irc!\r\n", this->_owner->getFd());
	}
}