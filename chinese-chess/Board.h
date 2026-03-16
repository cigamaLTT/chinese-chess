#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include <optional>
#include "Piece.h"

inline constexpr int CELL_SIZE = 80;
inline constexpr int OFFSET_X = 60;
inline constexpr int OFFSET_Y = 60;
inline constexpr int BOARD_WIDTH = 9;
inline constexpr int BOARD_HEIGHT = 10;

class AssetManager;

struct MoveRecord {
    int startX, startY;
    int endX, endY;
    std::optional<Piece> capturedPiece;
};

class Board {
private:
    std::vector<Piece> pieces;
    Piece* grid[BOARD_WIDTH][BOARD_HEIGHT]{nullptr};
    
    void updateGrid();
    PieceStyle currentStyle;
    PieceColor currentTurn;
    std::vector<MoveRecord> moveHistory;
    
    std::optional<std::pair<int, int>> selectedSquare;
    std::vector<std::pair<int, int>> validMovesForSelected;

public:
    Board();
    void loadFromFEN(const std::string& fen, AssetManager& assetManager);
    void setStyle(PieceStyle style);
    void toggleStyle();
    
    void draw(sf::RenderWindow& window) const;
    
    bool handleMouseClick(int mouseX, int mouseY);
    void undoMove();
    PieceColor getTurn() const { return currentTurn; }
    
    bool isKingInCheck(PieceColor color) const;
    bool isCheckmate(PieceColor color);

private:
    const Piece* getPieceAt(int x, int y) const;
    Piece* getPieceAtActive(int x, int y);
    
    bool isPseudoLegal(const Piece& piece, int tx, int ty) const;
    bool isLegal(const Piece& piece, int tx, int ty);
    bool generatesFlyingGeneral() const;
    
    std::vector<std::pair<int, int>> getLegalMoves(const Piece& piece);
    void executeMove(int sx, int sy, int tx, int ty);
};
