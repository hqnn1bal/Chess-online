#pragma once 
#include"Piece.h"
#include<memory>
#include<iostream>

class Cell {
private:
	std::unique_ptr<Piece> piece = nullptr;
public:
	Cell() = default;
	Cell(const Cell& other);
	Cell& operator=(const Cell& other);
	void set_piece(std::unique_ptr<Piece> piece);
	Piece* get_piece() const;
	bool is_empty() const;
	std::string get_symbol() const;
	std::unique_ptr<Piece> remove_piece();
};