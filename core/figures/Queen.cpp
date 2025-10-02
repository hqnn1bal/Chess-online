#include "Queen.h"
#include "../Board.h"

std::string Queen::get_symbol() const
{
	return (this->color == Color::WHITE) ? "Q" : "q";
}

bool Queen::isValidMove(int fx, int fy, int tx, int ty, const Board& board) const
{
	return Rook::isValidMove(fx, fy, tx, ty, board) || Bishop::isValidMove(fx, fy, tx, ty, board);
}

std::unique_ptr<Piece> Queen::clone() const
{
	return std::make_unique<Queen>(*this);
}


