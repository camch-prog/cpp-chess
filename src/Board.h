#pragma once
#include <array>
#include <memory>
#include <optional>
#include "Piece.h"
#include "Types.h"

class Board
{
public:
    Board() = default;
    const Piece* getPieceAt(const Position& pos) const;
    void print() const;
    void placePiece(const Position& pos, std::unique_ptr<Piece> piece);
    void setupInitialPosition();
    bool movePiece(const Position& from, const Position& to);
    bool isPathClear(const Position& from, const Position& to) const;
    bool isInCheck(Color kingColor) const;
    bool isLegalMove(const Position& from, const Position& to);
    bool hasAnyLegalMove(Color color);
    bool needsPromotion(const Position& pos) const;
    void promotePawn(const Position& pos, PieceType newType);


private:
    std::array<std::array<std::unique_ptr<Piece>, 8>, 8> m_grid;
    std::optional<Position> findKing(Color color) const;
    void setupBackRank(int row, Color color);
};
