#include <SFML/Graphics.hpp>
#include <iostream>
using namespace sf;
using namespace std;

const int SQUARE_SIZE = 100;
bool isDragging = false;
string dragged_piece = " ";
int dragged_index = -1;
Vector2f originalpos;
int selectedRow = -1;
int selectedCol = -1;
int drag_srow = -1;
int drag_scol = -1;
int valid_rows[100];
int valid_col[100];
int invalid_rows[100];
int invalid_col[100];
int invalidcount = 0;
int validcount = 0;
bool gameOver = false;
char board[8][8] = {
	{'r', 'n', 'b', 'q', 'k', 'b', 'n', 'r'},
	{'p', 'p', 'p', 'p', 'p', 'p', 'p', 'p'},
	{'.', '.', '.', '.', '.', '.', '.', '.'},
	{'.', '.', '.', '.', '.', '.', '.', '.'},
	{'.', '.', '.', '.', '.', '.', '.', '.'},
	{'.', '.', '.', '.', '.', '.', '.', '.'},
	{'P', 'P', 'P', 'P', 'P', 'P', 'P', 'P'},
	{'R', 'N', 'B', 'Q', 'K', 'B', 'N', 'R'}
};
bool white_turn = true;
bool inBounds(int row, int col) {
	if (row < 0) return false;
	if (row > 7) return false;
	if (col < 0) return false;
	if (col > 7) return false;
	return true;
}
bool is_White(char piece) {
	if (piece >= 'A' && piece <= 'Z') {
		return true;
	}
	return false;
}
bool isBlack(char piece) {
	if (piece >= 'a' && piece <= 'z') {
		return true;
	}
	return false;
}
bool isValidPawnMove(int sx, int sy, int dx, int dy, char board[8][8]) {
	char piece = board[sy][sx];
	bool isWhite = is_White(piece);
	int dir;
	int start_r;
	if (isWhite == true) {
		dir = -1;
		start_r = 6;
	}
	else {
		dir = 1;
		start_r = 1;
	}
	if (dx == sx && dy == sy + (2 * dir)) {
		if (sy == start_r) {
			if (board[sy + dir][sx] == '.' && board[dy][dx] == '.') {
				return true;
			}
		}
	}
	if (dx == sx && dy == sy + dir) {
		if (board[dy][dx] == '.') {
			return true;
		}
	}
	if (dy == sy + dir && (dx == sx + 1 || dx == sx - 1)) {
		if (isWhite == true && isBlack(board[dy][dx])) {
			return true;
		}
		if (isWhite == false && is_White(board[dy][dx])) {
			return true;
		}

	}
	return false;
}
bool isValidRookMove(int sx, int sy, int dx, int dy, char board[8][8]) {
	char piece = board[sy][sx];
	bool isWhite = is_White(piece);
	if (sx != dx && sy != dy) {
		return false;
	}
	if (sy == dy) { // moving horizontally, rows stay same col changes
		int step = 1; // right
		if (dx < sx) {
			step = -1; // left
		}
		int x = sx + step;
		while (x != dx) {
			if (board[sy][x] != '.') {
				return false;
			}
			x = x + step;
		}
		char target = board[dy][dx];
		if (target == '.') {
			return true;
		}
		if (isWhite == true && isBlack(target) == true) {
			return true;
		}
		if (isWhite == false && is_White(target) == true) {
			return true;
		}
		return false;
	}
	if (sx == dx) { // moving vertically as col stays same row changes
		int step = 1;
		if (dy < sy) {
			step = -1; // up 
		}
		int y = sy + step;
		while (y != dy) {
			if (board[y][sx] != '.') {
				return false;
			}
			y = y + step;
		}
		char target = board[dy][dx];
		if (target == '.') {
			return true;
		}
		if (isWhite == true && isBlack(target) == true) {
			return true;
		}
		if (isWhite == false && is_White(target) == true) {
			return true;
		}
		return false; // same piece (sx == dx)
	}
	return false; // in case NOT horizontal NOR vertical!!!
}
bool isValidKnightMove(int sx, int sy, int dx, int dy, char board[8][8]) {
	char piece = board[sy][sx];
	bool isWhite = is_White(piece);

	int dx_diff = dx - sx; // horizontal difference
	int dy_diff = dy - sy;

	bool h2_v = false;
	if ((dx_diff == 2 || dx_diff == -2) && (dy_diff == 1 || dy_diff == -1)) {
		h2_v = true;
	}
	bool v2_h = false;
	if ((dx_diff == 1 || dx_diff == -1) && (dy_diff == 2 || dy_diff == -2)) {
		v2_h = true;
	}

	if (h2_v == true || v2_h == true) {
		char target = board[dy][dx];
		if (target == '.') {
			return true;
		}
		if (isWhite == true && isBlack(target) == true) {
			return true;
		}
		if (isWhite == false && is_White(target) == true) {
			return true;
		}
	}
	return false;
}
bool isValidBishopMove(int sx, int sy, int dx, int dy, char board[8][8]) {
	char piece = board[sy][sx];
	bool isWhite = is_White(piece);

	int dx_diff = dx - sx;
	int dy_diff = dy - sy;
	if ((dx_diff == dy_diff) || (dx_diff == -dy_diff)) {
		int step_x = 1;
		if (dx_diff < 0) {
			step_x = -1;
		}
		int step_y = 1;
		if (dy_diff < 0) {
			step_y = -1;
		}
		int x = sx + step_x;
		int y = sy + step_y;

		while (x != dx && y != dy) {
			if (board[y][x] != '.') {
				return false;
			}
			x = x + step_x;
			y = y + step_y;
		}
		char target = board[dy][dx];
		if (target == '.') {
			return true;
		}
		if (isWhite == true && isBlack(target) == true) {
			return true;
		}
		if (isWhite == false && is_White(target) == true) {
			return true;
		}
	}
	return false;
}
bool isValidQueenMove(int sx, int sy, int dx, int dy, char board[8][8]) {
	char piece = board[sy][sx];
	bool isWhite = is_White(piece);

	int dx_diff = dx - sx;
	int dy_diff = dy - sy;
	int step_x = 0;
	int step_y = 0;

	// movement? 
	// first check for horizontal
	if (dy_diff == 0 && dx_diff != 0) {
		if (dx_diff > 0) {
			step_x = 1;
		}
		else {
			step_x = -1;
		}
		step_y = 0;
	}
	// now check for vertical
	else if (dx_diff == 0 && dy_diff != 0) {
		step_x = 0;
		if (dy_diff > 0) {
			step_y = 1;
		}
		else {
			step_y = -1;
		}
	}
	// now check for diagonal
	else if ((dx_diff == dy_diff) || (dx_diff == -dy_diff)) {
		if (dx_diff > 0) {
			step_x = 1;
		}
		else {
			step_x = -1;
		}
		if (dy_diff > 0) {
			step_y = 1;
		}
		else {
			step_y = -1;
		}

	}
	else {
		return false;
	}
	int x = sx + step_x;
	int y = sy + step_y;
	while (x != dx || y != dy) {
		if (board[y][x] != '.') {
			return false;
		}
		x = x + step_x;
		y = y + step_y;
	}
	char target = board[dy][dx];
	if (target == '.') {
		return true;
	}
	if (isWhite == true && isBlack(target) == true) {
		return true;
	}
	if (isWhite == false && is_White(target) == true) {
		return true;
	}
	return false;
}
bool isValidKingMove(int sx, int sy, int dx, int dy, char board[8][8]) {
	char piece = board[sy][sx];
	bool isWhite = is_White(piece);

	int dx_diff = dx - sx;
	int dy_diff = dy - sy;
	// one square in ANY direction so
	if (dx_diff != 1 && dx_diff != 0 && dx_diff != -1) {
		return false;
	}
	if (dy_diff != 1 && dy_diff != 0 && dy_diff != -1) {
		return false;
	}
	char target = board[dy][dx];
	if (target == '.') {
		return true;
	}
	if (isWhite == true && isBlack(target) == true) {
		return true;
	}
	if (isWhite == false && is_White(target) == true) {
		return true;
	}
	return false;
}
void king_pos(bool white, int& king_row, int& king_col, char board[8][8]) {
	char king_char;
	if (white == true) {
		king_char = 'K';
	}
	else {
		king_char = 'k';
	}
	for (int i = 0; i < 8; i++) {
		for (int j = 0; j < 8; j++) {
			if (board[i][j] == king_char) {
				king_row = i;
				king_col = j;
				return;
			}
		}
	}
}
bool check_attack(int row, int col, bool white, char board[8][8]) {
	for (int r = 0; r < 8; r++) {
		for (int c = 0; c < 8; c++) {
			char piece = board[r][c];
			if (piece == '.') {
				continue;
			}

			bool piece_attacker = false;
			// does piece belong to the attacking side?
			if (white == true) {
				if (is_White(piece) == true) {
					piece_attacker = true;
				}
			}
			else {
				if (isBlack(piece) == true) {
					piece_attacker = true;
				}
			}

			if (piece_attacker == true) {
				char pieceType = piece;
				if (is_White(pieceType) == true) {
					pieceType = pieceType + 32;
				}

				bool canAttack = false;

				// SPECIAL CASE FOR PAWNS - they only attack diagonally!
				if (pieceType == 'p') {
					int dir;
					if (white) {
						dir = -1; // white pawns attack upward
					}
					else {
						dir = 1; // black pawns attack downward
					}
					// Check if target square is diagonally adjacent
					if (row == r + dir && (col == c + 1 || col == c - 1)) {
						canAttack = true;
					}
				}
				else if (pieceType == 'r') {
					canAttack = isValidRookMove(c, r, col, row, board);
				}
				else if (pieceType == 'n') {
					canAttack = isValidKnightMove(c, r, col, row, board);
				}
				else if (pieceType == 'b') {
					canAttack = isValidBishopMove(c, r, col, row, board);
				}
				else if (pieceType == 'q') {
					canAttack = isValidQueenMove(c, r, col, row, board);
				}
				else if (pieceType == 'k') {
					canAttack = isValidKingMove(c, r, col, row, board);
				}

				// If this piece can attack the square, we are done
				if (canAttack == true) {
					return true;
				}
			}
		}
	}
	return false;
}
bool isInCheck(bool white, char board[8][8]) {
	int kr, kc;
	king_pos(white, kr, kc, board);

	// check if attacked by opponent
	if (white == true) {
		return check_attack(kr, kc, false, board);
	}
	else {
		return check_attack(kr, kc, true, board);
	}
}
bool isCheckmate(bool white, char board[8][8], bool& gameOver) {
	int king_row, king_col;
	king_pos(white, king_row, king_col, board);

	// Check if king is under attack
	if (!check_attack(king_row, king_col, !white, board)) {
		return false; // King not in check, so not checkmate
	}

	// Try all possible moves for all friendly pieces
	for (int r = 0; r < 8; r++) {
		for (int c = 0; c < 8; c++) {
			char piece = board[r][c];

			// Skip if not our piece
			if (piece == '.') continue;
			if (white && !is_White(piece)) continue;
			if (!white && !isBlack(piece)) continue;

			// Try all destination squares
			for (int dr = 0; dr < 8; dr++) {
				for (int dc = 0; dc < 8; dc++) {
					// Skip if same square
					if (r == dr && c == dc) continue;

					// Check if destination has friendly piece
					char target = board[dr][dc];
					if (target != '.') {
						if (white && is_White(target)) continue;
						if (!white && isBlack(target)) continue;
					}

					// Check if move is valid for this piece
					bool validMove = false;
					switch (piece) {
					case 'P': case 'p':
						validMove = isValidPawnMove(r, c, dr, dc, board);
						break;
					case 'R': case 'r':
						validMove = isValidRookMove(r, c, dr, dc, board);
						break;
					case 'N': case 'n':
						validMove = isValidKnightMove(r, c, dr, dc, board);
						break;
					case 'B': case 'b':
						validMove = isValidBishopMove(r, c, dr, dc, board);
						break;
					case 'Q': case 'q':
						validMove = isValidQueenMove(r, c, dr, dc, board);
						break;
					case 'K': case 'k':
						validMove = isValidKingMove(r, c, dr, dc, board);
						break;
					}

					if (!validMove) continue;

					// Simulate the move
					char backup = board[dr][dc];
					board[dr][dc] = board[r][c];
					board[r][c] = '.';

					// Find king position after move (in case we moved the king)
					int new_king_row, new_king_col;
					king_pos(white, new_king_row, new_king_col, board);

					// Check if king is still under attack
					bool stillInCheck = check_attack(new_king_row, new_king_col, !white, board);

					// Undo the move
					board[r][c] = board[dr][dc];
					board[dr][dc] = backup;

					// If king is safe after this move, it's not checkmate
					if (!stillInCheck) {
						return false;
					}
				}
			}
		}
	}

	// No legal move gets king out of check - it's checkmate
	gameOver = true;
	return true;
}void capture(int x, int y, char board[8][8]) {
	char captured_piece = board[y][x];
	if (captured_piece != '.') {
		cout << "Captured: " << captured_piece << endl;
		board[y][x] = '.';
	}
}
void promotePawn(int row, int col, bool isWhite, string draggedPiece, int draggedIdx,
	Sprite blackpawn[8], Sprite whitepawn[8],
	Sprite& blackqueen, Sprite& whitequeen,
	Texture& bqueentexture, Texture& wqueentexture)
{
	Vector2f pos(col * SQUARE_SIZE, row * SQUARE_SIZE);

	if (isWhite) {
		// Move the promoted pawn sprite off screen
		if (draggedPiece == "whitepawn" && draggedIdx >= 0) {
			whitepawn[draggedIdx].setPosition(-1000, -1000);
		}

		// Check if queen already exists, if so move it to promotion square
		if (whitequeen.getPosition() != Vector2f(300, 700)) {
			// Queen was captured or moved, need to create a new sprite
			whitequeen.setTexture(wqueentexture);
			whitequeen.setScale(0.13f, 0.13f);
		}
		whitequeen.setPosition(pos);
		cout << "White pawn promoted to Queen!" << endl;
	}
	else {
		// Move the promoted pawn sprite off screen
		if (draggedPiece == "blackpawn" && draggedIdx >= 0) {
			blackpawn[draggedIdx].setPosition(-1000, -1000);
		}

		// Check if queen already exists, if so move it to promotion square
		if (blackqueen.getPosition() != Vector2f(300, 0)) {
			// Queen was captured or moved, need to create a new sprite
			blackqueen.setTexture(bqueentexture);
			blackqueen.setScale(0.13f, 0.13f);
		}
		blackqueen.setPosition(pos);
		cout << "Black pawn promoted to Queen!" << endl;
	}
}

