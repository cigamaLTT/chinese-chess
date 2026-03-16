#include "Board.h"
#include <cctype>
#include <cmath>
#include <algorithm>
#include <iostream>

Board::Board() : currentStyle(PieceStyle::TEXT), currentTurn(PieceColor::RED) {}

void Board::setStyle(PieceStyle style) {
    currentStyle = style;
    for (auto& p : pieces) {
        p.setStyle(style);
    }
}

void Board::toggleStyle() {
    setStyle(currentStyle == PieceStyle::TEXT ? PieceStyle::ICON : PieceStyle::TEXT);
}

void Board::loadFromFEN(const std::string& fen, AssetManager& assetManager) {
    pieces.clear();
    moveHistory.clear();
    selectedSquare.reset();
    validMovesForSelected.clear();
    currentTurn = PieceColor::RED;
    
    int row = 0;
    int col = 0;
    
    for (char c : fen) {
        if (c == '/') {
            row++;
            col = 0;
        } else if (std::isdigit(c)) {
            col += (c - '0');
        } else {
            PieceColor color = std::isupper(c) ? PieceColor::RED : PieceColor::BLACK;
            PieceType type;
            char lower = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
            switch (lower) {
                case 'k': type = PieceType::GENERAL; break;
                case 'a': type = PieceType::ADVISOR; break;
                case 'b': type = PieceType::ELEPHANT; break;
                case 'n': type = PieceType::HORSE; break;
                case 'r': type = PieceType::CHARIOT; break;
                case 'c': type = PieceType::CANNON; break;
                case 'p': type = PieceType::SOLDIER; break;
                default: continue;
            }
            Piece p(type, color, col, row);
            p.setStyle(currentStyle);
            p.loadTexture(assetManager);
            pieces.push_back(p);
            col++;
        }
    }
    updateGrid();
}

void Board::updateGrid() {
    for (int y = 0; y < BOARD_HEIGHT; ++y) {
        for (int x = 0; x < BOARD_WIDTH; ++x) {
            grid[x][y] = nullptr;
        }
    }
    for (auto& p : pieces) {
        grid[p.getGridX()][p.getGridY()] = &p;
    }
}

const Piece* Board::getPieceAt(int x, int y) const {
    if (x < 0 || x >= BOARD_WIDTH || y < 0 || y >= BOARD_HEIGHT) return nullptr;
    return grid[x][y];
}

Piece* Board::getPieceAtActive(int x, int y) {
    if (x < 0 || x >= BOARD_WIDTH || y < 0 || y >= BOARD_HEIGHT) return nullptr;
    return grid[x][y];
}

bool Board::generatesFlyingGeneral() const {
    const Piece* redGeneral = nullptr;
    const Piece* blackGeneral = nullptr;
    for (int y = 0; y < BOARD_HEIGHT; ++y) {
        for (int x = 0; x < BOARD_WIDTH; ++x) {
            if (grid[x][y] && grid[x][y]->getType() == PieceType::GENERAL) {
                if (grid[x][y]->getColor() == PieceColor::RED) redGeneral = grid[x][y];
                else blackGeneral = grid[x][y];
            }
        }
    }
    
    if (redGeneral && blackGeneral && redGeneral->getGridX() == blackGeneral->getGridX()) {
        int min_y = std::min(redGeneral->getGridY(), blackGeneral->getGridY());
        int max_y = std::max(redGeneral->getGridY(), blackGeneral->getGridY());
        int x = redGeneral->getGridX();
        for (int y = min_y + 1; y < max_y; ++y) {
            if (getPieceAt(x, y)) return false;
        }
        return true;
    }
    return false;
}

