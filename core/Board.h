#pragma once
#include"Cell.h"
#include<vector>
#include<iostream>
#include<mutex>

class Board {
private:
	std::vector<std::vector<Cell>> grid;
	//std::mutex mtx;
public:
	Board();
	Board(const Board& other);
	Board& operator=(const Board& other);
	void place_piece(int x, int y, std::unique_ptr<Piece> piece);
	Piece* get_piece(int x, int y) const ;
	void move_piece(int fx, int fy, int tx, int ty);
	void print();
	std::string to_string() const;
};