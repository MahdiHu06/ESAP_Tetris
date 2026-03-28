//apparently i gotta write comments
#include <stdio.h>
#include "heuristic.h"
#define BOARD_W 10
#define BOARD_H 20
#define MAX_CELLS (BOARD_W*BOARD_H)
#define SHAPE_COUNT 3

<<<<<<< HEAD:new_test.c
typedef struct{
    int *cells;
    int width;
    int height;
}Shape;

int can_place(int *board,int *shape,int sw,int sh,int row,int col){
=======
/*
for all shapes S
    worst_opp;
    for all rotation R in S
        for the columns in C
            placement
            if valid_placement
                score = evaluate(board_after)
                if score>worst_opp
                    worst_opp= score;
    shape_val[s]=best_for_opponent;
choose shapes with lowest shape_val
return worst 3 fro opp

for each shape:
    simulate all placements
    find opponent best placement score
    record shape value

sort shapes by value (ascending)
return worst 3
*/
void bitmask_to_shape(int bitmask, Shape *out){

    int min_r = 4, max_r = -1;
    int min_c = 4, max_c = -1;

    // find bounding box
    for(int r=0;r<4;r++){
        for(int c=0;c<4;c++){
            if((bitmask >> (4*r+c)) & 1){
                if(r < min_r) min_r = r;
                if(r > max_r) max_r = r;
                if(c < min_c) min_c = c;
                if(c > max_c) max_c = c;
            }
        }
    }

    int h = max_r - min_r + 1;
    int w = max_c - min_c + 1;

    // Clear output cells
    for(int r=0;r<4;r++)
        for(int c=0;c<4;c++)
            out->cells[r][c] = 0;

    // Copy cropped shape into out->cells
    for(int r=0;r<h;r++){
        for(int c=0;c<w;c++){
            int orig_r = r + min_r;
            int orig_c = c + min_c;
            out->cells[r][c] =
                (bitmask >> (4*orig_r+orig_c)) & 1;
        }
    }

    out->width = w;
    out->height = h;
}

void grid_to_flat(Grid *g, int *flat){
    for(int r = 0; r < BOARD_H; r++){
        for(int c = 0; c < BOARD_W; c++){
            flat[r*BOARD_W + c] = (g->c[r][c] > 0) ? 1 : 0;
        }
    }
}

int will_place(int *board,int *shape,int sw,int sh,int row,int col){
>>>>>>> 686d1f6 (MOre basic framework, needs a bit more edititng):src/heuristic.c
    for(int i=0;i<sh;i++){
        for(int j=0;j<sw;j++){
            if(shape[i*sw+j]==1){
                int r=row+i;
                int c=col+j;
                if(r>=BOARD_H||c>=BOARD_W||board[r*BOARD_W+c]==1)
                    return 0;
            }
        }
    }
    return 1;
}

// Simulates placement on temp board
void simulate_place(int *board,int *shape,int sw,int sh,int row,int col){
    for(int i=0;i<sh;i++){
        for(int j=0;j<sw;j++){
            if(shape[i*sw+j]==1)
                board[(row+i)*BOARD_W+(col+j)]=1;
        }
    }
}


//Simple evaluation function (maybe we can use stronger logic, or Mahdi will do it)
//This should work
int evaluate_board(int *board){
    int height_score = 0;
    int holes = 0;

<<<<<<< HEAD:new_test.c
=======
    for(int c=0;c<BOARD_W;c++){
        int seen_block = 0;
        for(int r=BOARD_H-1;r>=0;r--){
            if(board[r*BOARD_W+c]){
                seen_block = 1;
                height_score += r;
            } else if(seen_block){
                holes++;
            }
        }
    }

    return height_score + holes*10;
}
/*
temp = current game state

takes the board and logics it

for every shape in SHAPE_ARRAY
    simulate all placements
    find opponent best placement score
    record shape value

choose shapes with lowest shape_val
*/
>>>>>>> 686d1f6 (MOre basic framework, needs a bit more edititng):src/heuristic.c
void choose_bottom3(int *board,Shape shapes[SHAPE_COUNT],int bot3[3]){
    int values[SHAPE_COUNT];
    int temp[MAX_CELLS];
    for(int s=0;s<SHAPE_COUNT;s++){

        int best=-1;
        for(int row=0;row<BOARD_H;row++){
            for(int col=0;col<BOARD_W;col++){

                for(int i=0;i<MAX_CELLS;i++)
                    temp[i]=board[i];

                if(will_place(temp,shapes[s].cells,shapes[s].width,shapes[s].height,row,col)){
                    simulate_place(temp,shapes[s].cells,shapes[s].width,shapes[s].height,row,col);
                    int v=evaluate_board(temp);
                    if(v>best) best=v;
                }
            }
        }
        values[s]=best;
    }

    int idx[SHAPE_COUNT]={0,1,2};

    for(int i=0;i<SHAPE_COUNT-1;i++){
        for(int j=i+1;j<SHAPE_COUNT;j++){
            if(values[idx[j]]>values[idx[i]]){
                int t=idx[i];
                idx[i]=idx[j];
                idx[j]=t;
            }
        }
    }
    bot3[0]=idx[0];
    bot3[1]=idx[1];
    bot3[2]=idx[2];
<<<<<<< HEAD:new_test.c
}


int main(){

    int board[MAX_CELLS]={0};

    int s1[4]={
            1,1,
            1,1
    };
    int s2[3]={1,1,1};
    int s3[2]={1,1};

    //make multiple shapes after consulting with the guy whos making it
    Shape shapes[SHAPE_COUNT]={
        {s1,2,2},
        {s2,3,1},
        {s3,2,1}
    };

    int bot3[3];

    choose_bottom3(board,shapes,bot3);

    printf("Top 3: %d %d %d\n",bot3[0],bot3[1],bot3[2]);

    return 0;
}
=======
}
>>>>>>> 686d1f6 (MOre basic framework, needs a bit more edititng):src/heuristic.c
