#pragma once
#include <SFML/Graphics.hpp>

enum class PieceType { GENERAL, ADVISOR, ELEPHANT, HORSE, CHARIOT, CANNON, SOLDIER };
enum class PieceColor { RED, BLACK };
enum class PieceStyle { TEXT, ICON };

class AssetManager;

class Piece {
private:
    PieceType type;
    PieceColor color;
    int gridX;
    int gridY;
    
    sf::Texture* texture;
    sf::IntRect redTextRect;
    sf::IntRect redIconRect;
    sf::IntRect blackTextRect;
    sf::IntRect blackIconRect;
    
    PieceStyle currentStyle;

public:
    Piece(PieceType t, PieceColor c, int x, int y);
    void loadTexture(AssetManager& assetManager);
    void setStyle(PieceStyle style);
    void draw(sf::RenderWindow& window) const;
    
    PieceType getType() const { return type; }
    PieceColor getColor() const { return color; }
    int getGridX() const { return gridX; }
    int getGridY() const { return gridY; }
    void setPosition(int x, int y) { gridX = x; gridY = y; }
    PieceStyle getStyle() const { return currentStyle; }
};
