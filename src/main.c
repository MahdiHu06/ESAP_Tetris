#include <stdlib.h>
#include <stdio.h>
#include "engine.h"
#include "heuristic.h"
#include "pico/stdlib.h"
#define BOARD_W 10
#define BOARD_H 20
#define rep(i,a,b) for(int i=(a);i<(b);i++)
#define min(a,b) ((a)<(b)?(a):(b))

const int LEVEL_SPEED[30] = {
        48,43,38,33,28,23,18,13,8,
        6,5,5,5,4,4,4,3,3,3,
        2,2,2,2,2,2,2,2,2,2,1
};
const int PTS[5] = {0,40,100,300,1200};
const int PCOLOR[7] = {1,1,2,2,3,1,3};
const int PIECES[28] = {
        0b0000000011110000, //I
        0b0100010001000100,
        0b0000000011110000,
        0b0100010001000100,
        0b0000000001100110, //O
        0b0000000001100110,
        0b0000000001100110,
        0b0000000001100110,
        0b0000000011101000, //J
        0b0000010001000110,
        0b0000001011100000,
        0b0000110001000100,
        0b0000000011100010, //L
        0b0000011001000100,
        0b0000100011100000,
        0b0000010001001100,
        0b0000000011000110, //S
        0b0000010011001000,
        0b0000000011000110,
        0b0000010011001000,
        0b0000000011100100, //T
        0b0000010001100100,
        0b0000010011100000,
        0b0000010011000100,
        0b0000000001101100, //Z
        0b0000100011000100,
        0b0000000001101100,
        0b0000100011000100
};


typedef struct{ int L,R,D,Z,X; } Input;
//L,R,Z,X are edge triggered
//D is level triggered

int in_bounds( int x, int y ){ return 0 <= x && x < BOARD_W && 0 <= y; }
int can_place( Grid* g, Piece* p ){
        int i = 4 * p->type + p->rot;
        int px = p->x, py = p->y;
        rep(y,0,4) rep(x,0,4) if( (PIECES[i] >> (4*y + x))&1 ){
                if( !in_bounds(px+x,py+y) ) return 0;
                if( py+y >= BOARD_H ) continue;
                if( g->c[py+y][px+x] > 0 ) return 0;
        }
        return 1;
}
void lock_piece( Grid* g, Piece* p ){
        int i = 4 * p->type + p->rot;
        int px = p->x, py = p->y;
        rep(y,0,4) rep(x,0,4) if( (PIECES[i] >> (4*y + x))&1 ){
                if( py+y >= BOARD_H ) continue;
                g->c[py+y][px+x] = PCOLOR[p->type];
        }
}
int clear_lines( Grid* g ){
        int lc = 0;
        rep(y,0,BOARD_H){
                int all = 1;
                rep(x,0,BOARD_W) if( g->c[y][x] == 0 ){ all = 0; break; }
                if( all ){ lc += 1; continue; }
                rep(x,0,BOARD_W) g->c[y-lc][x] = g->c[y][x];
        }
        rep(y,BOARD_H-lc,BOARD_H) rep(x,0,BOARD_W) g->c[y][x] = 0;
        return lc;
}

void rot_piece( Piece* p, int d ){ p->rot = (p->rot + 4 + d)%4; }
void mv_piece( Piece* p, int dx, int dy ){ p->x += dx; p->y += dy; }
void update_gravity_rst( State* state ){ state -> gravity_rst = LEVEL_SPEED[ state -> lines / 10 ]; }
uint32_t nxt_rng( uint32_t x ){ return (x>>1) ^ ((x&1) * 0x80200003); }

