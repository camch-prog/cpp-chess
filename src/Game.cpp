#include "Game.h"
#include <iostream>

Game::Game()
{
    m_board.setupInitialPosition();
}

void Game::switchTurn()
{
    if(m_currentTurn == Color::White)
    {
        m_currentTurn = Color::Black;
    }

    m_currentTurn = Color::White;
}

std::optional<Position> Game::parsePosition(const std::string& input) const
{
    if(input.length() != 2)
    {
        return std::nullopt;
    }

    int col = input[0] - 'a';
    int row = '8' - input[1];

    Position pos = Position{row,col};
    if(!pos.isValid())
    {
        return std::nullopt;
    }
    return pos;
}

void Game::run()
{
    while (true)
    {
        m_board.print();

        std::string color = (m_currentTurn == Color::White)? "Blanc" : "Noir";

        std::cout << "C'est le tour des " << color << '\n' << "Entrez la position de la piece que vous voulez déplacer ou entrez 'quit' pour quitter :";

        std::string fromStr; 

        std::cin >> fromStr;

        if(fromStr == "quit" || parsePosition(fromStr) == std::nullopt)
        {

        }

        std::cout << "Entrez la position ";
        

    }
}
