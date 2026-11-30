#include "ft_irc.hpp"

CommandType stringToCommandType(const std::string& str)
{
	if (str == "PRIVMSG")
		return PRIVMSG;
	if (str == "JOIN")
		return JOIN;
	if (str == "TOPIC")
		return TOPIC;
	if (str == "NAMES")
		return NAMES;
	if (str == "LIST")
		return LIST;
	if (str == "INVITE")
		return INVITE;
	if (str == "KICK")
		return KICK;
	if (str == "NOTICE")
		return NOTICE;
	if (str == "AWAY")
		return AWAY;

	throw std::invalid_argument("Unknown command");
}

std::string commandTypeToString(const CommandType& token)
{
	switch (token)
	{
		case PRIVMSG:
			return "PRIVMSG";
		case JOIN:
			return "JOIN";
		case TOPIC:
			return "TOPIC";
		case NAMES:
			return "NAMES";
		case LIST:
			return "LIST";
		case INVITE:
			return "INVITE";
		case KICK:
			return "KICK";
		case NOTICE:
			return "NOTICE";
		case AWAY:
			return "AWAY";
		default:
			throw std::invalid_argument("Unknown command type");
	}
}