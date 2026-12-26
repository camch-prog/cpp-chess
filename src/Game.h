#pragma once
#include "Board.h"
#include "Types.h"
#include <optional>
#include <string>

class Game
{
public:
    Game();
    void run();
private:
    Board m_board;
    Color m_currentTurn = Color::White;
    std::optional<Position> parsePosition(const std::string& input) const;
    void switchTurn();
    PieceType askPromotionChoice() const;
};
