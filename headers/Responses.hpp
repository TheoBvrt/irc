#ifndef RESPONSES_HPP
# define RESPONSES_HPP

# include <string>

# define SERVER_NAME "irc.42lausanne.com"
# define CRLF        "\r\n"

/*
Regles :
- Chaque fonction renvoie une ligne terminée par \r\n.
- "nick"   = pseudo du destinataire (ou "*" s'il n'en a pas encore).
- "prefix" = nick!user@host de l'emetteur (Client::getPrefix(), SANS le ':').
*/
inline std::string numeric(const std::string& code,
		const std::string& target,
		const std::string& params)
{
	return ":" SERVER_NAME " " + code + " " + target + " " + params + CRLF;
}

inline std::string ERR_NOTREGISTERED(const std::string& nick)
{ return numeric("451", nick, ":You have not registered"); }

inline std::string ERR_ALREADYREGISTERED(const std::string& nick)
{ return numeric("462", nick, ":You may not reregister"); }

inline std::string ERR_PASSWDMISMATCH(const std::string& nick)
{ return numeric("464", nick, ":Password incorrect"); }

inline std::string ERR_NONICKNAMEGIVEN(const std::string& nick)
{ return numeric("431", nick, ":No nickname given"); }

inline std::string ERR_ERRONEUSNICKNAME(const std::string& nick, const std::string& bad)
{ return numeric("432", nick, bad + " :Wrong nickname"); }

inline std::string ERR_NICKNAMEINUSE(const std::string& nick, const std::string& wanted)
{ return numeric("433", nick, wanted + " :Nickname is already in use"); }

inline std::string ERR_UNKNOWNCOMMAND(const std::string& nick, const std::string& cmd)
{ return numeric("421", nick, cmd + " :Unknown command"); }

inline std::string ERR_NEEDMOREPARAMS(const std::string& nick, const std::string& cmd)
{ return numeric("461", nick, cmd + " :Not enough parameters"); }

// PING and PONG cmd
inline std::string ERR_NOORIGIN(const std::string& nick)
{ return numeric("409", nick, ":No origin specified"); }

inline std::string ERR_NOSUCHNICK(const std::string& nick, const std::string& target)
{ return numeric("401", nick, target + " :No such nick/channel"); }

inline std::string ERR_NORECIPIENT(const std::string& nick, const std::string& cmd)
{ return numeric("411", nick, ":No recipient given (" + cmd + ")"); }

inline std::string ERR_NOTEXTTOSEND(const std::string& nick)
{ return numeric("412", nick, ":No text to send"); }

inline std::string ERR_CANNOTSENDTOCHAN(const std::string& nick, const std::string& channel)
{ return numeric("404", nick, channel + " :Cannot send to channel"); }

inline std::string ERR_NOSUCHCHANNEL(const std::string& nick, const std::string& channel)
{ return numeric("403", nick, channel + " :No such channel"); }

inline std::string ERR_USERNOTINCHANNEL(const std::string& nick, const std::string& target, const std::string& channel)
{ return numeric("441", nick, target + " " + channel + " :Is not on that channel"); }

inline std::string ERR_NOTONCHANNEL(const std::string& nick, const std::string& channel)
{ return numeric("442", nick, channel + " :You're not on that channel"); }

inline std::string ERR_USERONCHANNEL(const std::string& nick, const std::string& target, const std::string& channel)
{ return numeric("443", nick, target + " " + channel + " :Is already on channel"); }

inline std::string ERR_CHANNELISFULL(const std::string& nick, const std::string& channel)
{ return numeric("471", nick, channel + " :Cannot join channel (+l and is already full)"); }

inline std::string ERR_UNKNOWNMODE(const std::string& nick, const std::string& modeChar)
{ return numeric("472", nick, modeChar + " :is unknown mode char to me"); }

inline std::string ERR_INVITEONLYCHAN(const std::string& nick, const std::string& channel)
{ return numeric("473", nick, channel + " :Cannot join channel (invite only without an invitation)"); }

inline std::string ERR_BANNEDFROMCHAN(const std::string& nick, const std::string& channel)
{ return numeric("474", nick, channel + " :Cannot join channel (user is banned from)"); }

inline std::string ERR_BADCHANNELKEY(const std::string& nick, const std::string& channel)
{ return numeric("475", nick, channel + " :Cannot join channel (wrong key)"); }

inline std::string ERR_BADCHANMASK(const std::string& nick, const std::string& channel)
{ return numeric("476", nick, channel + " :Bad channel mask"); }

