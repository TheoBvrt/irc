#ifndef FT_IRC_HPP
# define FT_IRC_HPP

# include <iostream>
# include <string>
# include <vector>
# include <map>
# include <list>
# include <algorithm>
# include <cstdlib>
# include <cstring>
# include <cstdio>
# include <cerrno>
# include <stdexcept>
# include <sys/socket.h>
# include <sys/types.h>
# include <netinet/in.h>
# include <arpa/inet.h>
# include <netdb.h>
# include <fcntl.h>
# include <poll.h>
# include <unistd.h>
# include <sstream>

enum CommandType {
	PRIVMSG,
	JOIN,
	TOPIC,
	NAMES,
	LIST,
	INVITE,
	KICK,
	NOTICE,
	AWAY
};

CommandType stringToCommandType(const std::string& string);
std::string commandTypeToString(const CommandType& token);

#endif