# Tic-Tac-Toe in C

A terminal Tic-Tac-Toe game that supports configurable boards, local multiplayer, and computer opponents. The AI uses exact minimax search on a 3x3 board and depth-limited alpha-beta search on larger boards.

## Features

- Supports board sizes from 3x3 through 9x9
- Offers player-versus-player and player-versus-AI modes
- Uses minimax for optimal 3x3 play
- Uses heuristic alpha-beta search for larger boards
- Tracks scores across replayed matches
- Saves match results to `history.txt`
- Validates menu choices and board positions

## Technologies Used

- C11
- Minimax search
- Alpha-beta pruning
- Make

## How to Run

```bash
make
./ttt
```

Select a board size and game mode, then enter the numbered position shown in the guide.

## Future Improvements

- Add automated tests for win detection and AI move selection
- Support configurable win lengths on larger boards
- Replace terminal clearing with a portable display layer

## Author

Navoneel Bhattacharya

## License

This project is licensed under the MIT License. See [LICENSE](LICENSE).
