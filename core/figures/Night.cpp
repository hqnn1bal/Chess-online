#include "Night.h"
#include "../Board.h"

std::string Night::get_symbol() const
{
	return (this->color == Color::WHITE) ? "N" : "n";
}

bool Night::isValidMove(int fx, int fy, int tx, int ty, const Board& board) const
{
	int dx = abs(tx - fx);
	int dy = abs(ty - fy);

	if (!((dx == 2 && dy == 1) || (dx == 1 && dy == 2))) return false;

	return true;
}

std::unique_ptr<Piece> Night::clone() const
{
	return std::make_unique<Night>(*this);
}
