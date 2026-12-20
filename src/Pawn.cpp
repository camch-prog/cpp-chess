#include "Pawn.h"

Pawn::Pawn(Color color) : Piece(color) 
{

}

PieceType Pawn::getType() const
{
    return PieceType::Pawn;
}

char Pawn::getSymbol() const
{
    return (getColor() == Color::White) ? 'P' : 'p';
}

bool Pawn::canMove(const Position& , const Position& , const Board& ) const
{
    return false;
}
