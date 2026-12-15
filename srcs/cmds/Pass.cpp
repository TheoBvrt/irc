#include "Pass.hpp"

Pass::Pass(Client* client, std::string command, std::vector<std::string> tokens)
	: Command(client, command, tokens) {
}

Pass::Pass(const Pass& other)
	: Command(other) {
}

Pass& Pass::operator=(const Pass& other) {
	if (this != &other) {
		Command::operator=(other);
	}
	return *this;
}

Pass::~Pass() {
}

void Pass::execute(ClientManager& clientManager, ChannelManager& channelManager, std::vector<std::string> tokens) {
	if (this->_tokens.front() != "password") {
		response(":irc.42Lausanne.ch 464 chris :Password Incorrect\r\n", this->_owner->getFd());
		return ;
	}
	else
	{
		this->_owner->setAuthentificated(true);
	}
}