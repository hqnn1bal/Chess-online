#include<boost/asio.hpp>
#include<iostream>
#include<thread>

using tcp = boost::asio::ip::tcp;

std::string alphabet = "abcdefgh";

int main(int argc, char** argv) {
	if (argc < 3) {
		std::cout << "Chess-client <ip> <port>\n";
		return 0;
	}
	else {
		try {
			boost::asio::io_context io;
			tcp::resolver resolver(io);
			auto endpoints = resolver.resolve(argv[1], argv[2]);
			tcp::socket socket(io);
			boost::asio::connect(socket, endpoints);

			std::thread reader([&]() {
				while (1) {
					char buff[1024];
					boost::system::error_code e;
					auto len = socket.read_some(boost::asio::buffer(buff), e);
					if (e) break;
					std::string msg(buff, len);
					std::cout << msg << '\n';
				}
				});

			while (1) {
				auto get_coord = []() -> std::vector<int> {
					std::string fromS = "";
					std::string toS = "";
					auto extract = [](const std::string& str) -> std::pair<int, int> {
						int a, b;
						if (!std::isalpha(str[0])) { return { -1, -1 }; }
						else {
							char c = str[0];
							if (alphabet.find(c) != std::string::npos) a = alphabet.find(c);
							else return { -1, -1 };
						}
						if (!std::isdigit(str[1])) { return { -1, -1 }; }
						else {
							b = static_cast<int>(str[1] - '0') - 1;
							if (b > 7 || b < 0) return { -1, -1 };
						}
						return { a, b };
						};
					std::pair<int, int> from{};
					while (1) {
						std::cout << "From:\n";
						std::getline(std::cin, fromS);
						from = extract(fromS);
						if (from == std::pair<int, int>(-1, -1)) {
							std::cout << "Incorrect turn!\n";
							continue;
						}
						else break;
					}
					std::pair<int, int> to;
					while (1) {
						std::cout << "To\n";
						std::getline(std::cin, toS);
						to = extract(toS);
						if (to == std::pair<int, int>(-1, -1)) {
							std::cout << "Incorrect turn!\n";
							continue;
						}
						else break;
					}
					std::cout << '\n';
					return std::vector<int>{from.first, from.second, to.first, to.second};
					};
				auto turn = get_coord();
				std::string msg = std::to_string(turn[0]) + " " +
					std::to_string(turn[1]) + " " +
					std::to_string(turn[2]) + " " +
					std::to_string(turn[3]) + " ";
				boost::asio::write(socket, boost::asio::buffer(msg));
 			}
			reader.join();
		}
		catch (std::exception& e) {
			std::cerr << e.what() << '\n';
		}
	}
}