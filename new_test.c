//apparently i gotta write comments
#include <stdio.h>
#define BOARD_W 4
#define BOARD_H 4
#define MAX_CELLS (BOARD_W*BOARD_H)
#define SHAPE_COUNT 3

typedef struct{
    int *cells;
    int width;
    int height;
}Shape;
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
int can_place(int *board,int *shape,int sw,int sh,int row,int col){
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
    int score=0;
    for(int i=0;i<MAX_CELLS;i++){
        if(board[i]==1)
            score++;
    }
    return score;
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
void choose_bottom3(int *board,Shape shapes[SHAPE_COUNT],int bot3[3]){
    int values[SHAPE_COUNT];
    int temp[MAX_CELLS];
    for(int s=0;s<SHAPE_COUNT;s++){

        int best=-1;
        for(int row=0;row<BOARD_H;row++){
            for(int col=0;col<BOARD_W;col++){

                for(int i=0;i<MAX_CELLS;i++)
                    temp[i]=board[i];

                if(can_place(temp,shapes[s].cells,shapes[s].width,shapes[s].height,row,col)){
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