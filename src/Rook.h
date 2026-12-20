#pragma once
#include "Piece.h"

class Rook : public Piece
{
public:
    explicit Rook(Color color);

    PieceType getType() const override;
    char getSymbol() const override;
    bool canMove(const Position& from, const Position& to, const Board& board) const override;
};
