#include "Client.hpp"
#include "Server.hpp"

Client::Client(const int fd)
{
	this->_fd = fd;
	this->_isRegistered = false;
	this->_isAuthentifcated = false;
	this->_isInvisible = false;
}

Client::~Client()
{
}

Client::Client(const Client& other)
{
	*this = other;
}

Client& Client::operator=(const Client& other)
{
	if (this != &other)
	{
		_fd = other._fd;
		_buffer = other._buffer;
		_nickName = other._nickName;
		_userName = other._userName;
		_realName = other._realName;
		_hostName = other._hostName;
		_ipAddress = other._ipAddress;
		_isInvisible = other._isInvisible;
		_isRegistered = other._isRegistered;
		_isAuthentifcated = other._isAuthentifcated;
	}
	return *this;
}

void Client::fillBuffer(const char buffer[1024], int bytesReceived) {
	this->_buffer.append(buffer, bytesReceived);

	size_t pos = this->_buffer.find("\r\n");
	while (pos != std::string::npos)
	{
		this->_commandsReady.push_back(this->_buffer.substr(0, pos));
		this->_buffer.erase(0, pos + 2);
		pos = this->_buffer.find("\r\n");
	}
}

int Client::getFd(void) const {
	return (this->_fd);
}

std::vector<std::string> Client::getCommandsReady() {
	std::vector<std::string> tmp = this->_commandsReady;
	this->_commandsReady.clear();
	return (tmp);
}


const std::string& Client::getBuffer() const {
	return this->_buffer;
}

const std::string& Client::getNickName() const {
	return this->_nickName;
}

const std::string& Client::getUserName() const {
	return this->_userName;
}

const std::string& Client::getRealName() const {
	return this->_realName;
}

const std::string& Client::getHostName() const {
	return this->_hostName;
}

const std::string& Client::getIpAddress() const {
	return this->_ipAddress;
}

bool Client::isInvisible() const {
	return this->_isInvisible;
}

bool Client::isRegistered() const {
	return this->_isRegistered;
}

bool Client::isAuthentificated() const {
	return this->_isAuthentifcated;
}




void Client::setBuffer(const std::string& buffer) {
	this->_buffer = buffer;
}

void Client::setNickName(const std::string& nickName) {
	this->_nickName = nickName;
}

void Client::setUserName(const std::string& userName) {
	this->_userName = userName;
}

void Client::setRealName(const std::string& realName) {
	this->_realName = realName;
}

void Client::setHostName(const std::string& hostName) {
	this->_hostName = hostName;
}

void Client::setIpAddress(const std::string& ipAddress) {
	this->_ipAddress = ipAddress;
}

void Client::setInvisible(bool invisible) {
	this->_isInvisible = invisible;
}

void Client::setRegistered(bool registered) {
	this->_isRegistered = registered;
}

void Client::setAuthentificated(bool authentificated) {
	this->_isAuthentifcated = authentificated;
}

const std::vector<std::string>& Client::getChannels() const
{
    return _channels;
}

bool Client::hasChannel(const std::string& name) const
{
    return std::find(_channels.begin(), _channels.end(), name)
           != _channels.end();
}

void Client::addChannel(const std::string& name)
{
    if (!hasChannel(name))
        _channels.push_back(name);
}

void Client::removeChannel(const std::string& name)
{
    std::vector<std::string>::iterator it =
        std::find(_channels.begin(), _channels.end(), name);

    if (it != _channels.end())
        _channels.erase(it);
}
std::string Client::getPrefix() const
{
    return _nickName + "!" + _userName + "@" + _hostName;
}