inline std::string ERR_CHANOPRIVSNEEDED(const std::string& nick, const std::string& channel)
{ return numeric("482", nick, channel + " :You're not channel operator"); }

// --- réponses ---

inline std::string RPL_WELCOME(const std::string& nick, const std::string& prefix)
{ return numeric("001", nick, ":Welcome to the Internet Relay Network " + prefix); }

inline std::string RPL_YOURHOST(const std::string& nick)
{ return numeric("002", nick, ":Your host is " SERVER_NAME); }

inline std::string RPL_CREATED(const std::string& nick)
{ return numeric("003", nick, ":This server was created today"); }

inline std::string RPL_MYINFO(const std::string& nick)
{ return numeric("004", nick, SERVER_NAME " 1.0 i biklmnopstv"); }

inline std::string RPL_CHANNELMODEIS(const std::string& nick, const std::string& channel, const std::string& modes)
{ return numeric("324", nick, channel + " " + modes); }

inline std::string RPL_NOTOPIC(const std::string& nick, const std::string& channel)
{ return numeric("331", nick, channel + " :No topic is set"); }

inline std::string RPL_TOPIC(const std::string& nick, const std::string& channel, const std::string& topic)
{ return numeric("332", nick, channel + " :" + topic); }

inline std::string RPL_INVITING(const std::string& nick, const std::string& target, const std::string& channel)
{ return numeric("341", nick, target + " " + channel); }

inline std::string RPL_NAMREPLY(const std::string& nick, const std::string& channel, const std::string& users)
{ return numeric("353", nick, "= " + channel + " :" + users); }

inline std::string RPL_ENDOFNAMES(const std::string& nick, const std::string& channel)
{ return numeric("366", nick, channel + " :End of names list."); }

inline std::string RPL_JOIN(const std::string& prefix, const std::string& channel)
{ return ":" + prefix + " JOIN " + channel + CRLF; }

inline std::string RPL_PART(const std::string& prefix, const std::string& channel, const std::string& reason)
{
	std::string msg = ":" + prefix + " PART " + channel;
	if (!reason.empty())
		msg += " :" + reason;
	return msg + CRLF;
}

inline std::string RPL_PRIVMSG(const std::string& prefix, const std::string& target, const std::string& message)
{ return ":" + prefix + " PRIVMSG " + target + " :" + message + CRLF; }

inline std::string RPL_NOTICE(const std::string& prefix, const std::string& target, const std::string& message)
{ return ":" + prefix + " NOTICE " + target + " :" + message + CRLF; }

inline std::string RPL_KICK(const std::string& prefix, const std::string& channel, const std::string& target, const std::string& reason)
{ return ":" + prefix + " KICK " + channel + " " + target + " :" + reason + CRLF; }

inline std::string RPL_NICK(const std::string& oldPrefix, const std::string& newNick)
{ return ":" + oldPrefix + " NICK :" + newNick + CRLF; }

inline std::string RPL_QUIT(const std::string& prefix, const std::string& message)
{ return ":" + prefix + " QUIT :" + message + CRLF; }

inline std::string RPL_TOPICCHANGE(const std::string& prefix, const std::string& channel, const std::string& topic)
{ return ":" + prefix + " TOPIC " + channel + " :" + topic + CRLF; }

inline std::string RPL_INVITE(const std::string& prefix, const std::string& target, const std::string& channel)
{ return ":" + prefix + " INVITE " + target + " " + channel + CRLF; }

inline std::string RPL_MODE(const std::string& prefix, const std::string& target, const std::string& modes, const std::string& args)
{
	std::string msg = ":" + prefix + " MODE " + target + " " + modes;
	if (!args.empty())
		msg += " " + args;
	return msg + CRLF;
}

// Reponse a un PING client : ":srv PONG srv :<token>"
inline std::string RPL_PING(const std::string& token)
{ return ":" SERVER_NAME " PONG " SERVER_NAME " :" + token + CRLF; }

// --- MODE ---

// "MODE <nick>" : modes utilisateur (non gérés) -> "+"
inline std::string RPL_UMODEIS(const std::string& nick, const std::string& modes)
{ return numeric("221", nick, modes); }

inline std::string RPL_ENDOFBANLIST(const std::string& nick, const std::string& channel)
{ return numeric("368", nick, channel + " :End of channel ban list"); }

inline std::string ERR_USERSDONTMATCH(const std::string& nick)
{ return numeric("502", nick, ":Cannot change mode for other users"); }


#endif