bool Board::isPseudoLegal(const Piece& p, int tx, int ty) const {
    int sx = p.getGridX();
    int sy = p.getGridY();
    if (sx == tx && sy == ty) return false;
    if (tx < 0 || tx >= BOARD_WIDTH || ty < 0 || ty >= BOARD_HEIGHT) return false;
    
    const Piece* targetP = getPieceAt(tx, ty);
    if (targetP && targetP->getColor() == p.getColor()) return false;
    
    int dx = std::abs(tx - sx);
    int dy = std::abs(ty - sy);
    
    switch (p.getType()) {
        case PieceType::GENERAL:
            if (dx + dy != 1) return false;
            if (tx < 3 || tx > 5) return false;
            if (p.getColor() == PieceColor::RED) {
                if (ty < 7 || ty > 9) return false;
            } else {
                if (ty < 0 || ty > 2) return false;
            }
            return true;
        case PieceType::ADVISOR:
            if (dx != 1 || dy != 1) return false;
            if (tx < 3 || tx > 5) return false;
            if (p.getColor() == PieceColor::RED) {
                if (ty < 7 || ty > 9) return false;
            } else {
                if (ty < 0 || ty > 2) return false;
            }
            return true;
        case PieceType::ELEPHANT:
            if (dx != 2 || dy != 2) return false;
            if (p.getColor() == PieceColor::RED && ty < 5) return false;
            if (p.getColor() == PieceColor::BLACK && ty > 4) return false;
            if (getPieceAt((sx + tx) / 2, (sy + ty) / 2)) return false;
            return true;
        case PieceType::HORSE:
            if (!((dx == 2 && dy == 1) || (dx == 1 && dy == 2))) return false;
            if (dx == 2 && getPieceAt(sx + (tx - sx) / 2, sy)) return false;
            if (dy == 2 && getPieceAt(sx, sy + (ty - sy) / 2)) return false;
            return true;
        case PieceType::CHARIOT: {
            if (sx != tx && sy != ty) return false;
            int stepX = (tx == sx) ? 0 : (tx > sx ? 1 : -1);
            int stepY = (ty == sy) ? 0 : (ty > sy ? 1 : -1);
            int cx = sx + stepX, cy = sy + stepY;
            while (cx != tx || cy != ty) {
                if (getPieceAt(cx, cy)) return false;
                cx += stepX; cy += stepY;
            }
            return true;
        }
        case PieceType::CANNON: {
            if (sx != tx && sy != ty) return false;
            int stepX = (tx == sx) ? 0 : (tx > sx ? 1 : -1);
            int stepY = (ty == sy) ? 0 : (ty > sy ? 1 : -1);
            int count = 0;
            int cx = sx + stepX, cy = sy + stepY;
            while (cx != tx || cy != ty) {
                if (getPieceAt(cx, cy)) count++;
                cx += stepX; cy += stepY;
            }
            if (targetP) { return count == 1; }
            else { return count == 0; }
        }
        case PieceType::SOLDIER:
            if (p.getColor() == PieceColor::RED) {
                if (ty > sy) return false;
                if (sy >= 5) {
                    if (tx != sx || ty != sy - 1) return false;
                } else {
                    if ((dx == 1 && dy == 0) || (dx == 0 && ty == sy - 1)) return true;
                    return false;
                }
            } else {
                if (ty < sy) return false;
                if (sy <= 4) {
                    if (tx != sx || ty != sy + 1) return false;
                } else {
                    if ((dx == 1 && dy == 0) || (dx == 0 && ty == sy + 1)) return true;
                    return false;
                }
            }
            return true;
    }
    return false;
}

bool Board::isLegal(const Piece& p, int tx, int ty) {
    if (!isPseudoLegal(p, tx, ty)) return false;
    
    int sx = p.getGridX();
    int sy = p.getGridY();
    PieceColor col = p.getColor();
    
    Piece* targetP = getPieceAtActive(tx, ty);
    if (targetP) grid[tx][ty] = nullptr;
    
    Piece* mvP = getPieceAtActive(sx, sy);
    grid[sx][sy] = nullptr;
    grid[tx][ty] = mvP;
    mvP->setPosition(tx, ty);
    
    bool valid = true;
    if (generatesFlyingGeneral()) valid = false;
    else if (isKingInCheck(col)) valid = false;
    
    mvP->setPosition(sx, sy);
    grid[sx][sy] = mvP;
    grid[tx][ty] = targetP;
    
    return valid;
}

std::vector<std::pair<int, int>> Board::getLegalMoves(const Piece& piece) {
    std::vector<std::pair<int, int>> moves;
    for (int y = 0; y < BOARD_HEIGHT; ++y) {
        for (int x = 0; x < BOARD_WIDTH; ++x) {
            if (isLegal(piece, x, y)) {
                moves.push_back({x, y});
            }
        }
    }
    return moves;
}

