#include "Rook.h"
#include "../Board.h"

std::string Rook::get_symbol() const
{
	return (this->color == Color::WHITE) ? "R" : "r";
}

bool Rook::isValidMove(int fx, int fy, int tx, int ty, const Board& board) const
{
	int dx = tx - fx;
	int dy = ty - fy;

	if (dx != 0 && dy != 0) return false;

	int stepX = (dx == 0 ? 0 : (dx > 0 ? 1 : -1));
	int stepY = (dy == 0 ? 0 : (dy > 0 ? 1 : -1));

	int x = fx + stepX;
	int y = fy + stepY;

	while (x != tx || y != ty) {
		if (board.get_piece(x, y) != nullptr) return false;
		x += stepX;
		y += stepY;
	}

	return true;
}

std::unique_ptr<Piece> Rook::clone() const
{
	return std::make_unique<Rook>(*this);
}


