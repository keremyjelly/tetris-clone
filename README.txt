jkelly39 README.txt for final mini project

Controls:
move the block with these controls:
   Left - 'a' or left arrow
   Right - 'd' or right arrow
   Left - 's' or down arrow
   rotate - 'r' or spacebar

quit with 'q' or lose the game by a block reaching the top row

gfx2 was buggy, so i went back to gfx and built my own proxy of gfx_fill_rectangle with 2 circles in the middle. Got a cool design out of it too.

My general idea behind the game was to pretend as though I was doing something like crossword or Game of Life using 1s and 0s to represent the spaces and then take that information and overlay it onto gfx

You shouldn't be able to rotate into another block, and rotation is protected at the edges by shifting the block appropriately.

Future updates I think I could make include a high-score feature that saves and writes in a new highscore when you beat the current one. I think it'd be pretty simple to use FILE I/O and compare.
I also want to try and move the board into its own struct, storing the rows, grid square dimensions and array in one accessible struct rather than having to have such massive function calls.

I also want to cite the Geeks for Geeks article I used to rotate the block by 90 degrees. The logic behind it was pretty interesting, just a transpose of the matrix and reversing the rows.
https://www.geeksforgeeks.org/dsa/rotate-a-matrix-by-90-degree-in-clockwise-direction-without-using-any-extra-space/

Besides that, I think my comments do a decent job explaining each function's general logic. Enjoy and thanks!
