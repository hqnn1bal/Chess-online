#pragma once
#include <boost/asio.hpp>
#include "Game.h"
#include <array>

using tcp = boost::asio::ip::tcp;

class Session : public std::enable_shared_from_this<Session> {
private:
	tcp::socket socket;
	std::shared_ptr<Game> game;
	int playerId;
	std::array<std::shared_ptr<Session>, 2>& players;
	char data[128];
public:
	Session(tcp::socket& socket, std::shared_ptr<Game> g, int id, std::array<std::shared_ptr<Session>, 2>& pls)
		: socket(std::move(socket)), game(g), playerId(id), players(pls) {};
	void start();
	void do_read();
	void send(const std::string& msg);
	void send_turn(const std::string& msg);
};