#ifndef JOIN_HPP
# define JOIN_HPP

# include "../Command_AJR.hpp"


class ClientManager;
class ChannelManager;

class Join : public Command {
	private:

	public:
		Join(Client* client, std::string command, std::vector<std::string> tokens);
		Join(const Join& other);
		Join& operator=(const Join& other);
		virtual ~Join();

		void execute(ClientManager& clientManager, std::vector<std::string> tokens);
};

#endif