#pragma once 
#include "Rook.h"
#include "Bishop.h"

class Queen : public Rook, public Bishop  {
public:
	Queen(Color c) : Rook(c), Bishop(c), Piece(c) {};
	std::string get_symbol() const override;
	bool isValidMove(int fx, int fy, int tx, int ty, const Board& board) const override;
	std::unique_ptr<Piece> clone() const;
};