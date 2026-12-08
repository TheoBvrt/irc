
#include "Channel.hpp"

Channel::Channel(const std::string& name)
    : _name(name),
      _password(),
      _topic(),
      _operators(),
      _voice(),
      _member(),
      _bannedMember(),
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
	: _password(other._password),
	  _topic(other._topic),
	  _operators(other._operators),
	  _voice(other._voice),
	  _member(other._member),
	  _bannedMember(other._bannedMember),
	  _userLimits(other._userLimits),
	  _p(other._p),
	  _s(other._s),
	  _i(other._i),
	  _m(other._m),
	  _n(other._n),
	  _t(other._t)
{
}

Channel& Channel::operator=(const Channel& other)
{
	if (this != &other)
	{
		_password = other._password;
		_topic = other._topic;

		_operators = other._operators;
		_voice = other._voice;
		_member = other._member;
		_bannedMember = other._bannedMember;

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

const std::string& Channel::getName() const
{
    return _name;
}

const std::string& Channel::getTopic() const
{
    return _topic;
}

bool Channel::hasPassword() const
{
    return !_password.empty();
}

bool Channel::checkPassword(const std::string& password) const
{
    return _password == password;
}

int Channel::getUserLimit() const
{
    return _userLimits;
}

std::size_t Channel::getMemberCount() const
{
    return _member.size();
}

bool Channel::hasMember(int fd) const
{
    return std::find(_member.begin(), _member.end(), fd) != _member.end();
}

bool Channel::addMember(int fd)
{
    if (hasMember(fd))
        return false;

    _member.push_back(fd);
    return true;
}

bool Channel::isOperator(int fd) const
{
    return std::find(_operators.begin(), _operators.end(), fd)
           != _operators.end();
}

bool Channel::addOperator(int fd)
{
    if (isOperator(fd))
        return false;

    _operators.push_back(fd);
    return true;
}

void Channel::removeOperator(int fd)
{
    std::vector<int>::iterator it =
        std::find(_operators.begin(), _operators.end(), fd);

    if (it != _operators.end())
        _operators.erase(it);
}

void Channel::removeMember(int fd)
{
    std::vector<int>::iterator it =
        std::find(_member.begin(), _member.end(), fd);

    if (it != _member.end())
        _member.erase(it);
}

const std::vector<int>& Channel::getMembers() const
{
    return _member;
}


