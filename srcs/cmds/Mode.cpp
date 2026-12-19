#include "Mode.hpp"

Mode::Mode(Client* client, std::string command, std::vector<std::string> tokens)
	: Command(client, command, tokens) {
}

Mode::Mode(const Mode& other)
	: Command(other) {
}

Mode& Mode::operator=(const Mode& other) {
	if (this != &other) {
		Command::operator=(other);
	}
	return *this;
}

Mode::~Mode() {
}

// Ajoute "+x" ou "-x" à la chaîne des modes réellement appliqués
static void recordMode(std::string& applied, char& lastSign, bool adding, char mode)
{
	const char sign = adding ? '+' : '-';

	if (sign != lastSign)
	{
		applied += sign;
		lastSign = sign;
	}
	applied += mode;
}

// Ajoute un argument à la liste des arguments appliqués ("secret 20 bob")
static void recordArg(std::string& args, const std::string& arg)
{
	if (!args.empty())
		args += " ";
	args += arg;
}

// syntax: MODE <target> [<modestring> [<mode arguments>...]]
//   MODE #chan            -> affiche les modes (324)
//   MODE #chan +it-l      -> change les modes (opérateur requis)
//   MODE #chan +k secret  -> modes avec argument
void Mode::execute(ClientManager& clientManager, ChannelManager& channelManager, std::vector<std::string> tokens)
{
	const std::string nick = _owner->getNickName();
	const int fd = _owner->getFd();

	if (tokens.empty())
	{
		response(ERR_NEEDMOREPARAMS(nick, "MODE"), fd);
		return;
	}

	const std::string& target = tokens[0];

	if (target.empty() || target[0] != '#')
	{
		if (target != nick)
		{
			if (clientManager.getClient(target))
				response(ERR_USERSDONTMATCH(nick), fd);
			else
				response(ERR_NOSUCHNICK(nick, target), fd);
			return;
		}
		if (tokens.size() == 1)
			response(RPL_UMODEIS(nick, "+"), fd);
		return;
	}

	Channel* channel = channelManager.findChannel(target);
	if (!channel)
	{
		response(ERR_NOSUCHCHANNEL(nick, target), fd);
		return;
	}

	if (tokens.size() == 1)
	{
		response(RPL_CHANNELMODEIS(nick, target, channel->getModeString()), fd);
		return;
	}

	const std::string& modes = tokens[1];

	// "MODE #chan b" : demande de liste des bans
	if (tokens.size() == 2 && (modes == "b" || modes == "+b"))
	{
		response(RPL_ENDOFBANLIST(nick, target), fd);
		return;
	}

	if (!channel->hasMember(fd))
	{
		response(ERR_NOTONCHANNEL(nick, target), fd);
		return;
	}
	if (!channel->isOperator(fd))
	{
		response(ERR_CHANOPRIVSNEEDED(nick, target), fd);
		return;
	}

	std::size_t argIndex = 2;      // prochain argument de mode à consommer
	bool adding = true;            // sans signe, on considère "+"
	char lastSign = 0;
	std::string applied;           // ex: "+it-l"
	std::string appliedArgs;       // ex: "secret bob"

	for (std::size_t i = 0; i < modes.size(); ++i)
	{
		const char c = modes[i];

		if (c == '+' || c == '-')
		{
			adding = (c == '+');
			continue;
		}

		// i t m n p s : simples drapeaux, sans argument
		if (Channel::isFlagMode(c))
		{
			if (channel->setFlag(c, adding))
				recordMode(applied, lastSign, adding, c);
		}

		// k : clé du channel
		else if (c == 'k')
		{
			if (adding)
			{
				if (argIndex >= tokens.size() || tokens[argIndex].empty())
				{
					response(ERR_NEEDMOREPARAMS(nick, "MODE"), fd);
					continue;
				}
				channel->setPassword(tokens[argIndex]);
				recordMode(applied, lastSign, true, 'k');
				recordArg(appliedArgs, tokens[argIndex]);
				++argIndex;
			}
			else
			{
				// "-k secret"
				if (argIndex < tokens.size() && tokens[argIndex] == channel->getPassword())
					++argIndex;
				if (channel->hasPassword())
				{
					channel->removePassword();
					recordMode(applied, lastSign, false, 'k');
					recordArg(appliedArgs, "*");
				}
			}
		}

		// l : limite de membres
		else if (c == 'l')
		{
			if (adding)
			{
				if (argIndex >= tokens.size())
				{
					response(ERR_NEEDMOREPARAMS(nick, "MODE"), fd);
					continue;
				}

				char* end = NULL;
				const long value = std::strtol(tokens[argIndex].c_str(), &end, 10);
				++argIndex;

				if (*end != '\0' || value <= 0 || value > 100000)
					continue;

				channel->setUserLimit(static_cast<int>(value));

				std::ostringstream oss;
				oss << value;
				recordMode(applied, lastSign, true, 'l');
				recordArg(appliedArgs, oss.str());
			}
			else if (channel->getUserLimit() > 0)
			{
				channel->setUserLimit(0);
				recordMode(applied, lastSign, false, 'l');
			}
		}

		// o et v : statut opérateur ou voice d'un membre
		else if (c == 'o' || c == 'v')
		{
			if (argIndex >= tokens.size())
			{
				response(ERR_NEEDMOREPARAMS(nick, "MODE"), fd);
				continue;
			}

			const std::string& targetNick = tokens[argIndex++];
			Client* targetClient = clientManager.getClient(targetNick);

			if (!targetClient)
			{
				response(ERR_NOSUCHNICK(nick, targetNick), fd);
				continue;
			}

			const int targetFd = targetClient->getFd();
			if (!channel->hasMember(targetFd))
			{
				response(ERR_USERNOTINCHANNEL(nick, targetNick, target), fd);
				continue;
			}

			bool changed = false;

			if (c == 'o')
			{
				if (adding && !channel->isOperator(targetFd))
				{
					channel->addOperator(targetFd);
					changed = true;
				}
				else if (!adding && channel->isOperator(targetFd))
				{
					channel->removeOperator(targetFd);
					changed = true;
				}
			}
			else
			{
				if (adding && !channel->isVoice(targetFd))
				{
					channel->addVoice(targetFd);
					changed = true;
				}
				else if (!adding && channel->isVoice(targetFd))
				{
					channel->removeVoice(targetFd);
					changed = true;
				}
			}

			if (changed)
			{
				recordMode(applied, lastSign, adding, c);
				recordArg(appliedArgs, targetClient->getNickName());
			}
		}

		// b : bans par masque (non gérés) : on consomme l'argument et on l'ignore
		else if (c == 'b')
		{
			if (argIndex < tokens.size())
				++argIndex;
			else
				response(RPL_ENDOFBANLIST(nick, target), fd);
		}

		else
			response(ERR_UNKNOWNMODE(nick, std::string(1, c)), fd);
	}

	if (!applied.empty())
		response(RPL_MODE(_owner->getPrefix(), target, applied, appliedArgs),
				channel->getMembers());
}