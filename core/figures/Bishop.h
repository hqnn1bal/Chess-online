#pragma once 
#include "../Piece.h"

class Bishop : virtual public Piece{
public:
	Bishop(Color c) : Piece(c) {};
	std::string get_symbol() const override;
	bool isValidMove(int fx, int fy, int tx, int ty, const Board& board) const override;
	std::unique_ptr<Piece> clone() const;
};