#include "King.h"

King::King(Color color) : Piece(color) 
{

}

PieceType King::getType() const
{
    return PieceType::King;
}

char King::getSymbol() const
{
    return (getColor() == Color::White) ? 'K' : 'k';
}

bool King::canMove(const Position& , const Position& , const Board& ) const
{
    return false;
}
