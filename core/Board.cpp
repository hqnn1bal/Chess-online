#include "Board.h"
#include <sstream>

Board::Board()
{
	this->grid.resize(8);
	for (auto& row : grid) {
		row.resize(8);
	}
}

Board::Board(const Board& other)
{
	this->grid = other.grid;
}

Board& Board::operator=(const Board& other)
{
	if (this == &other) return *this;

	this->grid = other.grid;

	return *this;
}

void Board::place_piece(int x, int y, std::unique_ptr<Piece> piece)
{
	//std::cout << "Placing piece at x=" << x << ", y=" << y << "\n";
	if (x >= 8 || x < 0 || y >= 8 || y < 0) throw std::runtime_error("x,y boundary from 0 to 8");
	//std::lock_guard<std::mutex> lock(this->mtx);
	this->grid[y][x].set_piece(std::move(piece));
}

Piece* Board::get_piece(int x, int y) const
{
	if (x >= 8 || x < 0 || y >= 8 || y < 0) throw std::runtime_error("x,y boundary from 0 to 8");
	//std::lock_guard<std::mutex> lock(this->mtx);
	return this->grid[y][x].get_piece();
}

void Board::move_piece(int fx, int fy, int tx, int ty)
{

	//std::cout << this->grid[fy][fx].get_symbol() << '\n';

	std::unique_ptr<Piece> movingPiece = this->grid[fy][fx].remove_piece();

	//std::cout << "removed" + movingPiece.get()->get_symbol() + "from" + std::to_string(fx) + std::to_string(fy);

	this->grid[ty][tx].remove_piece();

	this->grid[ty][tx].set_piece(std::move(movingPiece));
}

void Board::print() 
{
	//std::lock_guard<std::mutex> lock(mtx);

	std::string nums = "87654321";

	int i = 0;

	for (int y = 7; y >= 0; --y) {
		for (int x = 0; x <= 8; ++x) {
			if (x == 8) {
				std::cout << nums[i] << " "; ++i;
				continue;
			}
			std::cout << grid[y][x].get_symbol() << " ";
		}
		std::cout << "\n";
	}
	std::string alphabet = "a b c d e f g h ";
	std::cout << alphabet;
	std::cout << "\n";
}

std::string Board::to_string() const
{
	std::ostringstream oss;

	std::string nums = "87654321";

	int i = 0;

	for (int y = 7; y >= 0; --y) {
		for (int x = 0; x <= 8; ++x) {
			if (x == 8) {
				oss << nums[i] << " "; ++i;
				continue;
			}
			oss << grid[y][x].get_symbol() << " ";
		}
		oss << "\n";
	}
	std::string alphabet = "a b c d e f g h ";
	oss << alphabet;
	oss << "\n";

	return oss.str();
}