void new_piece( State* state ){
        state->cur = (Piece){3,18,0,state->nxt_type};
        int flat[MAX_CELLS];
        grid_to_flat(&state->grid, flat);

        Shape shapes[7];

        for(int t=0; t<7; t++){
                int bitmask = PIECES[4*t];  // rotation 0
                bitmask_to_shape(bitmask, &shapes[t]);
        }

        int worst3[3];
        choose_bottom3(flat, shapes, worst3);
        // choose the worst piece
        int t1 = worst3[0];
        if( state->nxt_type == t1 ){
                state->rng = nxt_rng(state->rng);
                t1 = state->rng % 7;
        }
        state->nxt_type = t1;
}
void init_state( State* state, uint32_t seed ){
        state->score = 0;
        state->lines = 0;
        rep(y,0,BOARD_H) rep(x,0,BOARD_W) (state->grid).c[y][x] = 0;
        state->gravity_rst = LEVEL_SPEED[0];
        state->gravity = state->gravity_rst;
        state->rng = seed;
        state->alive = 1;
        new_piece(state); new_piece(state);
}

void update( State* state, const Input* input ){
        if( !state->alive ) return;
        Piece* p = &state->cur;
        Grid* g = &state->grid;
        if( input -> L ){
                mv_piece( p,-1,0 );
                if( !can_place(g,p) ) mv_piece( p,+1,0 );
        } else if( input -> R ){
                mv_piece( p,+1,0 );
                if( !can_place(g,p) ) mv_piece( p,-1,0 );
        }
        if( input -> Z ){
                rot_piece( p,+1 );
                if( !can_place(g,p) ) rot_piece( p,-1 );
        } else if( input -> X ){
                rot_piece( p,-1 );
                if( !can_place(g,p) ) rot_piece( p,+1 );
        }
        if( input -> D ) state->gravity = min(state->gravity,2);

        state->gravity--;
        if( state->gravity == 0 ){
                state->gravity = state->gravity_rst;
                mv_piece( p,0,-1 );
                if( !can_place(g,p) ){
                        mv_piece( p,0,+1 );
                        if( !can_place(g,p) ){ state->alive = 0; } //end game
                        
                        lock_piece(g,p);
                        int lc = clear_lines(g);
                        if( lc > 0 ){
                                state->lines += lc;
                                state->score += PTS[lc] * (1 + (state->lines/10));
                                state->gravity_rst = LEVEL_SPEED[state->lines/10];
                                state->gravity = min(state->gravity,state->gravity_rst);
                        }
                        new_piece(state);
                }
        }
}


void state_log( State* s ){
        Grid* g = &s->grid;
        Piece*p = &s->cur;
        for(int y = BOARD_H - 1; y >= 0; y-- ){
                rep(x,0,BOARD_W){
                        int c = g->c[y][x];
                        int live = 0;

                        int dx = x - p->x;
                        int dy = y - p->y;
                        if( 0 <= dx && dx < 4 && 0 <= dy && dy < 4 ){
                                int i = 4 * p->type + p->rot;
                                if( (PIECES[i] >> (4*dy + dx))&1 ){
                                        c = PCOLOR[p->type];
                                        live = 1;
                                }
                        }

                        if( c == 1 ) printf( "\033[;91m" );
                        if( c == 2 ) printf( "\033[;92m" );
                        if( c == 3 ) printf( "\033[;94m" );

                        char out;
                        if( c == 0 ) out = '.';
                        if( c > 0 ) out = 'O';
                        if( live ) out = 'X';
                        printf( "%c",out );

                        if( c > 0 ) printf( "\033[;0m" );
                }
                printf("\n");
        }
        printf( "Score: %d\t Lines: %d\t Next: %d\n", s->score,s->lines,s->nxt_type );
        //printf( "rst: %d\t grav: %d\n", s->gravity_rst,s->gravity );
}

void tap( State* s, Input* I, char button ){
        switch(button){
                case 'L': I->L = 1; break;
                case 'R': I->R = 1; break;
                case 'Z': I->Z = 1; break;
                case 'X': I->X = 1; break;
        }
        update(s,I);
        
        switch(button){
                case 'L': I->L = 0; break;
                case 'R': I->R = 0; break;
                case 'Z': I->Z = 0; break;
                case 'X': I->X = 0; break;
        }
        update(s,I);
}

