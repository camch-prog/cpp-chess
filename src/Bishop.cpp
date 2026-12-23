#include "Bishop.h"
#include "Board.h"
#include <cmath>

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

bool Bishop::canMove(const Position& from, const Position& to, const Board& board) const
{
    int dRow = std::abs(from.row - to.row);
    int dCol = std::abs(from.col - to.col);

    return ((dRow == dCol && dRow > 0) && board.isPathClear(from,to));
}
