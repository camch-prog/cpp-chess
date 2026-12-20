#pragma once
#include "Piece.h"

class Bishop : public Piece
{
public:
    explicit Bishop(Color color);

    PieceType getType() const override;
    char getSymbol() const override;
    bool canMove(const Position& from, const Position& to, const Board& board) const override;
};