bool Board::isKingInCheck(PieceColor color) const {
    const Piece* general = nullptr;
    for (int y = 0; y < BOARD_HEIGHT; ++y) {
        for (int x = 0; x < BOARD_WIDTH; ++x) {
            if (grid[x][y] && grid[x][y]->getColor() == color && grid[x][y]->getType() == PieceType::GENERAL) {
                general = grid[x][y];
                break;
            }
        }
    }
    if (!general) return false;
    
    for (int y = 0; y < BOARD_HEIGHT; ++y) {
        for (int x = 0; x < BOARD_WIDTH; ++x) {
            if (grid[x][y] && grid[x][y]->getColor() != color) {
                if (isPseudoLegal(*grid[x][y], general->getGridX(), general->getGridY())) return true;
            }
        }
    }
    return false;
}

bool Board::isCheckmate(PieceColor color) {
    for (int y = 0; y < BOARD_HEIGHT; ++y) {
        for (int x = 0; x < BOARD_WIDTH; ++x) {
            if (grid[x][y] && grid[x][y]->getColor() == color) {
                std::vector<std::pair<int, int>> moves = getLegalMoves(*grid[x][y]);
                if (!moves.empty()) return false;
            }
        }
    }
    return true;
}

void Board::executeMove(int sx, int sy, int tx, int ty) {
    auto it = std::find_if(pieces.begin(), pieces.end(), [tx, ty](const Piece& p){ return p.getGridX() == tx && p.getGridY() == ty; });
    std::optional<Piece> cap;
    if (it != pieces.end()) {
        cap = *it;
        pieces.erase(it);
    }
    
    for (auto& p : pieces) {
        if (p.getGridX() == sx && p.getGridY() == sy) {
            p.setPosition(tx, ty);
            break;
        }
    }
    
    updateGrid();
    
    moveHistory.push_back(MoveRecord{sx, sy, tx, ty, cap});
    currentTurn = (currentTurn == PieceColor::RED) ? PieceColor::BLACK : PieceColor::RED;
}

void Board::undoMove() {
    if (moveHistory.empty()) return;
    MoveRecord rec = moveHistory.back();
    moveHistory.pop_back();
    for (auto& p : pieces) {
        if (p.getGridX() == rec.endX && p.getGridY() == rec.endY) {
            p.setPosition(rec.startX, rec.startY);
            break;
        }
    }
    
    if (rec.capturedPiece) {
        pieces.push_back(*rec.capturedPiece);
    }
    
    updateGrid();
    
    currentTurn = (currentTurn == PieceColor::RED) ? PieceColor::BLACK : PieceColor::RED;
}

bool Board::handleMouseClick(int mouseX, int mouseY) {
    int gridX = std::round(static_cast<float>(mouseX - OFFSET_X) / CELL_SIZE);
    int gridY = std::round(static_cast<float>(mouseY - OFFSET_Y) / CELL_SIZE);
    
    if (gridX < 0 || gridX >= BOARD_WIDTH || gridY < 0 || gridY >= BOARD_HEIGHT) {
        selectedSquare.reset();
        validMovesForSelected.clear();
        return false;
    }
    
    if (selectedSquare) {
        int sx = selectedSquare->first;
        int sy = selectedSquare->second;
        bool isValid = false;
        for (const auto& m : validMovesForSelected) {
            if (m.first == gridX && m.second == gridY) {
                isValid = true;
                break;
            }
        }
        if (isValid) {
            executeMove(sx, sy, gridX, gridY);
            selectedSquare.reset();
            validMovesForSelected.clear();
            return true;
        } else {
            selectedSquare.reset();
            validMovesForSelected.clear();
        }
    }
    
    const Piece* p = getPieceAt(gridX, gridY);
    if (p && p->getColor() == currentTurn) {
        selectedSquare = {gridX, gridY};
        validMovesForSelected = getLegalMoves(*p);
    }
    return false;
}

