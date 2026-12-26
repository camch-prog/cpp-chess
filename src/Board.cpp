#include "Board.h"
#include "Rook.h"
#include "Pawn.h"
#include "Knight.h"
#include "Bishop.h"
#include "Queen.h"
#include "King.h"
#include <memory>
#include <iostream>
#include <utility>
#include <cmath>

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

void Board::setupInitialPosition()
{
    for (int row = 0; row < 8; row++)
    {
        for (int col = 0; col < 8; col++)
        {
            m_grid[row][col].reset();
        }
    }

    for (int col = 0; col < 8; col++)
    {
        placePiece({1, col}, std::make_unique<Pawn>(Color::Black));
        placePiece({6, col}, std::make_unique<Pawn>(Color::White));
    }

    setupBackRank(0, Color::Black);
    setupBackRank(7, Color::White);
}

void Board::setupBackRank(int row, Color color)
{
    placePiece({row, 0}, std::make_unique<Rook>(color));
    placePiece({row, 7}, std::make_unique<Rook>(color));
    placePiece({row, 1}, std::make_unique<Knight>(color));
    placePiece({row, 6}, std::make_unique<Knight>(color));
    placePiece({row, 2}, std::make_unique<Bishop>(color));
    placePiece({row, 5}, std::make_unique<Bishop>(color));
    placePiece({row, 3}, std::make_unique<Queen>(color));
    placePiece({row, 4}, std::make_unique<King>(color));
}

bool Board::movePiece(const Position& from, const Position& to)
{
    if(!isLegalMove(from, to)) return false;
    
    m_grid[to.row][to.col] = std::move(m_grid[from.row][from.col]);

    return true;
}

bool Board::isPathClear(const Position& from, const Position& to) const
{
    int dRow = std::abs(from.row - to.row);
    int dCol = std::abs(from.col - to.col);

    if((!from.isValid() || !to.isValid()) || from == to || !(dRow == 0 || dCol == 0 || dRow == dCol)) return false;

    int rowStep = 0;
    int colStep = 0;

    if(to.row > from.row) rowStep = 1;
    else if(to.row < from.row) rowStep = -1;

    if(to.col > from.col) colStep = 1;
    else if(to.col < from.col) colStep = - 1;

    int row = from.row + rowStep;
    int col = from.col + colStep;

    while (row != to.row || col != to.col)
    {
        if(getPieceAt({row,col}) != nullptr) return false;
        row += rowStep;
        col += colStep;
    }
    return true;
}

std::optional<Position> Board::findKing(Color color) const
{
    for (int row = 0; row < 8; row ++)
    {
        for (int col = 0; col < 8; col ++)
        {
            if(m_grid[row][col] == nullptr) continue;
            if(m_grid[row][col]->getType() == PieceType::King && m_grid[row][col]->getColor() == color)
            {
                return Position{row, col};
            }
        }
    }
    return std::nullopt;
}

bool Board::isInCheck(Color kingColor) const
{
    std::optional<Position> kingPos = findKing(kingColor);

    if(kingPos == std::nullopt) return false;

    for (int row = 0; row < 8; row ++)
    {
        for (int col = 0; col < 8; col ++)
        {
            const Piece* piece = getPieceAt(Position{row, col});
            if ((piece != nullptr && piece->getColor() != kingColor) && piece->canMove({row,col}, *kingPos, *this))
            {
                return true;
            }
        }
    }
    return false;
}

bool Board::isLegalMove(const Position& from, const Position& to)
{
    // verify pos is valid, from!=too, Piece exists at from
    if (!from.isValid() || !to.isValid() || from == to || m_grid[from.row][from.col] == nullptr) return false;

    // verify no fiendly fire, moving piece can move
    const Piece* movingPiece = getPieceAt(from);
    const Piece* targetPiece = getPieceAt(to);
    if((targetPiece != nullptr && movingPiece->getColor() == targetPiece->getColor()) || !movingPiece->canMove(from, to, *this)) return false;

    // saving movingPiece color
    Color movingColor = movingPiece->getColor();

    // save to and move from
    std::unique_ptr<Piece> captured = std::move(m_grid[to.row][to.col]);
    m_grid[to.row][to.col] = std::move(m_grid[from.row][from.col]);

    // test if king is in check
    bool leavesKingInCheck = isInCheck(movingColor);
    
    // put back pieces
    m_grid[from.row][from.col] = std::move(m_grid[to.row][to.col]);
    m_grid[to.row][to.col] = std::move(captured);

    // return is king was in check or not 
    return !leavesKingInCheck;
}

bool Board::hasAnyLegalMove(Color color)
{
    for (int fromRow = 0; fromRow < 8; fromRow ++)
    {
        for (int fromCol = 0; fromCol < 8; fromCol ++)
        {
            const Piece* piece = getPieceAt(Position{fromRow,fromCol});
            if(piece == nullptr || piece->getColor() != color)
            {
                continue;
            }
            for (int toRow = 0; toRow < 8; toRow ++)
            {
                for (int toCol = 0; toCol < 8; toCol ++)
                {
                    if(isLegalMove({fromRow, fromCol}, {toRow, toCol}))return true;
                }
            }
        }
    }
    return false;
}

bool Board::needsPromotion(const Position& pos) const
{
    const Piece* piece = getPieceAt(pos);
    if (piece == nullptr) return false;
    bool isPawn = piece->getType() == PieceType::Pawn;
    bool whitePromotion = pos.row == 0 && piece->getColor() == Color::White;
    bool blackPromotion = pos.row == 7 && piece->getColor() == Color::Black;
    
    return (isPawn && (whitePromotion || blackPromotion));
}

void Board::promotePawn(const Position& pos, PieceType newType)
{
    if(!needsPromotion(pos)) return;

    Color color = getPieceAt(pos)->getColor();
    switch (newType) {
        case PieceType::Queen:
        placePiece(pos, std::make_unique<Queen>(color));
        break;

        case PieceType::Rook:
        placePiece(pos, std::make_unique<Rook>(color));
        break;

        case PieceType::Bishop:
        placePiece(pos, std::make_unique<Bishop>(color));
        break;

        case PieceType::Knight:
        placePiece(pos, std::make_unique<Knight>(color));
        break;

        default:
        placePiece(pos, std::make_unique<Queen>(color));
        break;
    }
}
