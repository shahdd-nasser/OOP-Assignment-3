CS213 BOARD GAMES - WINDOWS GUI (9 GAMES)
================================================

This Visual Studio project provides a Win32 GUI for nine supplied board games.
It uses Human vs Human play and the existing BoardGame_Framework.h.

GAMES INCLUDED
--------------
1. Diamond Tic-Tac-Toe
2. 5x5 Tic-Tac-Toe
3. Four-in-a-row
4. Infinity Tic-Tac-Toe
5. Misere Tic-Tac-Toe
6. SUS
7. 4x4 Tic-Tac-Toe
8. Word Tic-Tac-Toe
9. Pyramid Tic-Tac-Toe

OPEN AND BUILD
--------------
1. Keep the folder structure exactly as supplied.
2. Open BoardGames.vcxproj in Visual Studio 2022.
3. Select x64 and Debug (or Release).
4. Choose Build > Build Solution.
5. If the build succeeds, press F5 to run.
6. Select a game, enter player names, and click Start Game.
7. Use Back to Menu or New Game as needed.

IMPORTANT FILES
---------------
- BoardGame_Framework.h is the supplied framework header.
- Games contains all nine game .h/.cpp pairs.
- dic.txt is required by Word Tic-Tac-Toe; keep it beside the project file.
- Pyramid Tic-Tac-Toe is rendered as a pyramid: row 0 has only column 2,
  row 1 has columns 1 through 3, and row 2 has all five columns.

NOTES
-----
The GUI uses GameEngine::submit_move() rather than the blocking console run().
The Pyramid game is configured for two human players in this GUI. Its existing
board rules and win combinations are retained; its AI and console UI classes
remain in the supplied source but are not selected by this Human vs Human GUI.

This package has not been compiled in a Windows Visual Studio environment here.
Please build it in Visual Studio and share any compiler errors for diagnosis.
