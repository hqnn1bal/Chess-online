#include "Bishop.h"
#include "../Board.h"

std::string Bishop::get_symbol() const
{
	return (this->color == Color::WHITE) ? "B" : "b";
}

bool Bishop::isValidMove(int fx, int fy, int tx, int ty, const Board& board) const
{
    int dx = tx - fx;
    int dy = ty - fy;

    if (abs(dx) != abs(dy)) return false;

    int stepX = (dx > 0) ? 1 : -1;
    int stepY = (dy > 0) ? 1 : -1;

    int x = fx + stepX;
    int y = fy + stepY;

    while (x != tx && y != ty) {
        if (board.get_piece(x, y) != nullptr)
            return false;
        x += stepX;
        y += stepY;
    }

    return true;
}

std::unique_ptr<Piece> Bishop::clone() const
{
    return std::make_unique<Bishop>(*this);
}
