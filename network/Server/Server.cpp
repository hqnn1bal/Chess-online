#include "Server.h"

Server::Server(boost::asio::io_context& io, short port) :
	acceptor(io, tcp::endpoint(tcp::v4(), port)) {
	this->game = std::make_shared<Game>("A", "B");
	this->do_accept();
}
void Server::do_accept()
{
	this->acceptor.async_accept(
		[this](boost::system::error_code e, tcp::socket socket) {
			if (!e && this->connected < 2) {
				auto session = std::make_shared<Session>(
					std::move(socket), this->game, this->connected, this->players
				);
				this->players[this->connected] = session;
				this->connected++;
				session.get()->start();
			}
			if (this->connected < 2) this->do_accept();
		}
	);
};