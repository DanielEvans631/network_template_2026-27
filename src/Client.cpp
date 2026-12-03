#include "Client.h"

void Client::connect()
{
	if (socket == nullptr)
	{
		socket = std::make_unique<sf::TcpSocket>();
		
	}
}

void Client::input()
{
}

void Client::run()
{
}