// UPDATED makeMove function
bool makeMove(int sx, int sy, int dx, int dy, char board[8][8]) {
	char piece = board[sy][sx];
	char targetPiece = board[dy][dx];

	char pieceType;
	if (piece >= 'a' && piece <= 'z') {
		pieceType = piece;
	}
	else {
		pieceType = piece + 32;
	}

	bool isValid = false;

	if (pieceType == 'p') {
		isValid = isValidPawnMove(sx, sy, dx, dy, board);
	}
	else if (pieceType == 'r') {
		isValid = isValidRookMove(sx, sy, dx, dy, board);
	}
	else if (pieceType == 'n') {
		isValid = isValidKnightMove(sx, sy, dx, dy, board);
	}
	else if (pieceType == 'b') {
		isValid = isValidBishopMove(sx, sy, dx, dy, board);
	}
	else if (pieceType == 'q') {
		isValid = isValidQueenMove(sx, sy, dx, dy, board);
	}
	else if (pieceType == 'k') {
		isValid = isValidKingMove(sx, sy, dx, dy, board);
	}

	if (isValid == false) {
		cout << "Invalid move!" << endl;
		return false;
	}

	if (white_turn == true && is_White(piece) == false) {
		cout << "It's white's turn!" << endl;
		return false;
	}
	if (white_turn == false && isBlack(piece) == false) {
		cout << "It's black's turn!" << endl;
		return false;
	}

	// Simulate move to check if it leaves king in check
	char backup = board[dy][dx];
	board[dy][dx] = piece;
	board[sy][sx] = '.';

	// king's position
	int king_row, king_col;
	if (is_White(piece)) king_pos(true, king_row, king_col, board);
	else king_pos(false, king_row, king_col, board);

	bool illegal = check_attack(king_row, king_col, !is_White(piece), board);

	// Undo move
	board[sy][sx] = piece;
	board[dy][dx] = backup;

	if (illegal == true) {
		cout << "Move illegal: King would be in check!" << endl;
		return false;
	}

	// Capture if there's a piece at destination
	if (targetPiece != '.') {
		capture(dx, dy, board);
	}

	// Make the move permanent
	board[dy][dx] = piece;
	board[sy][sx] = '.';

	// Check for pawn promotion AFTER making the move
	if (pieceType == 'p') {
		if (is_White(piece) == true && dy == 0) {
			board[dy][dx] = 'Q';
			// Note: Sprite conversion happens in dropDraggedPiece
		}
		else if (!is_White(piece) && dy == 7) {
			board[dy][dx] = 'q';
			// Note: Sprite conversion happens in dropDraggedPiece
		}
	}

	// Check if opponent is in checkmate (BEFORE switching turns)
	if (isCheckmate(!white_turn, board, gameOver)) {
		if (white_turn == true) {
			cout << "Checkmate! White wins!" << endl;
		}
		else {
			cout << "Checkmate! Black wins!" << endl;
		}
		return true;
	}

	// Check if opponent is in check (but not checkmate)
	if (isInCheck(!white_turn, board)) {
		if (white_turn == true) {
			cout << "Check! Black king is under attack!" << endl;
		}
		else {
			cout << "Check! White king is under attack!" << endl;
		}
	}

	// Switch turns
	white_turn = !white_turn;

	if (white_turn == true) {
		cout << "Move successful! Now White's turn." << endl;
	}
	else {
		cout << "Move successful! Now Black's turn." << endl;
	}
	return true;
}
void computeValidMoves(int row, int col) {
	validcount = 0; // reset valid moves
	invalidcount = 0; // reset invalid moves
	char piece = board[row][col];

	if (piece == '.') {
		return; // empty square
	}

	bool pieceIsWhite = is_White(piece);

	// Skip if it's not the piece's turn
	if ((white_turn && !pieceIsWhite) || (!white_turn && pieceIsWhite)) {
		return;
	}

	// Check if current player's king is in check
	bool currentlyInCheck = isInCheck(pieceIsWhite, board);

	// Get lowercase piece type
	char pieceType = piece;
	if (piece >= 'A' && piece <= 'Z') {
		pieceType = piece + 32;
	}

	// Try all possible destination squares
	for (int dr = 0; dr < 8; dr++) {
		for (int dc = 0; dc < 8; dc++) {
			// Skip if same square
			if (dr == row && dc == col) continue;

			// Check if move is valid for this piece type
			bool validMove = false;

			if (pieceType == 'p') {
				validMove = isValidPawnMove(col, row, dc, dr, board);
			}
			else if (pieceType == 'r') {
				validMove = isValidRookMove(col, row, dc, dr, board);
			}
			else if (pieceType == 'n') {
				validMove = isValidKnightMove(col, row, dc, dr, board);
			}
			else if (pieceType == 'b') {
				validMove = isValidBishopMove(col, row, dc, dr, board);
			}
			else if (pieceType == 'q') {
				validMove = isValidQueenMove(col, row, dc, dr, board);
			}
			else if (pieceType == 'k') {
				validMove = isValidKingMove(col, row, dc, dr, board);
			}

			if (!validMove) continue;

			// Simulate the move to check if it leaves king in check
			char backup = board[dr][dc];
			board[dr][dc] = piece;
			board[row][col] = '.';

			// Find king position after move
			int king_row, king_col;
			king_pos(pieceIsWhite, king_row, king_col, board);

			// Check if king is under attack after this move
			bool kingInCheck = check_attack(king_row, king_col, !pieceIsWhite, board);

			// Undo the move
			board[row][col] = piece;
			board[dr][dc] = backup;

			// If move doesn't leave king in check, it's valid
			if (!kingInCheck) {
				valid_rows[validcount] = dr;
				valid_col[validcount] = dc;
				validcount++;
			}
			// If king is currently in check and this move doesn't help, mark as invalid
			else if (currentlyInCheck) {
				invalid_rows[invalidcount] = dr;
				invalid_col[invalidcount] = dc;
				invalidcount++;
			}
		}
	}
}
Vector2i getBoardPosition(int mouseX, int mouseY) {
	 return Vector2i(mouseX/SQUARE_SIZE, mouseY/SQUARE_SIZE);
}
string squarecheck(int row, int col) {
	char files[8] = { 'a','b','c','d','e','f','g','h' };
	char ranks[8] = { '1','2','3','4','5','6','7','8' };
	char arr[3];
	arr[0] = files[col];
	arr[1] = ranks[7 - row];
	arr[2] = '\0';
	string square_name = arr;
	return square_name;
}
string piece_name( int row, int col, Sprite blackrook, Sprite blackrook2, Sprite blackknight, Sprite blackknight2,
Sprite blackbishop, Sprite blackbishop2, Sprite blackqueen, Sprite blackking,
Sprite whiterook, Sprite whiterook2, Sprite whiteknight, Sprite whiteknight2,
Sprite whitebishop, Sprite whitebishop2, Sprite whitequeen, Sprite whiteking, Sprite blackpawn[8], Sprite whitepawn[8]
) 
{
	for (int i = 0; i < 8; i++) {
		if (blackpawn[i].getPosition() == Vector2f(col * SQUARE_SIZE, row * SQUARE_SIZE))
			return "Black Pawn";
	}

	for (int i = 0; i < 8; i++) {
		if (whitepawn[i].getPosition() == Vector2f(col * SQUARE_SIZE, row * SQUARE_SIZE))
			return "White Pawn";
	}

	Sprite blackpieces[8] = { blackrook, blackrook2, blackknight, blackknight2,
							  blackbishop, blackbishop2, blackqueen, blackking };
	string b_names[8] = { "Black Rook", "Black Rook", "Black Knight", "Black Knight",
							 "Black Bishop", "Black Bishop", "Black Queen", "Black King" };

	Sprite whitepieces[8] = { whiterook, whiterook2, whiteknight, whiteknight2,
							  whitebishop, whitebishop2, whitequeen, whiteking };
	string w_names[8] = { "White Rook", "White Rook", "White Knight", "White Knight",
							 "White Bishop", "White Bishop", "White Queen", "White King" };

	for (int i = 0; i < 8; i++) {
		if (blackpieces[i].getPosition() == Vector2f(col * SQUARE_SIZE, row * SQUARE_SIZE))
			return b_names[i];
	}

	for (int i = 0; i < 8; i++) {
		if (whitepieces[i].getPosition() == Vector2f(col * SQUARE_SIZE, row * SQUARE_SIZE))
			return w_names[i];
	}
	return "Empty";
}

