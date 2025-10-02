#include "Server.h"
#include <boost/asio.hpp>

int main(int argc, char* argv[]) {
	if (argc < 2) {
		std::cerr << "Chess-server <port>\n";
		return 0;
	}
	else {
		try {
			boost::asio::io_context io;
			Server server(io, std::atoi(argv[1]));
			io.run();
		}
		catch (std::exception& e) {
			std::cerr << e.what() << '\n';
		}
	}
}