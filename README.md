# Chinese Chess

A local two-player Xiangqi (Chinese chess) game written in C++17 with SFML 3.

## Features

- Legal moves for generals, advisors, elephants, horses, chariots, cannons, and soldiers, including palace/river restrictions, blocked horses/elephants, and cannon screens.
- Rejects moves that leave your general in check or let the generals face each other without an intervening piece.
- Highlights the selected piece, legal destinations, the last move, and generals in check.
- Detects when the next player has no legal moves and ends the game as checkmate (including stalemate).
- Undo restores the previous move, captured piece, and turn while the game is active.
- Switch between Chinese-character and pictorial piece styles.

## Controls

- **Left click** a piece of the current color, then a highlighted destination to move or capture.
- **T**: toggle piece style.
- **Z** or **U**: undo one move (disabled after game over).
- Close the window to quit.

## Build and run

1. Install Visual Studio 2022 with the C++ desktop workload (v143 toolset and Windows SDK), plus SFML 3 built for the matching compiler and architecture.
2. Open `chinese-chess.sln` and select **x64**, Debug or Release. The x64 configurations already select C++17 and link SFML graphics, window, and system libraries; Win32 configurations need additional setup.
3. In `chinese-chess/chinese-chess.vcxproj` or Visual Studio project properties, set the SFML include and library directories for both x64 configurations. They currently point to `D:\sfml c++\SFML-3.0.2\include` and `D:\sfml c++\SFML-3.0.2\lib`; replace these with your installation paths.
4. Build the solution. Copy the matching SFML DLLs from its `bin` directory beside the executable, or add that directory to `PATH` (use debug DLLs for Debug).
5. Run with `chinese-chess/` as the working directory so `resource/` can be found; in Visual Studio, set **Debugging → Working Directory** to `$(ProjectDir)`.

The game-over overlay loads `C:/Windows/Fonts/arial.ttf`, so it only shows on Windows.

## Project layout

- `chinese-chess.sln`: Visual Studio solution.
- `chinese-chess/chinese-chess.vcxproj`: build settings and SFML paths.
- `chinese-chess/main.cpp`, `Game.*`: entry point, window, input, and game-over overlay.
- `chinese-chess/Board.*`: initial position loaded from a hardcoded FEN, move rules, turns, history, and board rendering.
- `chinese-chess/Piece.*`: piece state, sprite selection, and drawing.
- `chinese-chess/AssetManager.*`: texture loading and caching.
- `chinese-chess/resource/`: piece sprite sheets.
