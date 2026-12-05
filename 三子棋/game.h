#define _CRT_SECURE_NO_WARNINGS
#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#define ROW 3
#define COL 3
//考虑到游戏和测试游戏开始和结束都需要用到printf所以我们全部放在一个自定义头文件中，只需要引用game.h即可
void game();
void Initboard(char board[ROW][COL], int row, int col);//考虑到棋盘一定要用到ROW COL，所以要传棋盘数据数组和行列数据，这里是函数的声明
void Displayboard(char board[ROW][COL], int row, int col);
void PlayerMove(char board[ROW][COL], int row, int col);
void ComputerMove(char board[ROW][COL], int row, int col);
//需要判断输赢平局还有游戏继续
//用一个函数isWin()的返回值来判断
//玩家赢返回'*'
//电脑赢返回'#'
//平局返回'Q'
//继续返回'C'
char isWin(char board[ROW][COL], int row, int col);