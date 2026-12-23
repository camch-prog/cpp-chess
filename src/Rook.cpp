#include "Rook.h"
#include "Board.h"
#include <cmath>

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

bool Rook::canMove(const Position& from, const Position& to, const Board& board) const
{
    int dRow = std::abs(from.row - to.row);
    int dCol = std::abs(from.col - to.col);

    return (((dRow == 0 || dCol == 0) && from != to) && board.isPathClear(from,to));
}