void startDrag(int mouseX, int mouseY,
	Sprite blackrook, Sprite blackrook2, Sprite blackknight, Sprite blackknight2,
	Sprite blackbishop, Sprite blackbishop2, Sprite blackqueen, Sprite blackking,
	Sprite whiterook, Sprite whiterook2, Sprite whiteknight, Sprite whiteknight2,
	Sprite whitebishop, Sprite whitebishop2, Sprite whitequeen, Sprite whiteking,
	Sprite blackpawn[8], Sprite whitepawn[8])
{
	Vector2i pos = getBoardPosition(mouseX, mouseY);
	int col = pos.x, row = pos.y;

	drag_srow = row;
	drag_scol = col;

	for (int i = 0; i < 8; i++) {
		if (blackpawn[i].getPosition() == Vector2f(col * SQUARE_SIZE, row * SQUARE_SIZE)) {
			isDragging = true; dragged_piece = "blackpawn"; dragged_index = i; originalpos = blackpawn[i].getPosition(); return;
		}
		if (whitepawn[i].getPosition() == Vector2f(col * SQUARE_SIZE, row * SQUARE_SIZE)) {
			isDragging = true; dragged_piece = "whitepawn"; dragged_index = i; originalpos = whitepawn[i].getPosition(); return;
		}
	}

	if (blackrook.getPosition() == Vector2f(col * SQUARE_SIZE, row * SQUARE_SIZE)) { isDragging = true; dragged_piece = "blackrook"; originalpos = blackrook.getPosition(); return; }
	if (blackrook2.getPosition() == Vector2f(col * SQUARE_SIZE, row * SQUARE_SIZE)) { isDragging = true; dragged_piece = "blackrook2"; originalpos = blackrook2.getPosition(); return; }
	if (blackknight.getPosition() == Vector2f(col * SQUARE_SIZE, row * SQUARE_SIZE)) { isDragging = true; dragged_piece = "blackknight"; originalpos = blackknight.getPosition(); return; }
	if (blackknight2.getPosition() == Vector2f(col * SQUARE_SIZE, row * SQUARE_SIZE)) { isDragging = true; dragged_piece = "blackknight2"; originalpos = blackknight2.getPosition(); return; }
	if (blackbishop.getPosition() == Vector2f(col * SQUARE_SIZE, row * SQUARE_SIZE)) { isDragging = true; dragged_piece = "blackbishop"; originalpos = blackbishop.getPosition(); return; }
	if (blackbishop2.getPosition() == Vector2f(col * SQUARE_SIZE, row * SQUARE_SIZE)) { isDragging = true; dragged_piece = "blackbishop2"; originalpos = blackbishop2.getPosition(); return; }
	if (blackqueen.getPosition() == Vector2f(col * SQUARE_SIZE, row * SQUARE_SIZE)) { isDragging = true; dragged_piece = "blackqueen"; originalpos = blackqueen.getPosition(); return; }
	if (blackking.getPosition() == Vector2f(col * SQUARE_SIZE, row * SQUARE_SIZE)) { isDragging = true; dragged_piece = "blackking"; originalpos = blackking.getPosition(); return; }

	if (whiterook.getPosition() == Vector2f(col * SQUARE_SIZE, row * SQUARE_SIZE)) { isDragging = true; dragged_piece = "whiterook"; originalpos = whiterook.getPosition(); return; }
	if (whiterook2.getPosition() == Vector2f(col * SQUARE_SIZE, row * SQUARE_SIZE)) { isDragging = true; dragged_piece = "whiterook2"; originalpos = whiterook2.getPosition(); return; }
	if (whiteknight.getPosition() == Vector2f(col * SQUARE_SIZE, row * SQUARE_SIZE)) { isDragging = true; dragged_piece = "whiteknight"; originalpos = whiteknight.getPosition(); return; }
	if (whiteknight2.getPosition() == Vector2f(col * SQUARE_SIZE, row * SQUARE_SIZE)) { isDragging = true; dragged_piece = "whiteknight2"; originalpos = whiteknight2.getPosition(); return; }
	if (whitebishop.getPosition() == Vector2f(col * SQUARE_SIZE, row * SQUARE_SIZE)) { isDragging = true; dragged_piece = "whitebishop"; originalpos = whitebishop.getPosition(); return; }
	if (whitebishop2.getPosition() == Vector2f(col * SQUARE_SIZE, row * SQUARE_SIZE)) { isDragging = true; dragged_piece = "whitebishop2"; originalpos = whitebishop2.getPosition(); return; }
	if (whitequeen.getPosition() == Vector2f(col * SQUARE_SIZE, row * SQUARE_SIZE)) { isDragging = true; dragged_piece = "whitequeen"; originalpos = whitequeen.getPosition(); return; }
	if (whiteking.getPosition() == Vector2f(col * SQUARE_SIZE, row * SQUARE_SIZE)) { isDragging = true; dragged_piece = "whiteking"; originalpos = whiteking.getPosition(); return; }

	isDragging = false;
	dragged_piece = ""; dragged_index = -1;
}
void moveDraggedPiece(int mouseX, int mouseY,
	Sprite blackpawn[8], Sprite whitepawn[8],
	Sprite& blackrook, Sprite& blackrook2, Sprite& blackknight, Sprite& blackknight2,
	Sprite& blackbishop, Sprite& blackbishop2, Sprite& blackqueen, Sprite& blackking,
	Sprite& whiterook, Sprite& whiterook2, Sprite& whiteknight, Sprite& whiteknight2,
	Sprite& whitebishop, Sprite& whitebishop2, Sprite& whitequeen, Sprite& whiteking)
{
	if (isDragging == false) {
		return;
	}
	Vector2f newPos(mouseX - SQUARE_SIZE / 2, mouseY - SQUARE_SIZE / 2);

	if (dragged_piece == "blackpawn") blackpawn[dragged_index].setPosition(newPos);
	else if (dragged_piece == "whitepawn") whitepawn[dragged_index].setPosition(newPos);
	else if (dragged_piece == "blackrook") blackrook.setPosition(newPos);
	else if (dragged_piece == "blackrook2") blackrook2.setPosition(newPos);
	else if (dragged_piece == "blackknight") blackknight.setPosition(newPos);
	else if (dragged_piece == "blackknight2") blackknight2.setPosition(newPos);
	else if (dragged_piece == "blackbishop") blackbishop.setPosition(newPos);
	else if (dragged_piece == "blackbishop2") blackbishop2.setPosition(newPos);
	else if (dragged_piece == "blackqueen") blackqueen.setPosition(newPos);
	else if (dragged_piece == "blackking") blackking.setPosition(newPos);
	else if (dragged_piece == "whiterook") whiterook.setPosition(newPos);
	else if (dragged_piece == "whiterook2") whiterook2.setPosition(newPos);
	else if (dragged_piece == "whiteknight") whiteknight.setPosition(newPos);
	else if (dragged_piece == "whiteknight2") whiteknight2.setPosition(newPos);
	else if (dragged_piece == "whitebishop") whitebishop.setPosition(newPos);
	else if (dragged_piece == "whitebishop2") whitebishop2.setPosition(newPos);
	else if (dragged_piece == "whitequeen") whitequeen.setPosition(newPos);
	else if (dragged_piece == "whiteking") whiteking.setPosition(newPos);
}
void removeCapturedPiece(int dropRow, int dropCol, string currentPiece,
	Sprite blackpawn[8], Sprite whitepawn[8],
	Sprite& blackrook, Sprite& blackrook2, Sprite& blackknight, Sprite& blackknight2,
	Sprite& blackbishop, Sprite& blackbishop2, Sprite& blackqueen, Sprite& blackking,
	Sprite& whiterook, Sprite& whiterook2, Sprite& whiteknight, Sprite& whiteknight2,
	Sprite& whitebishop, Sprite& whitebishop2, Sprite& whitequeen, Sprite& whiteking)
{
	for (int i = 0; i < 8; i++) {
		if (blackpawn[i].getPosition() == Vector2f(dropCol * SQUARE_SIZE, dropRow * SQUARE_SIZE) && currentPiece != "blackpawn") {
			blackpawn[i].setPosition(-1000, -1000);
		}
		if (whitepawn[i].getPosition() == Vector2f(dropCol * SQUARE_SIZE, dropRow * SQUARE_SIZE) && currentPiece != "whitepawn") {
			whitepawn[i].setPosition(-1000, -1000);
		}
	}

	if (blackrook.getPosition() == Vector2f(dropCol * SQUARE_SIZE, dropRow * SQUARE_SIZE) && currentPiece != "blackrook")
		blackrook.setPosition(-1000, -1000);
	if (blackrook2.getPosition() == Vector2f(dropCol * SQUARE_SIZE, dropRow * SQUARE_SIZE) && currentPiece != "blackrook2")
		blackrook2.setPosition(-1000, -1000);
	if (blackknight.getPosition() == Vector2f(dropCol * SQUARE_SIZE, dropRow * SQUARE_SIZE) && currentPiece != "blackknight")
		blackknight.setPosition(-1000, -1000);
	if (blackknight2.getPosition() == Vector2f(dropCol * SQUARE_SIZE, dropRow * SQUARE_SIZE) && currentPiece != "blackknight2")
		blackknight2.setPosition(-1000, -1000);
	if (blackbishop.getPosition() == Vector2f(dropCol * SQUARE_SIZE, dropRow * SQUARE_SIZE) && currentPiece != "blackbishop")
		blackbishop.setPosition(-1000, -1000);
	if (blackbishop2.getPosition() == Vector2f(dropCol * SQUARE_SIZE, dropRow * SQUARE_SIZE) && currentPiece != "blackbishop2")
		blackbishop2.setPosition(-1000, -1000);
	if (blackqueen.getPosition() == Vector2f(dropCol * SQUARE_SIZE, dropRow * SQUARE_SIZE) && currentPiece != "blackqueen")
		blackqueen.setPosition(-1000, -1000);
	if (blackking.getPosition() == Vector2f(dropCol * SQUARE_SIZE, dropRow * SQUARE_SIZE) && currentPiece != "blackking")
		blackking.setPosition(-1000, -1000);

	if (whiterook.getPosition() == Vector2f(dropCol * SQUARE_SIZE, dropRow * SQUARE_SIZE) && currentPiece != "whiterook")
		whiterook.setPosition(-1000, -1000);
	if (whiterook2.getPosition() == Vector2f(dropCol * SQUARE_SIZE, dropRow * SQUARE_SIZE) && currentPiece != "whiterook2")
		whiterook2.setPosition(-1000, -1000);
	if (whiteknight.getPosition() == Vector2f(dropCol * SQUARE_SIZE, dropRow * SQUARE_SIZE) && currentPiece != "whiteknight")
		whiteknight.setPosition(-1000, -1000);
	if (whiteknight2.getPosition() == Vector2f(dropCol * SQUARE_SIZE, dropRow * SQUARE_SIZE) && currentPiece != "whiteknight2")
		whiteknight2.setPosition(-1000, -1000);
	if (whitebishop.getPosition() == Vector2f(dropCol * SQUARE_SIZE, dropRow * SQUARE_SIZE) && currentPiece != "whitebishop")
		whitebishop.setPosition(-1000, -1000);
	if (whitebishop2.getPosition() == Vector2f(dropCol * SQUARE_SIZE, dropRow * SQUARE_SIZE) && currentPiece != "whitebishop2")
		whitebishop2.setPosition(-1000, -1000);
	if (whitequeen.getPosition() == Vector2f(dropCol * SQUARE_SIZE, dropRow * SQUARE_SIZE) && currentPiece != "whitequeen")
		whitequeen.setPosition(-1000, -1000);
	if (whiteking.getPosition() == Vector2f(dropCol * SQUARE_SIZE, dropRow * SQUARE_SIZE) && currentPiece != "whiteking")
		whiteking.setPosition(-1000, -1000);
}
void dropDraggedPiece(int mouseX, int mouseY,
	Sprite blackpawn[8], Sprite whitepawn[8],
	Sprite& blackrook, Sprite& blackrook2, Sprite& blackknight, Sprite& blackknight2,
	Sprite& blackbishop, Sprite& blackbishop2, Sprite& blackqueen, Sprite& blackking,
	Sprite& whiterook, Sprite& whiterook2, Sprite& whiteknight, Sprite& whiteknight2,
	Sprite& whitebishop, Sprite& whitebishop2, Sprite& whitequeen, Sprite& whiteking,
	Texture& bqueentexture, Texture& wqueentexture)  // <-- ADD THESE TWO PARAMETERS
{
	if (isDragging == false) {
		return;
	}
	Vector2i dropPos = getBoardPosition(mouseX, mouseY);
	int dropRow = dropPos.y;
	int dropCol = dropPos.x;

	bool move_valid = makeMove(drag_scol, drag_srow, dropCol, dropRow, board);

	if (move_valid == true) {
		Vector2f newPos(dropCol * SQUARE_SIZE, dropRow * SQUARE_SIZE);

		removeCapturedPiece(dropRow, dropCol, dragged_piece, blackpawn, whitepawn,
			blackrook, blackrook2, blackknight, blackknight2,
			blackbishop, blackbishop2, blackqueen, blackking,
			whiterook, whiterook2, whiteknight, whiteknight2,
			whitebishop, whitebishop2, whitequeen, whiteking);

		// CHECK FOR PAWN PROMOTION
		char pieceAtDest = board[dropRow][dropCol];

		// White pawn promoted to queen
		if (pieceAtDest == 'Q' && dragged_piece == "whitepawn") {
			whitepawn[dragged_index].setPosition(-1000, -1000); // Hide pawn
			whitequeen.setTexture(wqueentexture);
			whitequeen.setScale(0.13f, 0.13f);
			whitequeen.setPosition(newPos); // Place queen
		}
		// Black pawn promoted to queen
		else if (pieceAtDest == 'q' && dragged_piece == "blackpawn") {
			blackpawn[dragged_index].setPosition(-1000, -1000); // Hide pawn
			blackqueen.setTexture(bqueentexture);
			blackqueen.setScale(0.13f, 0.13f);
			blackqueen.setPosition(newPos); // Place queen
		}
		// Normal move - no promotion
		else {
			if (dragged_piece == "blackpawn") blackpawn[dragged_index].setPosition(newPos);
			else if (dragged_piece == "whitepawn") whitepawn[dragged_index].setPosition(newPos);
			else if (dragged_piece == "blackrook") blackrook.setPosition(newPos);
			else if (dragged_piece == "blackrook2") blackrook2.setPosition(newPos);
			else if (dragged_piece == "blackknight") blackknight.setPosition(newPos);
			else if (dragged_piece == "blackknight2") blackknight2.setPosition(newPos);
			else if (dragged_piece == "blackbishop") blackbishop.setPosition(newPos);
			else if (dragged_piece == "blackbishop2") blackbishop2.setPosition(newPos);
			else if (dragged_piece == "blackqueen") blackqueen.setPosition(newPos);
			else if (dragged_piece == "blackking") blackking.setPosition(newPos);
			else if (dragged_piece == "whiterook") whiterook.setPosition(newPos);
			else if (dragged_piece == "whiterook2") whiterook2.setPosition(newPos);
			else if (dragged_piece == "whiteknight") whiteknight.setPosition(newPos);
			else if (dragged_piece == "whiteknight2") whiteknight2.setPosition(newPos);
			else if (dragged_piece == "whitebishop") whitebishop.setPosition(newPos);
			else if (dragged_piece == "whitebishop2") whitebishop2.setPosition(newPos);
			else if (dragged_piece == "whitequeen") whitequeen.setPosition(newPos);
			else if (dragged_piece == "whiteking") whiteking.setPosition(newPos);
		}

	}
	else {
		if (dragged_piece == "blackpawn") blackpawn[dragged_index].setPosition(originalpos);
		else if (dragged_piece == "whitepawn") whitepawn[dragged_index].setPosition(originalpos);
		else if (dragged_piece == "blackrook") blackrook.setPosition(originalpos);
		else if (dragged_piece == "blackrook2") blackrook2.setPosition(originalpos);
		else if (dragged_piece == "blackknight") blackknight.setPosition(originalpos);
		else if (dragged_piece == "blackknight2") blackknight2.setPosition(originalpos);
		else if (dragged_piece == "blackbishop") blackbishop.setPosition(originalpos);
		else if (dragged_piece == "blackbishop2") blackbishop2.setPosition(originalpos);
		else if (dragged_piece == "blackqueen") blackqueen.setPosition(originalpos);
		else if (dragged_piece == "blackking") blackking.setPosition(originalpos);
		else if (dragged_piece == "whiterook") whiterook.setPosition(originalpos);
		else if (dragged_piece == "whiterook2") whiterook2.setPosition(originalpos);
		else if (dragged_piece == "whiteknight") whiteknight.setPosition(originalpos);
		else if (dragged_piece == "whiteknight2") whiteknight2.setPosition(originalpos);
		else if (dragged_piece == "whitebishop") whitebishop.setPosition(originalpos);
		else if (dragged_piece == "whitebishop2") whitebishop2.setPosition(originalpos);
		else if (dragged_piece == "whitequeen") whitequeen.setPosition(originalpos);
		else if (dragged_piece == "whiteking") whiteking.setPosition(originalpos);
	}

	isDragging = false;
	dragged_piece = "";
	dragged_index = -1;
}
void displayBoard(RenderWindow& window, Sprite blackrook, Sprite blackrook2, Sprite blackknight, Sprite blackknight2,
	Sprite blackbishop, Sprite blackbishop2, Sprite blackqueen, Sprite blackking,
	Sprite whiterook, Sprite whiterook2, Sprite whiteknight, Sprite whiteknight2,
	Sprite whitebishop, Sprite whitebishop2, Sprite whitequeen, Sprite whiteking,
	Sprite blackpawn[8], Sprite whitepawn[8],
	Font& font)
{
	char files[8] = { 'a', 'b', 'c' , 'd', 'e', 'f', 'g' , 'h' };
	char ranks[8] = { '1','2','3','4','5','6','7','8' };

	for (int i = 0; i < 8; i++) {
		for (int j = 0; j < 8; j++) {
			RectangleShape square(Vector2f(SQUARE_SIZE , SQUARE_SIZE));
			square.setPosition(j * SQUARE_SIZE, i * SQUARE_SIZE);

			if ((i + j) % 2 == 0) {
				square.setFillColor(Color(245, 240, 230));
			}
			else {
				square.setFillColor(Color(78, 54, 38));
			}
			if (i == selectedRow && j == selectedCol) {
				square.setFillColor(Color::Green);
			}
			for (int k = 0;k < validcount;k++) {
				if (valid_rows[k] == i && valid_col[k] == j) {
					square.setFillColor(Color::Green);
				}
			}
			for (int k = 0; k < invalidcount; k++) {
				if (invalid_rows[k] == i && invalid_col[k] == j) {
					square.setFillColor(Color::Red);
				}
			}
			window.draw(square);

			Text label;
			label.setFont(font);
			label.setCharacterSize(18);
			label.setFillColor(Color::Black);

			if (i == 7) { 
				label.setString(files[j]);
				label.setPosition(j * 100 + 87, i * 100 + 78);
				window.draw(label);
			}
			if (j == 0) { 
				label.setString(ranks[7 - i]);
				label.setPosition(j * 100 + 6, i * 100 + 4);
				window.draw(label);
			}
		}
	}
	window.draw(blackrook);
	window.draw(blackrook2);
	window.draw(blackknight);
	window.draw(blackknight2);
	window.draw(blackbishop);
	window.draw(blackbishop2);
	window.draw(blackqueen);
	window.draw(blackking);
	for (int i = 0; i < 8; i++) {
		window.draw(blackpawn[i]);
	}
	window.draw(whiterook);
	window.draw(whiterook2);
	window.draw(whiteknight);
	window.draw(whiteknight2);
	window.draw(whitebishop);
	window.draw(whitebishop2);
	window.draw(whitequeen);
	window.draw(whiteking);
	for (int i = 0; i < 8; i++) {
		window.draw(whitepawn[i]);
	}
}
int main() {
	RenderWindow window(VideoMode(800, 800), "Chess Board");

	Texture bpawntexture, brooktexture, bknighttexture, bbishoptexture, bqueentexture, bkingtexture;
	Texture wpawntexture, wrooktexture, wknighttexture, wbishoptexture, wqueentexture, wkingtexture;

	bpawntexture.loadFromFile("b_pawn_2x_ns.png");
	brooktexture.loadFromFile("b_rook_2x_ns.png");
	bknighttexture.loadFromFile("b_knight_2x_ns.png");
	bbishoptexture.loadFromFile("b_bishop_2x_ns.png");
	bqueentexture.loadFromFile("b_queen_2x_ns.png");
	bkingtexture.loadFromFile("b_king_2x_ns.png");
	wpawntexture.loadFromFile("w_pawn_2x_ns.png");
	wrooktexture.loadFromFile("w_rook_2x_ns.png");
	wknighttexture.loadFromFile("w_knight_2x_ns.png");
	wbishoptexture.loadFromFile("w_bishop_2x_ns.png");
	wqueentexture.loadFromFile("w_queen_2x_ns.png");
	wkingtexture.loadFromFile("w_king_2x_ns.png");

	Sprite blackrook(brooktexture);
	Sprite blackrook2(brooktexture);
	Sprite blackknight(bknighttexture);
	Sprite blackknight2(bknighttexture);
	Sprite blackbishop(bbishoptexture);
	Sprite blackbishop2(bbishoptexture);
	Sprite blackqueen(bqueentexture);
	Sprite blackking(bkingtexture);

	Sprite whiterook(wrooktexture);
	Sprite whiterook2(wrooktexture);
	Sprite whiteknight(wknighttexture);
	Sprite whiteknight2(wknighttexture);
	Sprite whitebishop(wbishoptexture);
	Sprite whitebishop2(wbishoptexture);
	Sprite whitequeen(wqueentexture);
	Sprite whiteking(wkingtexture);

	Sprite whitepawn[8];
	Sprite blackpawn[8];
	for (int i = 0; i < 8; i++) {
		blackpawn[i].setTexture(bpawntexture);
		blackpawn[i].setPosition((i * 100), 100);
		blackpawn[i].setScale(0.17f, 0.17f);
		whitepawn[i].setTexture(wpawntexture);
		whitepawn[i].setPosition((i * 100), 600);
		whitepawn[i].setScale(0.17f, 0.17f);

	}

	blackrook.setPosition(0, 0);
	blackrook.setScale(0.13f, 0.15f);
	whiterook.setPosition(0, 700);
	whiterook.setScale(0.13f, 0.15f);
	blackknight.setPosition(100, 0);
	blackknight.setScale(0.13f, 0.13f);
	whiteknight.setPosition(100, 700);
	whiteknight.setScale(0.13f, 0.13f);
	blackbishop.setPosition(200, 0);
	blackbishop.setScale(0.12f, 0.13f);
	whitebishop.setPosition(200, 700);
	whitebishop.setScale(0.12f, 0.13f);
	blackqueen.setPosition(300, 0);
	blackqueen.setScale(0.13f, 0.13f);
	whitequeen.setPosition(300, 700);
	whitequeen.setScale(0.13f, 0.13f);
	blackking.setPosition(400, 0);
	blackking.setScale(0.13f, 0.13f);
	whiteking.setPosition(400, 700);
	whiteking.setScale(0.13f, 0.13f);
	blackbishop2.setPosition(500, 0);
	blackbishop2.setScale(0.12f, 0.13f);
	whitebishop2.setPosition(500, 700);
	whitebishop2.setScale(0.12f, 0.13f);
	blackknight2.setPosition(600, 0);
	blackknight2.setScale(0.13f, 0.13f);
	whiteknight2.setPosition(600, 700);
	whiteknight2.setScale(0.13f, 0.13f);
	blackrook2.setPosition(700, 0);
	blackrook2.setScale(0.13f, 0.15f);
	whiterook2.setPosition(700, 700);
	whiterook2.setScale(0.13f, 0.15f);
	Font font;
	font.loadFromFile("arial_narrow_7.ttf");
	char files[8] = { 'a', 'b', 'c' , 'd', 'e', 'f', 'g' , 'h' };
	char ranks[8] = { '1','2','3','4','5','6','7','8' };

	while (window.isOpen()) {
		Event event;
		while (window.pollEvent(event)) {
			if (event.type == Event::Closed) {
				window.close();
			}
			if (event.type == Event::MouseButtonPressed) {
				Vector2i mousePos = Mouse::getPosition(window);
				startDrag(mousePos.x, mousePos.y, blackrook, blackrook2, blackknight, blackknight2,
					blackbishop, blackbishop2, blackqueen, blackking,
					whiterook, whiterook2, whiteknight, whiteknight2,
					whitebishop, whitebishop2, whitequeen, whiteking,
					blackpawn, whitepawn);
				selectedRow = mousePos.y / SQUARE_SIZE;
				selectedCol = mousePos.x / SQUARE_SIZE;
				computeValidMoves(selectedRow, selectedCol);
				cout << "Clicked square: " << squarecheck(selectedRow, selectedCol)
					<< " , piece: " << piece_name(selectedRow, selectedCol,
						blackrook, blackrook2, blackknight, blackknight2,
						blackbishop, blackbishop2, blackqueen, blackking,
						whiterook, whiterook2, whiteknight, whiteknight2,
						whitebishop, whitebishop2, whitequeen, whiteking,
						blackpawn, whitepawn)
					<< endl;
			}
			if (event.type == Event::MouseButtonReleased) {
				Vector2i mousePos = Mouse::getPosition(window);
				dropDraggedPiece(mousePos.x, mousePos.y, blackpawn, whitepawn,
					blackrook, blackrook2, blackknight, blackknight2,
					blackbishop, blackbishop2, blackqueen, blackking,
					whiterook, whiterook2, whiteknight, whiteknight2,
					whitebishop, whitebishop2, whitequeen, whiteking,
					bqueentexture, wqueentexture);
			}
		}
		if (isDragging == true) {
			Vector2i mousePos = Mouse::getPosition(window);
			moveDraggedPiece(mousePos.x, mousePos.y,
				blackpawn, whitepawn,
				blackrook, blackrook2, blackknight, blackknight2,
				blackbishop, blackbishop2, blackqueen, blackking,
				whiterook, whiterook2, whiteknight, whiteknight2,
				whitebishop, whitebishop2, whitequeen, whiteking);
		}
		window.clear();
		displayBoard(window, blackrook, blackrook2, blackknight, blackknight2,
			blackbishop, blackbishop2, blackqueen, blackking,
			whiterook, whiterook2, whiteknight, whiteknight2,
			whitebishop, whitebishop2, whitequeen, whiteking,
			blackpawn, whitepawn, font);
		window.display();
	}
	return 0;
}