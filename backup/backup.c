#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdbool.h>
#include <time.h>

#include "gfx.h"
//#include "tetrisfunc.h"

#define ROWS 20
#define COLS 10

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

int main()
{
	//seed random time
	srand(time(NULL));

	//define board by rows, cols
	int currentboard[ROWS][COLS];
	
	//initialize board states
	init_board(currentboard);

	//open gfx window
	int wd = 500, ht = 600;
	int grid_wd = 0.6 * wd;
	int text_x = 0.75 * wd, text_y = 0.1 * ht;

	gfx_open(wd, ht, "Tetris");

	//size of the grid squares
	int block_wd = grid_wd / COLS, block_ht = ht / ROWS;

	//create piece selections
	Piece templates[7] = 
	{
		//Long bar
		{1, {{1,1,1,1},{0,0,0,0},{0,0,0,0},{0,0,0,0}}, 0, COLS / 2 - 2, false},
		//T piece
		{2, {{0,1,0,0},{1,1,1,0},{0,0,0,0},{0,0,0,0}}, 0, COLS / 2 - 2, false},
		//2x2 Square
		{3, {{1,1,0,0},{1,1,0,0},{0,0,0,0},{0,0,0,0}}, 0, COLS / 2 - 2, false},
		//Z shape 1
		{4, {{0,1,1,0},{1,1,0,0},{0,0,0,0},{0,0,0,0}}, 0, COLS / 2 - 2, false},
		//Z shape 2
		{5, {{1,1,0,0},{0,1,1,0},{0,0,0,0},{0,0,0,0}}, 0, COLS / 2 - 2, false},
		//Backwards L
		{6, {{1,1,1,0},{0,0,1,0},{0,0,0,0},{0,0,0,0}}, 0, COLS / 2 - 2, false},
		//L shape
		{7, {{1,1,1,0},{1,0,0,0},{0,0,0,0},{0,0,0,0}}, 0, COLS / 2 - 2, false},
	};

	//init score
	int score = 0;

	int loopcount = 0;
	//rate of falling blocks
	int velocity = 100;
	bool game_over = false;
	//enter game loop
	while(!game_over){	
		//place shape
		Piece p = spawn_piece(templates, 7);

		if(loser(currentboard)){
			game_over = true;
			break;
		}
		while(!p.placed && !game_over){

			//draw boardstate
			display_board(currentboard, grid_wd, ht, block_wd, block_ht,score, text_x, text_y);
			draw_current(&p, block_wd, block_ht);

			if(gfx_event_waiting()){
				int c = gfx_wait();	

				if(c == 'q'){
					game_over = true;
					break;
				}
				else if(c == 'a' || c == 81) {
					if(can_move(currentboard, &p, 0,-1)){
						p.col--;
					}
				}
				else if(c == 's' || c == 84) {
					if(can_move(currentboard, &p, 1,0)){
						p.row++;
					}
				}
				else if(c == 'd' || c == 83) {
					if(can_move(currentboard, &p, 0,1)) {
						p.col++;
					}
				}
				else if(c == 'r' || c == ' ') {
					if(can_rotate(currentboard, p)){
						rotate(&p);
					}
				}
			}


			loopcount++;
			if(loopcount < velocity) continue;
			fall(currentboard, &p);
			loopcount /= velocity;

		}
		//once placed, check if any rows are full (every index = 1)
		update_rows(currentboard, &score, &velocity);

	}	

	gfx_clear();

	gridlines(grid_wd, ht, block_wd, block_ht);
	draw_placed(currentboard, block_wd, block_ht);
	display_sidebar(score, text_x, text_y);
	gfx_color(255,0,0);
	gfx_text(text_x, text_y + 200, "GAME OVER");
	gfx_flush();

	usleep(2000000);
	return 0;
}

//initialize the board
void init_board(int board[][COLS])
{
	for(int i = 0; i < ROWS; i++){
		for(int j = 0; j < COLS; j++){
			board[i][j] = 0;
		}
	}
}

//draw gridlines on the screen
void gridlines(int wd, int ht, int block_wd, int block_ht)
{
	gfx_color(255,255,255);
	for(int i = 0; i <= COLS; i++){
		gfx_line(i * block_wd, 0, i * block_wd, ht);
	}
	for(int j = 0; j <= ROWS; j++){
		gfx_line(0, j * block_ht, wd, j * block_ht);
	}
}

//draw a block at given location
void draw_block(int x, int y, int block_wd, int block_ht)
{
	gfx_line(x, y, x, y + block_ht);
	gfx_line(x, y, x + block_wd, y);
	gfx_line(x + block_wd, y, x + block_wd, y + block_ht);
	gfx_line(x, y + block_ht, x , y + block_ht);
	gfx_circle(x + block_wd / 2, y + block_ht / 2, block_wd / 8);
	gfx_circle(x + block_wd / 2, y + block_ht / 2, block_wd / 4);
	gfx_circle(x + block_wd / 2, y + block_ht / 2, block_wd / 2);
}

