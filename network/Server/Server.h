#pragma once
#include<boost/asio.hpp>
#include "Session.h"
#include <array>

using tcp = boost::asio::ip::tcp;

class Server {
private:
	tcp::acceptor acceptor;
	std::array<std::shared_ptr<Session>, 2> players;
	std::shared_ptr<Game> game;
	int connected = 0;
public:
	Server(boost::asio::io_context& io, short port);

	void do_accept();

};
