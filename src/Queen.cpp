#include "Queen.h"
#include "Board.h"
#include <cmath>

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

bool Queen::canMove(const Position& from, const Position& to, const Board& board) const
{
    int dRow = std::abs(from.row - to.row);
    int dCol = std::abs(from.col - to.col);

    bool isDiagonal = (dRow == dCol && dRow > 0);
    bool isStraight = ((dRow == 0 || dCol == 0 ) && from != to);

    return ((isDiagonal || isStraight) && board.isPathClear(from,to));
}
