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

void User::execute(ClientManager& clientManager, ChannelManager& ChannelManager) {
	//
}