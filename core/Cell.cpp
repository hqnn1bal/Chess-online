#include "Cell.h"
#include <iostream>

Cell::Cell(const Cell& other)
{
	if (other.piece) this->piece = other.piece->clone();
}

Cell& Cell::operator=(const Cell& other)
{
	if (this == &other) return *this;

	this->piece.reset();

	if (other.piece) this->piece = other.piece->clone();

	return *this;

}

void Cell::set_piece(std::unique_ptr<Piece> piece)
{
	this->piece = std::move(piece);
}

Piece* Cell::get_piece() const
{
	return this->piece.get();
}

bool Cell::is_empty() const
{
	return !piece;
}

std::string Cell::get_symbol() const
{
	return piece ? this->piece.get()->get_symbol() : std::string(".");
}

std::unique_ptr<Piece> Cell::remove_piece()
{
	return std::move(this->piece);
}

