#include "Rook.h"

Rook::Rook(Color color) : Piece(color) 
{

}

PieceType Rook::getType() const
{
    return PieceType::Rook;
}

char Rook::getSymbol() const
{
    return (getColor() == Color::White) ? 'R' : 'r';
}

bool Rook::canMove(const Position& , const Position& , const Board& ) const
{
    return false;
}