void Board::draw(sf::RenderWindow& window) const {
    sf::RectangleShape bg(sf::Vector2f{static_cast<float>(window.getSize().x), static_cast<float>(window.getSize().y)});
    bg.setFillColor(sf::Color(240, 217, 181));
    window.draw(bg);

    sf::Color lineColor = sf::Color::Black;

    for (int i = 0; i < BOARD_WIDTH; ++i) {
        float x = static_cast<float>(OFFSET_X + i * CELL_SIZE);
        float yStart1 = static_cast<float>(OFFSET_Y);
        float yEnd1 = static_cast<float>(OFFSET_Y + 4 * CELL_SIZE);
        float yStart2 = static_cast<float>(OFFSET_Y + 5 * CELL_SIZE);
        float yEnd2 = static_cast<float>(OFFSET_Y + 9 * CELL_SIZE);

        sf::Vertex lineTop[2] = {
            sf::Vertex{sf::Vector2f{x, yStart1}, lineColor},
            sf::Vertex{sf::Vector2f{x, yEnd1}, lineColor}
        };

        sf::Vertex lineBot[2] = {
            sf::Vertex{sf::Vector2f{x, yStart2}, lineColor},
            sf::Vertex{sf::Vector2f{x, yEnd2}, lineColor}
        };

        if (i == 0 || i == BOARD_WIDTH - 1) {
            sf::Vertex lineFull[2] = {
                sf::Vertex{sf::Vector2f{x, yStart1}, lineColor},
                sf::Vertex{sf::Vector2f{x, yEnd2}, lineColor}
            };
            window.draw(lineFull, 2, sf::PrimitiveType::Lines);
        }
        else {
            window.draw(lineTop, 2, sf::PrimitiveType::Lines);
            window.draw(lineBot, 2, sf::PrimitiveType::Lines);
        }
    }

    for (int i = 0; i < BOARD_HEIGHT; ++i) {
        float y = static_cast<float>(OFFSET_Y + i * CELL_SIZE);
        float xStart = static_cast<float>(OFFSET_X);
        float xEnd = static_cast<float>(OFFSET_X + 8 * CELL_SIZE);

        sf::Vertex line[2] = {
            sf::Vertex{sf::Vector2f{xStart, y}, lineColor},
            sf::Vertex{sf::Vector2f{xEnd, y}, lineColor}
        };
        window.draw(line, 2, sf::PrimitiveType::Lines);
    }

    float px1 = static_cast<float>(OFFSET_X + 3 * CELL_SIZE);
    float px2 = static_cast<float>(OFFSET_X + 5 * CELL_SIZE);
    float py1_top = static_cast<float>(OFFSET_Y);
    float py2_top = static_cast<float>(OFFSET_Y + 2 * CELL_SIZE);

    sf::Vertex blackPalace1[2] = {
        sf::Vertex{sf::Vector2f{px1, py1_top}, lineColor},
        sf::Vertex{sf::Vector2f{px2, py2_top}, lineColor}
    };
    sf::Vertex blackPalace2[2] = {
        sf::Vertex{sf::Vector2f{px2, py1_top}, lineColor},
        sf::Vertex{sf::Vector2f{px1, py2_top}, lineColor}
    };
    window.draw(blackPalace1, 2, sf::PrimitiveType::Lines);
    window.draw(blackPalace2, 2, sf::PrimitiveType::Lines);

    float py1_bot = static_cast<float>(OFFSET_Y + 7 * CELL_SIZE);
    float py2_bot = static_cast<float>(OFFSET_Y + 9 * CELL_SIZE);

    sf::Vertex redPalace1[2] = {
        sf::Vertex{sf::Vector2f{px1, py1_bot}, lineColor},
        sf::Vertex{sf::Vector2f{px2, py2_bot}, lineColor}
    };
    sf::Vertex redPalace2[2] = {
        sf::Vertex{sf::Vector2f{px2, py1_bot}, lineColor},
        sf::Vertex{sf::Vector2f{px1, py2_bot}, lineColor}
    };
    window.draw(redPalace1, 2, sf::PrimitiveType::Lines);
    window.draw(redPalace2, 2, sf::PrimitiveType::Lines);

    if (!moveHistory.empty()) {
        const MoveRecord& lastMove = moveHistory.back();
        sf::RectangleShape highlight(sf::Vector2f{static_cast<float>(CELL_SIZE), static_cast<float>(CELL_SIZE)});
        highlight.setOrigin(sf::Vector2f{static_cast<float>(CELL_SIZE) / 2.0f, static_cast<float>(CELL_SIZE) / 2.0f});
        highlight.setFillColor(sf::Color(255, 255, 0, 100)); // Yellow translucent
        
        highlight.setPosition(sf::Vector2f{static_cast<float>(OFFSET_X + lastMove.startX * CELL_SIZE), static_cast<float>(OFFSET_Y + lastMove.startY * CELL_SIZE)});
        window.draw(highlight);
        
        highlight.setPosition(sf::Vector2f{static_cast<float>(OFFSET_X + lastMove.endX * CELL_SIZE), static_cast<float>(OFFSET_Y + lastMove.endY * CELL_SIZE)});
        window.draw(highlight);
    }

    if (isKingInCheck(PieceColor::RED)) {
        const Piece* king = nullptr;
        for (auto& p : pieces) if (p.getType() == PieceType::GENERAL && p.getColor() == PieceColor::RED) king = &p;
        if (king) {
            sf::RectangleShape highlight(sf::Vector2f{static_cast<float>(CELL_SIZE), static_cast<float>(CELL_SIZE)});
            highlight.setOrigin(sf::Vector2f{static_cast<float>(CELL_SIZE) / 2.0f, static_cast<float>(CELL_SIZE) / 2.0f});
            highlight.setFillColor(sf::Color(255, 0, 0, 150));
            highlight.setPosition(sf::Vector2f{static_cast<float>(OFFSET_X + king->getGridX() * CELL_SIZE), static_cast<float>(OFFSET_Y + king->getGridY() * CELL_SIZE)});
            window.draw(highlight);
        }
    }
    if (isKingInCheck(PieceColor::BLACK)) {
        const Piece* king = nullptr;
        for (auto& p : pieces) if (p.getType() == PieceType::GENERAL && p.getColor() == PieceColor::BLACK) king = &p;
        if (king) {
            sf::RectangleShape highlight(sf::Vector2f{static_cast<float>(CELL_SIZE), static_cast<float>(CELL_SIZE)});
            highlight.setOrigin(sf::Vector2f{static_cast<float>(CELL_SIZE) / 2.0f, static_cast<float>(CELL_SIZE) / 2.0f});
            highlight.setFillColor(sf::Color(255, 0, 0, 150));
            highlight.setPosition(sf::Vector2f{static_cast<float>(OFFSET_X + king->getGridX() * CELL_SIZE), static_cast<float>(OFFSET_Y + king->getGridY() * CELL_SIZE)});
            window.draw(highlight);
        }
    }

    if (selectedSquare) {
        sf::RectangleShape highlight(sf::Vector2f{static_cast<float>(CELL_SIZE) * 0.9f, static_cast<float>(CELL_SIZE) * 0.9f});
        highlight.setOrigin(sf::Vector2f{static_cast<float>(CELL_SIZE) * 0.45f, static_cast<float>(CELL_SIZE) * 0.45f});
        highlight.setOutlineThickness(3.0f);
        highlight.setOutlineColor(sf::Color::Blue);
        highlight.setFillColor(sf::Color::Transparent);
        highlight.setPosition(sf::Vector2f{static_cast<float>(OFFSET_X + selectedSquare->first * CELL_SIZE), static_cast<float>(OFFSET_Y + selectedSquare->second * CELL_SIZE)});
        window.draw(highlight);
    }

    for (const auto& piece : pieces) {
        piece.draw(window);
    }

    if (selectedSquare) {
        for (const auto& m : validMovesForSelected) {
            sf::CircleShape dot(10.0f);
            dot.setOrigin(sf::Vector2f{10.0f, 10.0f});
            dot.setFillColor(sf::Color(0, 255, 0, 150));
            dot.setPosition(sf::Vector2f{static_cast<float>(OFFSET_X + m.first * CELL_SIZE), static_cast<float>(OFFSET_Y + m.second * CELL_SIZE)});
            window.draw(dot);
        }
    }
}