void draw_placed(int board[][COLS], int block_wd, int block_ht)
{
	//draw frozen
	gfx_color(255,0,255);
	for(int i = 0; i < ROWS; i++){
		for(int j = 0; j < COLS; j++){
			//if a block is taken, fill it with color
			if (board[i][j] == 1) draw_block(j * block_wd, i * block_ht, block_wd, block_ht);
		}
	
	}
}

void draw_current(Piece *p, int block_wd, int block_ht)
{
	gfx_color(255,255,0);
	for(int r = 0; r < 4; r++){
		for(int c = 0; c < 4; c++){
			if(p->shape[r][c] == 1){
				int x = (p->col + c) * block_wd;
				int y = (p->row + r) * block_ht;
				draw_block(x,y,block_wd,block_ht);
			}
		}
	}
}

bool can_move(int board[][COLS], Piece *p, int dr, int dc)
{
	//for each element of the piece
	for(int i = 0; i < 4; i++){
		for(int j = 0; j < 4; j++){
			if(p->shape[i][j] == 0) continue;
			//Shifting that piece over by (dc, dr)
			int next_r = p->row + i + dr;
			int next_c = p->col + j + dc;
			if(next_r >= ROWS || next_r < 0 || next_c < 0 || next_c >= COLS) return false;
			if(board[next_r][next_c] == 1) return false;
		}
	}
	return true;
}

void lock_piece(int board[][COLS], Piece *p)
{
	for(int i = 0; i < 4; i++){
		for(int j = 0; j < 4; j++){
			if(p->shape[i][j] == 0) continue;
			int board_r = p->row + i;
			int board_c = p->col + j;
			board[board_r][board_c] = 1;
		}
	}
}


void fall(int board[][COLS], Piece *p)
{
	//check if it is "locked" - below any 1 on the grid shape is a 1)
	if(!can_move(board, p, 1, 0)){
		p->placed = true;
		lock_piece(board, p);
	}
	else p->row++;
}

			
void rotate(Piece *p)
{
	if(p->id == 3) return;
	for(int i = 0; i < 4; i++){
		for(int j = i + 1; j < 4; j++){
			int temp = p->shape[i][j];
			p->shape[i][j] = p->shape[j][i];
			p->shape[j][i] = temp;
		}
	}
	for(int i = 0; i < 4; i++){
		int start = 0, end = 4 - 1;
		while(start < end){
			int temp = p->shape[i][start];
			p->shape[i][start] = p->shape[i][end];
			p->shape[i][end] = temp;
			start++;
			end--;
		}
	}

	for(int i = 0; i < 4; i++){
		for(int j = 0; j < 4; j++){
		if(p->row + i >= ROWS) p->row--;
		if(p->row + i < 0) p->row++;
		if(p->col + j >= COLS) p->col--;
		if(p->col + j < 0) p->col++;
		}
	}
}

bool can_rotate(int board[][COLS], Piece p)
{
	Piece test = p;
	rotate(&test);
	for(int i = 0; i < 4; i++){
		for(int j = 0; j < 4; j++){
			if(test.shape[i][j] == 0) continue;
			int r = test.row + i;
			int c = test.col + j;
			if(r >= ROWS || r < 0 || c < 0 || c >= COLS) return false;
			if(board[r][c] == 1) return false;
		}
	}
	return true;
}


//generate random block shape from struct bag
Piece spawn_piece(Piece templates[], const int NUM_PIECES)
{
	Piece p = templates[(rand() % NUM_PIECES)];	
	return p;
}

void shift_down(int board[][COLS], int row)
{
	for(int i = row - 1; i >= 0; i--){
		for(int j = 0; j < COLS; j++){
			board[i + 1][j] = board[i][j];
		}
	}
}

void update_rows(int board[][COLS], int *score, int *velocity)
{
	for(int i = ROWS - 1; i > 0; i--){
		bool full = true;
		for(int j = 0; j < COLS; j++){
			//if row is not full skip
			if(board[i][j] == 0){
				full = false;
				break;
			}
		}
		if(!full) continue;
		//row is full!
		for(int k = 0; k < COLS; k++){
			//clear the row
			board[i][k] = 0;
		}
		shift_down(board, i);
		*score += 100;
		*velocity -= 5;
		if(*velocity < 5) *velocity = 5;

		//catch back to back rows
		i++;
	}
}

void display_board(int board[][COLS], int grid_wd, int ht, int block_wd, int block_ht, int score, int text_x, int text_y)
{
	gfx_clear();
	gridlines(grid_wd, ht, block_wd, block_ht);
	draw_placed(board, block_wd, block_ht);
	display_sidebar(score, text_x, text_y);
	usleep(10000);
}

void display_sidebar(int score, int x, int y)
{
	gfx_color(0, 255, 255);
	gfx_text(x,y, "TETRIS");
	char str[30];
	snprintf(str, sizeof(str), "SCORE: %d", score);
	gfx_text(x,y + 50, str);
}

bool loser(int board[][COLS])
{
	for(int i = 0; i < COLS; i++){
		if(board[0][i] == 1) return true;
	}
	return false;
}

