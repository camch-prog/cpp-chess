#include "Board.h"
#include <iostream>
#include <utility>

const Piece *Board::getPieceAt(const Position &pos) const
{
    if (!pos.isValid())
    {
        return nullptr;
    }
    return m_grid[pos.row][pos.col].get();
}

void Board::print() const
{
    for (int row = 0; row < 8; row++)
    {
        std::cout << 8 - row  << " " ;

        for (int col = 0; col < 8; col++)
        {
            const Piece* piece = getPieceAt({row,col});
            if(piece != nullptr)
            {
                std::cout << " " << piece->getSymbol() << " ";
            }
            else
            {
                std::cout << " . ";
            }
        }
        
        std::cout << '\n';
    }
    std::cout << "   a  b  c  d  e  f  g  h" << '\n';
}

void Board::placePiece(const Position& pos, std::unique_ptr<Piece> piece)
{
    if (!pos.isValid()) return;

    m_grid[pos.row][pos.col] = std::move(piece);
}
