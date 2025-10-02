#include "King.h"
#include "../Board.h"

std::string King::get_symbol() const
{
	return (this->color == Color::WHITE) ? "K" : "k";
}

bool King::isValidMove(int fx, int fy, int tx, int ty, const Board& board) const
{
    int dx = abs(tx - fx);
    int dy = abs(ty - fy);

    if (dx > 1 || dy > 1) return false;

    return true;
}

std::unique_ptr<Piece> King::clone() const
{
    return std::make_unique<King>(*this);
}
