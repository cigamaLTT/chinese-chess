#include "Game.h"
#include <SFML/Window/Event.hpp>

Game::Game() {
    unsigned int winWidth = static_cast<unsigned int>(OFFSET_X * 2 + 8 * CELL_SIZE);
    unsigned int winHeight = static_cast<unsigned int>(OFFSET_Y * 2 + 9 * CELL_SIZE);
    window.create(sf::VideoMode({sf::Vector2u{winWidth, winHeight}}), "Xiangqi Board");
    
    board.setStyle(PieceStyle::TEXT);
    board.loadFromFEN("rnbakabnr/9/1c5c1/p1p1p1p1p/9/9/P1P1P1P1P/1C5C1/9/RNBAKABNR", assetManager);
}

void Game::run() {
    bool gameOver = false;
    
    // Setup font for overlay
    sf::Font font;
    bool fontLoaded = false;
    // We try to load a default font if available, fallback to a system font on windows (arial)
    if (font.openFromFile("C:/Windows/Fonts/arial.ttf")) {
        fontLoaded = true;
    }

    while (window.isOpen()) {
        while (const std::optional<sf::Event> event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            } else if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
                if (key->code == sf::Keyboard::Key::T) {
                    board.toggleStyle();
                } else if (key->code == sf::Keyboard::Key::Z || key->code == sf::Keyboard::Key::U) {
                    if (!gameOver) board.undoMove();
                }
            } else if (const auto* mBtn = event->getIf<sf::Event::MouseButtonPressed>()) {
                if (mBtn->button == sf::Mouse::Button::Left && !gameOver) {
                    bool moved = board.handleMouseClick(mBtn->position.x, mBtn->position.y);
                    if (moved) {
                        if (board.isCheckmate(board.getTurn())) {
                            gameOver = true;
                        }
                    }
                }
            }
        }

        window.clear();
        board.draw(window);
        
        if (gameOver && fontLoaded) {
            sf::RectangleShape overlay(sf::Vector2f{static_cast<float>(window.getSize().x), static_cast<float>(window.getSize().y)});
            overlay.setFillColor(sf::Color(0, 0, 0, 150));
            window.draw(overlay);
            
            sf::Text text(font);
            std::string winner = board.getTurn() == PieceColor::RED ? "Black" : "Red";
            text.setString("Checkmate! " + winner + " Wins!\nPress ESC to quit.");
            text.setCharacterSize(40);
            text.setFillColor(sf::Color::White);
            
            sf::FloatRect bounds = text.getLocalBounds();
            text.setOrigin(sf::Vector2f{bounds.size.x / 2.0f, bounds.size.y / 2.0f});
            text.setPosition(sf::Vector2f{static_cast<float>(window.getSize().x) / 2.0f, static_cast<float>(window.getSize().y) / 2.0f});
            
            window.draw(text);
        }
        
        window.display();
    }
}
