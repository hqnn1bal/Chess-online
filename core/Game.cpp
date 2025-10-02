#include "Game.h"
#include <sstream>

std::string alphabet = "abcdefgh";

Game::Game(const std::string& whiteName, const std::string& blackName) : whitePlayer(std::make_unique<Player>(whiteName, Color::WHITE)),
blackPlayer(std::make_unique<Player>(blackName, Color::BLACK)), turn(Color::WHITE) {
	for (int i = 0; i < 8; ++i) {
		this->board.place_piece(i, 1, std::make_unique<Pawn>(Color::WHITE));
		this->board.place_piece(i, 6, std::make_unique<Pawn>(Color::BLACK));
	}
	this->board.place_piece(0, 0, std::make_unique<Rook>(Color::WHITE));
	this->board.place_piece(7, 0, std::make_unique<Rook>(Color::WHITE));
	this->board.place_piece(0, 7, std::make_unique<Rook>(Color::BLACK));
	this->board.place_piece(7, 7, std::make_unique<Rook>(Color::BLACK));
	this->board.place_piece(1, 0, std::make_unique<Night>(Color::WHITE));
	this->board.place_piece(6, 0, std::make_unique<Night>(Color::WHITE));
	this->board.place_piece(1, 7, std::make_unique<Night>(Color::BLACK));
	this->board.place_piece(6, 7, std::make_unique<Night>(Color::BLACK));
	this->board.place_piece(2, 0, std::make_unique<Bishop>(Color::WHITE));
	this->board.place_piece(5, 0, std::make_unique<Bishop>(Color::WHITE));
	this->board.place_piece(2, 7, std::make_unique<Bishop>(Color::BLACK));
	this->board.place_piece(5, 7, std::make_unique<Bishop>(Color::BLACK));
	this->board.place_piece(3, 0, std::make_unique<Queen>(Color::WHITE));
	this->board.place_piece(3, 7, std::make_unique<Queen>(Color::BLACK));
	this->board.place_piece(4, 0, std::make_unique<King>(Color::WHITE));
	this->board.place_piece(4, 7, std::make_unique<King>(Color::BLACK));
}

void Game::print_board() 
{
	this->board.print();
}

std::string Game::to_string_board()
{
	return this->board.to_string();
}

bool Game::make_move(int fx, int fy, int tx, int ty)
{
	Piece* piece = this->board.get_piece(fx, fy);

	if (!piece) return false;
	if (piece->get_color() != this->turn) return false;
	if (this->board.get_piece(tx, ty) != nullptr 
		&& (this->board.get_piece(tx, ty)->get_color() == piece->get_color())) return false;
	if (!piece->isValidMove(fx, fy, tx, ty, this->board)) return false;

	Board copy = this->board;

	copy.move_piece(fx, fy, tx, ty);

	if (this->is_check(piece->get_color(), copy)) { std::cout << "You are under check!\n"; return false; }

	this->board.move_piece(fx, fy, tx, ty);
	turn = (turn == Color::WHITE) ? Color::BLACK : Color::WHITE;
	return true;
}

bool Game::is_check(Color color, Board& board)
{
	int kingX = -1, kingY = -1;

	for (int y = 0; y < 8; ++y) {
		for (int x = 0; x < 8; ++x) {
			auto p = board.get_piece(x, y);
			if (p && p->get_color() == color && p->get_symbol() == (color == Color::WHITE ? "K" : "k")) {
				kingX = x;
				kingY = y;
				break;
			}
		}
	}

	for (int y = 0; y < 8; ++y) {
		for (int x = 0; x < 8; ++x) {
			auto p = board.get_piece(x, y);
			if (p && p->get_color() != color) {
				if (p->isValidMove(x, y, kingX, kingY, board)) return true;
			}
		}
	}

	return false;
}

bool Game::is_move_left(Color color)
{
	for (int y = 0; y < 8; ++y) {
		for (int x = 0; x < 8; ++x) {
			auto p = this->board.get_piece(x, y);
			if (p && p->get_color() == color) {
				for (int ty = 0; ty < 8; ++ty) {
					for (int tx = 0; tx < 8; ++tx) {
						if (x == tx && y == ty) continue;
						if (p->isValidMove(x, y, tx, ty, this->board)) {
							Board copy = this->board;

							copy.move_piece(x, y, tx, ty);

							if (!this->is_check(color, copy)) return true;
						}
					}
				}
			}
		}
	}
	return false;
}

void Game::start_game()
{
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

	int turnNumber = 1;

	while (1) {
		this->print_board();
		std::cout << "Turn" + std::to_string(turnNumber) + std::string(":\n");
		while (1) {
			std::vector<int> turn{};
			turn = get_coord();
			bool right = this->make_move(turn[0], turn[1], turn[2], turn[3]);
			if (right) {
				break;
			}
			else {
				std::cout << "Please enter a correct turn.\n";
			}
		}
		turnNumber++;

		if (this->is_check(this->get_turn(), this->board)) {
			Color next = (this->get_turn() == Color::WHITE) ? Color::BLACK : Color::WHITE;
			if (!this->is_move_left(next)) {
				std::cout << "Checkmate:" << ((this->get_turn() == Color::WHITE) ? "White" : "Black") << " wins!\n";
				break;
			}
			else {
				std::cout << "Check!\n";
			}
		}
		else {
			if (!this->is_move_left(this->get_turn())) {
				std::cout << "Stalemate!\n";
				break;
			}
		}
	}

}

Color Game::get_turn()
{
	return this->turn;
}


