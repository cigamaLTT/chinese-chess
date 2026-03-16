#include "Piece.h"
#include "Board.h" // For CELL_SIZE and OFFSETS
#include "AssetManager.h"

Piece::Piece(PieceType t, PieceColor c, int x, int y)
    : type(t), color(c), gridX(x), gridY(y), texture(nullptr), currentStyle(PieceStyle::TEXT) {
}

void Piece::setStyle(PieceStyle style) {
    currentStyle = style;
}

void Piece::loadTexture(AssetManager& assetManager) {
    std::string filepath = "resource/Xiangqi_";
    switch (type) {
        case PieceType::GENERAL: filepath += "General.png"; break;
        case PieceType::ADVISOR: filepath += "Advisor.png"; break;
        case PieceType::ELEPHANT: filepath += "Elephant.png"; break;
        case PieceType::HORSE: filepath += "Horse.png"; break;
        case PieceType::CHARIOT: filepath += "Chariot.png"; break;
        case PieceType::CANNON: filepath += "Cannon.png"; break;
        case PieceType::SOLDIER: filepath += "Soldier.png"; break;
    }
    
    texture = &assetManager.getTexture(filepath);
    
    sf::Vector2u size = texture->getSize();
    int pieceWidth = static_cast<int>(size.x / 4);
    int pieceHeight = static_cast<int>(size.y);
    
    redTextRect = sf::IntRect{sf::Vector2i{0, 0}, sf::Vector2i{pieceWidth, pieceHeight}};
    redIconRect = sf::IntRect{sf::Vector2i{pieceWidth, 0}, sf::Vector2i{pieceWidth, pieceHeight}};
    blackTextRect = sf::IntRect{sf::Vector2i{pieceWidth * 2, 0}, sf::Vector2i{pieceWidth, pieceHeight}};
    blackIconRect = sf::IntRect{sf::Vector2i{pieceWidth * 3, 0}, sf::Vector2i{pieceWidth, pieceHeight}};
}

void Piece::draw(sf::RenderWindow& window) const {
    if (!texture) return;
    
    sf::IntRect rectToUse;
    if (color == PieceColor::RED) {
        rectToUse = (currentStyle == PieceStyle::TEXT) ? redTextRect : redIconRect;
    } else {
        rectToUse = (currentStyle == PieceStyle::TEXT) ? blackTextRect : blackIconRect;
    }
    
    sf::Sprite sprite(*texture);
    sprite.setTextureRect(rectToUse);
    
    float originX = static_cast<float>(rectToUse.size.x) / 2.0f;
    float originY = static_cast<float>(rectToUse.size.y) / 2.0f;
    sprite.setOrigin(sf::Vector2f{originX, originY});
    
    float posX = static_cast<float>(OFFSET_X + gridX * CELL_SIZE);
    float posY = static_cast<float>(OFFSET_Y + gridY * CELL_SIZE);
    sprite.setPosition(sf::Vector2f{posX, posY});
    
    float scaleFactor = (static_cast<float>(CELL_SIZE) * 0.9f) / static_cast<float>(rectToUse.size.x);
    sprite.setScale(sf::Vector2f{scaleFactor, scaleFactor});
    
    window.draw(sprite);
}
