//cse-20311-01 - jkelly39 - jeremy Kelly - tetrisfunc.c
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdbool.h>
#include <time.h>

#include "gfx.h"
#include "tetrisfunc.h"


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
//gfx2 was buggy, so this is my new fill_rectangle function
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

//draw the unplaced piece
void draw_current(Piece *p, int block_wd, int block_ht)
{
	gfx_color(255,255,0);
	for(int r = 0; r < SIZE; r++){
		for(int c = 0; c < SIZE; c++){
			if(p->shape[r][c] == 1){
				int x = (p->col + c) * block_wd;
				int y = (p->row + r) * block_ht;
				draw_block(x,y,block_wd,block_ht);
			}
		}
	}
}

//determine if a piece can move by (x,y)
bool can_move(int board[][COLS], Piece *p, int dr, int dc)
{
	//for each element of the piece
	for(int i = 0; i < SIZE; i++){
		for(int j = 0; j < SIZE; j++){
			if(p->shape[i][j] == 0) continue;
			//Shifting that piece over by (dc, dr)
			int next_r = p->row + i + dr;
			int next_c = p->col + j + dc;
			//out of bounds
			if(next_r >= ROWS || next_r < 0 || next_c < 0 || next_c >= COLS) return false;
			//something in the way
			if(board[next_r][next_c] == 1) return false;
		}
	}
	return true;
}

//make a placed piece stuck
void lock_piece(int board[][COLS], Piece *p)
{
	for(int i = 0; i < SIZE; i++){
		for(int j = 0; j < SIZE; j++){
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

//rotate on input
void rotate(Piece *p)
{
	//skip square
	if(p->id == 3) return;

	//tranpose
	for(int i = 0; i < SIZE; i++){
		for(int j = i + 1; j < SIZE; j++){
			int temp = p->shape[i][j];
			p->shape[i][j] = p->shape[j][i];
			p->shape[j][i] = temp;
		}
	}
	
	//reverse rows
	for(int i = 0; i < SIZE; i++){
		int start = 0, end = SIZE - 1;
		while(start < end){
			int temp = p->shape[i][start];
			p->shape[i][start] = p->shape[i][end];
			p->shape[i][end] = temp;
			start++;
			end--;
		}
	}
	
	//adjust position if would be out of bounds
	for(int i = 0; i < SIZE; i++){
		for(int j = 0; j < SIZE; j++){
		if(p->row + i >= ROWS) p->row--;
		if(p->row + i < 0) p->row++;
		if(p->col + j >= COLS) p->col--;
		if(p->col + j < 0) p->col++;
		}
	}
}

//use a test piece to determine if rotation would be legal
bool can_rotate(int board[][COLS], Piece p)
{
	Piece test = p;
	rotate(&test);
	for(int i = 0; i < SIZE; i++){
		for(int j = 0; j < SIZE; j++){
			if(test.shape[i][j] == 0) continue;
			int r = test.row + i;
			int c = test.col + j;
			//out of bounds
			if(r >= ROWS || r < 0 || c < 0 || c >= COLS) return false;
			//can't rotate into a filled block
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

//shift board down 
void shift_down(int board[][COLS], int row)
{
	for(int i = row - 1; i >= 0; i--){
		for(int j = 0; j < COLS; j++){
			board[i + 1][j] = board[i][j];
		}
	}
}

//check for full rows, shift the board, score accordingly
void update_rows(int board[][COLS], int *score, int *velocity)
{
	int count = 0;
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
		count++;
		//catch back to back rows
		i++;
	}
	switch(count){
		case 1:
			*score += 100;
			*velocity -= 5;
			if(*velocity < 5) *velocity = 5;
			break;
		case 2:
			*score += 250;
			*velocity -= 5;
			if(*velocity < 5) *velocity = 5;
			break;
		case 3:
			*score += 400;
			*velocity -= 5;
			if(*velocity < 5) *velocity = 5;
			break;
		case 4:
			*score += 500;
			*velocity -= 5;
			if(*velocity < 5) *velocity = 5;
			break;
		default:
			return;
	}
}

void display_board(int board[][COLS], int grid_wd, int ht, int block_wd, int block_ht, int score, int text_x, int text_y)
{
	//display static pieces of the board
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

//check if lost
bool loser(int board[][COLS])
{
	for(int i = 0; i < COLS; i++){
		//if a piece hits the top
		if(board[0][i] == 1) return true;
	}
	return false;
}