int main(){
        Input I;
        I.L = 0; I.R = 0; I.Z = 0; I.X = 0; I.D = 0;

        State s;
        init_state(&s,5);

        rep(t,0,200) update(&s,&I);

        I.D = 1;
        rep(t,0,4) tap( &s,&I,'L' );
        rep(t,0,30) update(&s,&I);
        tap( &s,&I,'Z' );
        tap( &s,&I,'L' );
        rep(t,0,24) update(&s,&I);
        tap( &s,&I,'L' );
        rep(t,0,48) update(&s,&I);
        tap( &s,&I,'L' );
        rep(t,0,30) update(&s,&I);
        rep(t,0,4) tap( &s,&I,'L' );
        rep(t,0,30) update(&s,&I);
        tap( &s,&I,'Z' ); tap( &s,&I,'Z' );
        rep(t,0,2) tap( &s,&I,'R' );
        rep(t,0,26) update(&s,&I);
        rep(t,0,4) tap( &s,&I,'L' );
        rep(t,0,30) update(&s,&I);
        tap( &s,&I,'Z' );
        tap( &s,&I,'L' );
        rep(t,0,30) update(&s,&I);
        tap( &s,&I,'X' );
        tap( &s,&I,'R' );
        rep(t,0,30) update(&s,&I);
        rep(t,0,4) tap( &s,&I,'L' );
        rep(t,0,30) update(&s,&I);
        tap( &s,&I,'Z' );
        tap( &s,&I,'R' ); tap( &s,&I,'R' );
        rep(t,0,20) update(&s,&I);
        tap( &s,&I,'R' );
        rep(t,0,20) update(&s,&I);
        tap( &s,&I,'Z' );
        rep(t,0,4) tap( &s,&I,'R' );
        rep(t,0,14) update(&s,&I);
        tap( &s,&I,'Z' );
        rep(t,0,4) tap( &s,&I,'L' );
        rep(t,0,24) update(&s,&I);
        tap( &s,&I,'Z' );
        rep(t,0,4) tap( &s,&I,'R' );
        rep(t,0,24) update(&s,&I);
        tap( &s,&I,'Z' );
        rep(t,0,3) tap( &s,&I,'L' );
        rep(t,0,24) update(&s,&I);
        tap( &s,&I,'X' );
        rep(t,0,2) tap( &s,&I,'L' );
        rep(t,0,36) update(&s,&I);
        rep(t,0,2) tap( &s,&I,'L' );
        rep(t,0,36) update(&s,&I);
        rep(t,0,4) tap( &s,&I,'L' );
        rep(t,0,20) update(&s,&I);
        tap( &s,&I,'Z' );
        rep(t,0,3) tap( &s,&I,'R' );
        rep(t,0,20) update(&s,&I);
        rep(t,0,4) tap( &s,&I,'L' );
        rep(t,0,20) update(&s,&I);
        tap( &s,&I,'Z' );
        tap( &s,&I,'Z' );
        rep(t,0,4) tap( &s,&I,'L' );
        rep(t,0,4) update(&s,&I);
        tap( &s,&I,'Z' );
        rep(t,0,22) update(&s,&I);
        tap( &s,&I,'L' );
        tap( &s,&I,'Z' ); tap( &s,&I,'Z' );
        rep(t,0,4) tap( &s,&I,'L' );
        rep(t,0,22) update(&s,&I);
        tap( &s,&I,'Z' );
        tap( &s,&I,'L' );
        rep(t,0,14) update(&s,&I);
        rep(t,0,4) tap( &s,&I,'L' );
        rep(t,0,14) update(&s,&I);
        tap( &s,&I,'Z' );
        rep(t,0,4) tap( &s,&I,'R' );
        rep(t,0,18) update(&s,&I);
        state_log(&s);
}