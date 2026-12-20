#include "Knight.h"

Knight::Knight(Color color) : Piece(color) 
{

}

PieceType Knight::getType() const
{
    return PieceType::Knight;
}

char Knight::getSymbol() const
{
    return (getColor() == Color::White) ? 'N' : 'n';
}

bool Knight::canMove(const Position& , const Position& , const Board& ) const
{
    return false;
}
