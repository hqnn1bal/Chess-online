#include "Session.h"

void Session::start()
{
	this->send(this->game.get()->to_string_board());
	this->do_read();
}

void Session::do_read()
{
	auto self = this->shared_from_this();

	this->socket.async_read_some(boost::asio::buffer(this->data, 128),
		[this, self](boost::system::error_code e, std::size_t size) {
			if (!e) {
				data[size] = '\0';
				int fx, fy, tx, ty;
				if (sscanf(data, "%d %d %d %d", &fx, &fy, &tx, &ty) == 4) {
					if (this->game->make_move(fx, fy, tx, ty)) {
						this->send_turn(this->game.get()->to_string_board());
					}
					else {
						this->send(std::string("invalid\n"));
					}
				}
				this->do_read();
			}
		}
		);
}

void Session::send(const std::string& msg)
{
	auto self = this->shared_from_this();

	std::shared_ptr<std::string> copy_msg = std::make_shared<std::string>(msg);

	boost::asio::async_write(socket, boost::asio::buffer(*copy_msg), [this, self, copy_msg](...) {});
}

void Session::send_turn(const std::string& msg)
{
	for (auto& p : this->players) {
		if (p) p->send(msg);
	}
}

