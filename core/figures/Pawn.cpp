#include "Pawn.h"
#include "../Board.h"

std::string Pawn::get_symbol() const
{
	return color == Color::WHITE ? "P" : "p";
}

bool Pawn::isValidMove(int fx, int fy, int tx, int ty, const Board& board) const
{
	int direction = (color == Color::WHITE) ? 1 : -1;
	if (tx == fx && (ty - fy) == direction) return true; 
	if (tx == fx && 
		(ty - fy) == 2 * direction && (board.get_piece(fx, fy + 1 * direction) == nullptr) &&
		((color == Color::WHITE && fy == 1) || (color == Color::BLACK && fy == 6))) {
		return true;
	}
	if ((tx - fx == 1 || tx - fx == -1) &&
		(ty - fy) == direction) {
		return true;
	}
	return false;
}

std::unique_ptr<Piece> Pawn::clone() const
{
	return std::make_unique<Pawn>(*this);
}
