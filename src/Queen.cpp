#include "Queen.h"

Queen::Queen(Color color) : Piece(color) 
{

}

PieceType Queen::getType() const
{
    return PieceType::Queen;
}

char Queen::getSymbol() const
{
    return (getColor() == Color::White) ? 'Q' : 'q';
}

bool Queen::canMove(const Position& , const Position& , const Board& ) const
{
    return false;
}
