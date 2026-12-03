
#include "Channel.hpp"

Channel::Channel()
	: _password(),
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
