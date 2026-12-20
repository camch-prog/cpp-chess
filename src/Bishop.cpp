#include "Bishop.h"

Bishop::Bishop(Color color) : Piece(color) 
{

}

PieceType Bishop::getType() const
{
    return PieceType::Bishop;
}

char Bishop::getSymbol() const
{
    return (getColor() == Color::White) ? 'B' : 'b';
}

bool Bishop::canMove(const Position& , const Position& , const Board& ) const
{
    return false;
}
