#include "Game.h"
#include <iostream>

Game::Game()
{
    m_board.setupInitialPosition();
}

void Game::switchTurn()
{
    if (m_currentTurn == Color::White)
    {
        m_currentTurn = Color::Black;
    }
    else
    {
        m_currentTurn = Color::White;
    }
}

std::optional<Position> Game::parsePosition(const std::string& input) const
{
    if (input.length() != 2)
    {
        return std::nullopt;
    }

    int col = input[0] - 'a';
    int row = '8' - input[1];

    Position pos{row,col};
    if (!pos.isValid())
    {
        return std::nullopt;
    }
    return pos;
}

void Game::run()
{
    std::cout << "Entrez 'quit' a tout moment pour quitter : " << '\n';
    while (true)
    {
        m_board.print();

        const char* colorTurn = (m_currentTurn == Color::White)? "Blanc" : "Noir";
        const bool inCheck = m_board.isInCheck(m_currentTurn);
        const bool hasMoves = m_board.hasAnyLegalMove(m_currentTurn);

        if (inCheck && !hasMoves)
        {
            const char* opponent = (m_currentTurn == Color::White)? "Noir" : "Blanc";
            std::cout << "ECHEC ET MAT ! les " << opponent << " ont gagné !" << '\n';
            break;
        }
        else if (!inCheck && !hasMoves)
        {
            std::cout << "Match nul !" << '\n';
            break;
        }

        else if(inCheck)
        {
            std::cout << "ECHEC ! Votre roi est en echec !" <<'\n';
        }

        std::cout << "C'est le tour des " << colorTurn << '\n' << "Entrez la position de la piece que vous voulez deplacer :" << '\n';

        std::string fromStr; 

        if (!(std::cin >> fromStr) || fromStr == "quit") break;

        std::cout << "Entrez la position sur laquelle vous voulez deplacer la piece : " << '\n';

        std::string toStr;

        if (!(std::cin >> toStr) || toStr == "quit") break;
        
        std::optional<Position> from = parsePosition(fromStr);
        std::optional<Position> to = parsePosition(toStr);

        if (from == std::nullopt || to == std::nullopt)
        {
            std::cout << "Une des position n'est pas bonne" << '\n';
            continue;
        }

        const Piece* piece = m_board.getPieceAt(*from);
        
        if (piece == nullptr || piece->getColor() != m_currentTurn )
        {
            std::cout << "Vous devez selectionner une de vos pieces" << '\n';
            continue;
        }

        if (m_board.movePiece(*from, *to))
        {
            if (m_board.needsPromotion(*to))
            {
                m_board.promotePawn(*to, askPromotionChoice());
            }
            switchTurn();
        }
        else
        {
            std::cout << "Echec du deplacement de votre piece" << '\n';
            continue;
        }
    }
}

PieceType Game::askPromotionChoice() const
{
    while (true){
        std::cout << "Entrez la lettre de promotion pour votre pion (Q, R, B, N) :" << '\n';
        std::string choice;
        if (!(std::cin >> choice)) return PieceType::Queen;
        if (choice == "Q" || choice == "q")
        {
            return PieceType::Queen;
        }
        else if (choice == "R" || choice == "r")
        {
            return PieceType::Rook;
        }
        else if (choice == "B" || choice == "b")
        {
            return PieceType::Bishop;
        }
        else if (choice == "N" || choice == "n")
        {
            return PieceType::Knight;
        }
        std::cout << "Veuillez entrer un choix valide (Q, R, B, N) !" << '\n';
    }
}
