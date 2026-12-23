#include "Pawn.h"
#include "Board.h"
#include <cmath>

Pawn::Pawn(Color color) : Piece(color) 
{

}

PieceType Pawn::getType() const
{
    return PieceType::Pawn;
}

char Pawn::getSymbol() const
{
    return (getColor() == Color::White) ? 'P' : 'p';
}

bool Pawn::canMove(const Position& from , const Position& to, const Board& board) const
{
    int rowDiff = to.row - from.row;
    int colDiff = std::abs(from.col - to.col);

    int direction = 0;
    int startRow = 0;
    const Piece* target = board.getPieceAt(to);
    
    if(getColor() == Color::White)
    {
        direction = -1;
        startRow = 6;
    }
    else if(getColor() == Color::Black)
    {
        direction = 1;
        startRow = 1;
    }

    bool moveStraight = (colDiff == 0) && (target == nullptr);
    bool oneSquare = (rowDiff == direction) && moveStraight;
    bool twoSquare = (from.row == startRow) && (rowDiff == (2 * direction) && moveStraight) && board.isPathClear(from,to);
    bool diagonalCapture = ((colDiff == 1 && rowDiff == direction) && (target != nullptr) && (target->getColor() != getColor()));

    return (oneSquare || twoSquare || diagonalCapture);
}
