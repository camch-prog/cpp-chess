#include "Knight.h"
#include <cmath>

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

bool Knight::canMove(const Position& from, const Position& to, const Board& ) const
{
    int dRow = std::abs(from.row - to.row);
    int dCol = std::abs(from.col - to.col);

    if((dRow == 2 && dCol == 1) || (dRow == 1 && dCol == 2)) return true;

    return false;
}
