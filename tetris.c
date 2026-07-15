//cse-20311-01 -jkelly39 - jeremy kelly - project.c
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdbool.h>
#include <time.h>

#include "gfx.h"
#include "tetrisfunc.h"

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
	bool open = true;
	bool game_over = false;
	//enter game loop
	while(open){	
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
					open = false;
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
	if(game_over){
		gfx_clear();

		gridlines(grid_wd, ht, block_wd, block_ht);
		draw_placed(currentboard, block_wd, block_ht);
		display_sidebar(score, text_x, text_y);
		gfx_color(255,0,0);
		gfx_text(text_x, text_y + 200, "GAME OVER");
		gfx_flush();

		usleep(2000000);
	}

	return 0;
}

