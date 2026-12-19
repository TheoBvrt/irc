#include "Channel.hpp"

static bool contains(const std::vector<int>& v, int fd)
{
	return std::find(v.begin(), v.end(), fd) != v.end();
}

static void eraseFd(std::vector<int>& v, int fd)
{
	v.erase(std::remove(v.begin(), v.end(), fd), v.end());
}

Channel::Channel(const std::string& name)
	: _password(),
	  _topic(),
	  _name(name),
	  _operators(),
	  _voice(),
	  _member(),
	  _bannedMember(),
	  _invited(),
	  _userLimits(0),
	  _p(false),
	  _s(false),
	  _i(false),
	  _m(false),
	  _n(false),
	  _t(false)
{
}

Channel::~Channel()
{
}

Channel::Channel(const Channel& other)
{
	*this = other;
}

Channel& Channel::operator=(const Channel& other)
{
	if (this != &other)
	{
		_password = other._password;
		_topic = other._topic;
		_name = other._name;

		_operators = other._operators;
		_voice = other._voice;
		_member = other._member;
		_bannedMember = other._bannedMember;
		_invited = other._invited;

		_userLimits = other._userLimits;

		_p = other._p;
		_s = other._s;
		_i = other._i;
		_m = other._m;
		_n = other._n;
		_t = other._t;
	}
	return (*this);
}

/* ---------------- nom / topic ---------------- */

const std::string& Channel::getName() const
{
	return _name;
}

const std::string& Channel::getTopic() const
{
	return _topic;
}

void Channel::setTopic(const std::string& topic)
{
	_topic = topic;
}

/* ---------------- membres ---------------- */

std::size_t Channel::getMemberCount() const
{
	return _member.size();
}

const std::vector<int>& Channel::getMembers() const
{
	return _member;
}

bool Channel::hasMember(int fd) const
{
	return contains(_member, fd);
}

bool Channel::addMember(int fd)
{
	if (contains(_member, fd))
		return false;
	_member.push_back(fd);
	return true;
}

void Channel::removeMember(int fd)
{
	eraseFd(_member, fd);
	eraseFd(_operators, fd);
	eraseFd(_voice, fd);
}

/* ---------------- operateurs ---------------- */

bool Channel::isOperator(int fd) const
{
	return contains(_operators, fd);
}

bool Channel::addOperator(int fd)
{
	if (contains(_operators, fd))
		return false;
	_operators.push_back(fd);
	return true;
}

void Channel::removeOperator(int fd)
{
	eraseFd(_operators, fd);
}

/* ---------------- voice ---------------- */

bool Channel::isVoice(int fd) const
{
	return contains(_voice, fd);
}

bool Channel::addVoice(int fd)
{
	if (contains(_voice, fd))
		return false;
	_voice.push_back(fd);
	return true;
}

void Channel::removeVoice(int fd)
{
	eraseFd(_voice, fd);
}

/* ---------------- invitations ---------------- */

bool Channel::isInvited(int fd) const
{
	return contains(_invited, fd);
}

void Channel::addInvite(int fd)
{
	if (!contains(_invited, fd))
		_invited.push_back(fd);
}

void Channel::removeInvite(int fd)
{
	eraseFd(_invited, fd);
}

/* ---------------- cle (+k) ---------------- */

bool Channel::hasPassword() const
{
	return !_password.empty();
}

bool Channel::checkPassword(const std::string& password) const
{
	return _password == password;
}

const std::string& Channel::getPassword() const
{
	return _password;
}

void Channel::setPassword(const std::string& password)
{
	_password = password;
}

void Channel::removePassword()
{
	_password.clear();
}

/* ---------------- limite (+l) ---------------- */

int Channel::getUserLimit() const
{
	return _userLimits;
}

void Channel::setUserLimit(int limit)
{
	_userLimits = limit;
}

/* ---------------- drapeaux ---------------- */

bool Channel::isFlagMode(char mode)
{
	return mode != '\0' && std::string("itmnps").find(mode) != std::string::npos;
}

bool Channel::setFlag(char mode, bool value)
{
	bool* flag = NULL;

	switch (mode)
	{
		case 'i': flag = &_i; break;
		case 't': flag = &_t; break;
		case 'm': flag = &_m; break;
		case 'n': flag = &_n; break;
		case 'p': flag = &_p; break;
		case 's': flag = &_s; break;
		default:
			return false;
	}

	if (*flag == value)
		return false;
	*flag = value;
	return true;
}

bool Channel::isInviteOnly() const
{
	return _i;
}

bool Channel::isTopicRestricted() const
{
	return _t;
}

bool Channel::isModerated() const
{
	return _m;
}

bool Channel::isNoExternal() const
{
	return _n;
}

std::string Channel::getModeString() const
{
	std::string modes = "+";
	std::string args;

	if (_i) modes += 'i';
	if (_t) modes += 't';
	if (_m) modes += 'm';
	if (_n) modes += 'n';
	if (_p) modes += 'p';
	if (_s) modes += 's';

	if (!_password.empty())
	{
		modes += 'k';
		args += " " + _password;
	}
	if (_userLimits > 0)
	{
		std::ostringstream oss;
		oss << _userLimits;
		modes += 'l';
		args += " " + oss.str();
	}
	return modes + args;
}