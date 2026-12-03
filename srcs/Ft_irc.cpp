#include "ft_irc.hpp"


// CommandType stringToCommandType(const std::string& str)
// {
// 	// Connection / Registration
// 	if (str == "PASS")
// 		return PASS;
// 	if (str == "NICK")
// 		return NICK;
// 	if (str == "USER")
// 		return USER;
// 	if (str == "QUIT")
// 		return QUIT;
// 	if (str == "PING")
// 		return PING;
// 	if (str == "PONG")
// 		return PONG;

// 	// Messaging
// 	if (str == "PRIVMSG")
// 		return PRIVMSG;
// 	if (str == "NOTICE")
// 		return NOTICE;

// 	// Channel management
// 	if (str == "JOIN")
// 		return JOIN;
// 	if (str == "PART")
// 		return PART;
// 	if (str == "TOPIC")
// 		return TOPIC;
// 	if (str == "NAMES")
// 		return NAMES;
// 	if (str == "LIST")
// 		return LIST;
// 	if (str == "INVITE")
// 		return INVITE;
// 	if (str == "KICK")
// 		return KICK;

// 	// Channel modes
// 	if (str == "MODE")
// 		return MODE;

// 	// User information
// 	if (str == "AWAY")
// 		return AWAY;
// 	if (str == "WHO")
// 		return WHO;
// 	if (str == "WHOIS")
// 		return WHOIS;
// 	if (str == "WHOWAS")
// 		return WHOWAS;

// 	// Server information
// 	if (str == "MOTD")
// 		return MOTD;
// 	if (str == "VERSION")
// 		return VERSION;
// 	if (str == "TIME")
// 		return TIME;
// 	if (str == "ADMIN")
// 		return ADMIN;
// 	if (str == "INFO")
// 		return INFO;

// 	// Operator commands
// 	if (str == "OPER")
// 		return OPER;
// 	if (str == "KILL")
// 		return KILL;
// 	if (str == "RESTART")
// 		return RESTART;
// 	if (str == "DIE")
// 		return DIE;

// 	// Other
// 	if (str == "USERHOST")
// 		return USERHOST;
// 	if (str == "ISON")
// 		return ISON;
// 	if (str == "ERROR")
// 		return ERROR;

// 	throw std::invalid_argument("Unknown command (" + str + ")");
// }



// std::string commandTypeToString(const CommandType& token)
// {
// 	switch (token)
// 	{
// 		// Connection / Registration
// 		case PASS:
// 			return "PASS";
// 		case NICK:
// 			return "NICK";
// 		case USER:
// 			return "USER";
// 		case QUIT:
// 			return "QUIT";
// 		case PING:
// 			return "PING";
// 		case PONG:
// 			return "PONG";

// 		// Messaging
// 		case PRIVMSG:
// 			return "PRIVMSG";
// 		case NOTICE:
// 			return "NOTICE";

// 		// Channel management
// 		case JOIN:
// 			return "JOIN";
// 		case PART:
// 			return "PART";
// 		case TOPIC:
// 			return "TOPIC";
// 		case NAMES:
// 			return "NAMES";
// 		case LIST:
// 			return "LIST";
// 		case INVITE:
// 			return "INVITE";
// 		case KICK:
// 			return "KICK";

// 		// Channel modes
// 		case MODE:
// 			return "MODE";

// 		// User information
// 		case AWAY:
// 			return "AWAY";
// 		case WHO:
// 			return "WHO";
// 		case WHOIS:
// 			return "WHOIS";
// 		case WHOWAS:
// 			return "WHOWAS";

// 		// Server information
// 		case MOTD:
// 			return "MOTD";
// 		case VERSION:
// 			return "VERSION";
// 		case TIME:
// 			return "TIME";
// 		case ADMIN:
// 			return "ADMIN";
// 		case INFO:
// 			return "INFO";

// 		// Operator commands
// 		case OPER:
// 			return "OPER";
// 		case KILL:
// 			return "KILL";
// 		case RESTART:
// 			return "RESTART";
// 		case DIE:
// 			return "DIE";

// 		// Other
// 		case USERHOST:
// 			return "USERHOST";
// 		case ISON:
// 			return "ISON";
// 		case ERROR:
// 			return "ERROR";

// 		default:
// 			throw std::invalid_argument("Unknown command type");
// 	}
// }
