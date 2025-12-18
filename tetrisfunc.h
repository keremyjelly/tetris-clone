//cse-20311-01 -jkelly39 - jeremy kelly - tetrisfunc.h
//Header File for Tetris Program
#define ROWS 20
#define COLS 10
#define SIZE 4

typedef struct {
	int id;
	int shape[4][4];
	int row;
	int col;
	bool placed;
} Piece;

void init_board(int board[][COLS]);
void gridlines(int wd, int ht, int block_wd, int block_ht);
void draw_block(int x, int y, int block_wd, int block_ht);
void draw_placed(int board[][COLS], int block_wd, int block_ht);
void draw_current(Piece *p, int block_wd, int block_ht);
bool can_move(int board[][COLS], Piece *p, int dx, int dy);
void lock_piece(int board[][COLS], Piece *p);
void fall(int board[][COLS], Piece *p);
void rotate(Piece *p);
bool can_rotate(int board[][COLS], Piece p);
void shift_down(int board[][COLS], int row);
void update_rows(int board[][COLS], int *score, int *velocity);
Piece spawn_piece(Piece templates[], const int NUM_PIECES);
void display_sidebar(int score, int x, int y);
void display_board(int board[][COLS], int grid_wd, int ht, int block_wd, int block_ht, int score, int text_x, int text_y);
bool loser(int board[][COLS]);
