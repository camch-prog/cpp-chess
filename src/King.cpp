#include "King.h"
#include <cmath>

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

bool King::canMove(const Position& from, const Position& to, const Board& ) const
{
    int dRow = std::abs(from.row - to.row);
    int dCol = std::abs(from.col - to.col);

    if(dRow <= 1 && dCol <= 1 && !(dRow == 0 && dCol == 0)) return true;

    return false;
}
