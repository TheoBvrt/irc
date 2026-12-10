#include "Nick.hpp"

Nick::Nick(Client* client, std::string command, std::vector<std::string> tokens)
	: Command(client, command, tokens) {
}

Nick::Nick(const Nick& other)
	: Command(other) {
}

Nick& Nick::operator=(const Nick& other) {
	if (this != &other) {
		Command::operator=(other);
	}
	return *this;
}

Nick::~Nick() {
}

void Nick::execute(ClientManager& clientManager, ChannelManager& channelManager, std::vector<std::string> tokens) {
	if (!this->_owner->isAuthentificated()) {
		response(":irc.42lausanne.com 464 chris :Password Incorrect\r\n", this->_owner->getFd());
		return ;
	}

	//check nickname availability

	this->_owner->setNickName(this->_tokens.front());
	if (!this->_owner->getUserName().empty() && !this->_owner->getRealName().empty()) {
		this->_owner->setRegistered(true);
		response(":irc.42lausanne.com 001 thbouver :Welcome to irc!\r\n", this->_owner->getFd());
	}
}