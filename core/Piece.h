#pragma once
#include<string>
#include<memory>

class Board;

enum Color {WHITE, BLACK};

class Piece {
protected:
	Color color;
public:
	Piece(Color c) : color(c) {};

	virtual ~Piece() = default;
	virtual bool isValidMove(int fx, int fy, int tx, int ty, const Board& board) const = 0;
	virtual std::string get_symbol() const = 0;
	virtual std::unique_ptr<Piece> clone() const = 0;
	inline Color get_color() { return this->color; }
};