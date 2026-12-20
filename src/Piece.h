#pragma once
#include "Types.h"

class Board;

class Piece
{
public:
    explicit Piece(Color color);

    virtual ~Piece() = default;

    Color getColor() const;

    virtual PieceType getType() const = 0;
    virtual char getSymbol() const = 0;
    virtual bool canMove(const Position& from, const Position& to, const Board& board) const = 0;

private:
    Color m_color;
};
