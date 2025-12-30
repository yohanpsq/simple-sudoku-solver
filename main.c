#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#define SIZE 9

int load_grid(const char *filename, int grid[SIZE][SIZE]) { // return 0 if the file failed to load ; if not, add the numbers to the grid and return 1
    FILE *f = fopen(filename, "rt");
    if (f==NULL) {
        return 0;
    }
    for (int r=0 ; r<SIZE ; r++) {
        for (int c=0 ; c<SIZE ; c++) {
            fscanf(f, "%d", &grid[r][c]);   // add the numbers of the .txt to the grid
        }
    }
    fclose(f);
    return 1;
}

void print_grid(int grid[SIZE][SIZE]) {     // draw the grid with box lines
    for (int r=0 ; r<SIZE ; r++) {
        for (int c=0 ; c<SIZE ; c+=3) {
            if (c==0 || c==3) printf("%d %d %d | ", grid[r][c], grid[r][c+1], grid[r][c+2]);
            else printf("%d %d %d", grid[r][c], grid[r][c+1], grid[r][c+2]);
        }
        printf("\n");
        if (r%3==2 && r<SIZE-1) printf("------+-------+------\n");
    }
}

int is_valid(int grid[SIZE][SIZE], int row, int col, int num) {     // return 1 if the number can be placed at (row,col) and 0 otherwise
    // check the entire row
    for (int r=0 ; r<SIZE ; r++) if (grid[r][col] == num) return 0;
    
    // check the entire column
    for (int c=0 ; c<SIZE ; c++) if (grid[row][c] == num) return 0;
    
    // check the surrouding box
    int startRow = row - row % 3;
    int startCol = col - col % 3;
    for (int r = 0; r < 3; r++) {
        for (int c = 0; c < 3; c++) {
            if (grid[startRow + r][startCol + c] == num) return 0;
        }
    }
    
    return 1;
}

int solve(int grid[SIZE][SIZE]) {       // recursive function
    int row = -1, col = -1;
    int empty = 0;

    for (int r = 0; r < SIZE; r++) {
        for (int c = 0; c < SIZE; c++) {
            if (grid[r][c] == 0) {
                row = r;
                col = c;
                empty = 1;
                // try numbers 1 to 9 for this empty cell
                for (int num = 1; num <= SIZE; num++) {
                    if (is_valid(grid, row, col, num)) { // check if the number can be placed
                        grid[row][col] = num;   // place it
                        if (solve(grid)) return 1;  // check if the grid can be solved (recursive algorithm)
                        grid[row][col] = 0;     // if it failed, remove the number and place 0 instead
                    }
                }
                // no number fits here: trigger backtrack
                return 0;
            }
        }
    }

    // no empty cells found: grid solved
    return 1;
}


int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Add the .txt file at the end of the bash command\n");
        return EXIT_FAILURE;
    }
    
    int grid[SIZE][SIZE] = {0};     // creation of the grid with only 0s
    
    if (load_grid(argv[1], grid)) {
        clock_t start = clock();
        if (solve(grid)) {
            clock_t end = clock();
            double time_spent = (double)(end - start) / CLOCKS_PER_SEC;
            print_grid(grid);
            printf("\n Compute time: %f seconds\n", time_spent);
            return EXIT_SUCCESS;
        } else {
            fprintf(stderr, "No solution found for the grid.\n");
            return EXIT_FAILURE;
        }
    } else {
        fprintf(stderr, "Failed to load grid from '%s'.\n", argv[1]);
        return EXIT_FAILURE;
    }
}
