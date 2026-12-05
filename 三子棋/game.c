#define _CRT_SECURE_NO_WARNINGS
#include"game.h"


void game()
{
	//构建数组数据的棋盘
	char board[ROW][COL] = { 0 };
	int ret = 0;

	//初始化棋盘
	Initboard(board, ROW, COL);

	//打印棋盘
	//     |     |    
	// ---|---|---
	//     |     |    
	// ---|---|---
	//     |     |    
	Displayboard(board, ROW, COL);


	//srand 已经搬到 testgame.c 的 main() 里了，game() 里不要再写一遍
	//【原来的写法】srand((unsigned int)time(NULL)); 写在 game() 里
	//【问题】每开一局都重新播种一次。同一秒内连开两局，time(NULL) 返回的值一样，
	//        播种一样 → rand() 序列一样 → 电脑每一步都跟着上一局走
	//【修改】放到 main()，整个程序只播种一次
	//（你原来那句注释"不要放入循环中"是对的，只是更好的位置是 main）


	//下棋，下棋应该是循环
	while (1)
	{
		//玩家走
		PlayerMove(board, ROW, COL);
		printf("\n");
		Displayboard(board, ROW, COL);

		//判断这一局结束了没有
		ret = isWin(board, ROW, COL);
		//【原来的写法】int ret = isWin(...);  后面又写 if (ret == '*') { printf("恭喜你!你赢了"); break; }
		//【问题1】这里又写了一次 int ret，外层第 9 行已经声明过了，这叫"变量遮蔽"，
		//         外层那个 ret 从头到尾没被用到（编译器会提示 C4456、C4189）
		//【问题2】只判断了 '*'，也就是"只认玩家赢"。可 isWin 还会返回 '#'(电脑赢) 和 'Q'(平局)
		//【修改】这里只负责"是不是该结束了"，具体是谁赢，等循环结束再统一判断
		if (ret != 'C')
		{
			break;
		}

		//电脑走
		ComputerMove(board, ROW, COL);
		printf("\n");
		Displayboard(board, ROW, COL);

		//判断电脑走完之后结束了没有
		ret = isWin(board, ROW, COL);
		//【原来的写法】if (ret == '#') { printf("你这个菜b，电脑都下不过"); break; }
		//【问题】同样只认一种结果，平局 'Q' 没有任何人处理
		if (ret != 'C')
		{
			break;
		}
	}


	//循环结束后，统一输出这一局的结果
	//【原来的问题】你原来是"玩家赢"在循环里 print 一次、"电脑赢"再 print 一次，
	//              就是没有处理 'Q'。后果：棋盘下满以后 isWin 返回 'Q'，但没人管它，
	//              循环继续 → PlayerMove 一直提示"该位置已经下过棋了"，
	//              ComputerMove 又找不到空格，while(1) 原地空转，看起来就是"程序卡死"
	//【修改】三种结果在这里一次说完，多一个 else 兜住平局
	if (ret == '*')
	{
		printf("恭喜你!你赢了\n");
	}
	else if (ret == '#')
	{
		printf("你这个菜b，电脑都下不过\n");
	}
	else
	{
		printf("平局，势均力敌！\n");
	}
}


void Initboard(char board[ROW][COL], int row, int col)
{
	//将二维数组棋盘的每一个元素都初始化为空格
	int i = 0;
	for (i = 0; i < row; i++)
	{
		int j = 0;
		for (j = 0; j < col; j++)
		{
			board[i][j] = ' ';
		}
	}
}


void Displayboard(char board[ROW][COL], int row, int col)//二维数组传参时不能用char*
{
	int i = 0;
	for (i = 0; i < row; i++)
	{
		int j = 0;

		//1. 打印一行数据
		for (j = 0; j < col; j++)
		{
			printf(" %c ", board[i][j]);

			if (j < col - 1)
			{
				printf("|");
			}
		}
		printf("\n");

		//2. 打印分割行
		//【原来的写法】for (j = 0; j < col; j++) { if (i < row - 1) { printf("---"); ... } }
		//【问题】if (i < row - 1) 被放进了 j 循环里面，意思变成了"每一个小格子各判断一次"。
		//        轮到最后一层(i == row - 1)时，里面什么都不打印，可是外面那句 printf("\n") 照样执行，
		//        于是每打印一次棋盘，底下就多出一行空行
		//【修改】if 要放在 j 循环的外面：它管的是"这一整行要不要打分割线"，不是"每个格子"
		if (i < row - 1)
		{
			for (j = 0; j < col; j++)
			{
				printf("---");

				if (j < col - 1)
				{
					printf("|");
				}
			}
			printf("\n");
		}
	}
}


void PlayerMove(char board[ROW][COL], int row, int col)
{
	int x = 0;
	int y = 0;

	printf("玩家走\n");

	while (1)
	{
		//【原来的写法】printf("请输入坐标->:"); 写在 while 外面，只提示一次
		//【问题】坐标输错、需要重新输入的时候，屏幕上没有任何提示，玩家只能干等着
		//【修改】挪进循环里，每输一次都提示一次
		printf("请输入坐标->:");

		//【这里有一个坑，比你现在的进度稍微深一点，看不懂没关系】
		//scanf 的返回值是"这次成功读到了几个数"。上面没有检查它，所以会出现：
		//   玩家输入字母(比如 abc)：一个数也读不到，x、y 保持原值 → 被判"坐标非法" → 又回到 scanf
		//   → 于是"坐标非法,请重新输入！"疯狂刷屏，程序卡死
		//更稳的写法是：if (scanf("%d%d", &x, &y) != 2) { 把这一行剩下的脏字符清掉; continue; }
		//这属于"程序健壮性"，视频里也没讲，你现在不用会，知道有这回事就行。
		scanf("%d%d", &x, &y);

		//【原来的写法】if (x >= 1 && x <= col && y >= 1 && y <= row)
		//【问题】x 是行、y 是列，所以应该 x 和 row 比、y 和 col 比，你写反了。
		//        3*3 的时候 row 和 col 都是 3，看不出毛病；哪天改成 4*5 就会算出错误的格子。
		//【修改】见下面这一行
		if (x >= 1 && x <= row && y >= 1 && y <= col)
		{
			if (board[x - 1][y - 1] == ' ')
			{
				//玩家下棋用 '*'
				board[x - 1][y - 1] = '*';
				break;
			}
			else
			{
				printf("该位置已经下过棋了，请修改坐标\n");
			}
		}
		else
		{
			printf("坐标非法,请重新输入！\n");
		}
	}
}


void ComputerMove(char board[ROW][COL], int row, int col)
{
	//电脑走
	int x = 0;
	int y = 0;
	printf("电脑走\n");
	while (1)
	{
		//【原来的写法】x = rand() % 3;  y = rand() % 3;
		//【问题】写死成 3 了，函数传进来的 row、col 根本没用上。
		//        （如果把 VS 的警告级别调到 4 级，编译器会提示 C4100：'row'、'col' 未引用的参数）
		//【修改】用 row 和 col，这样 ROW/COL 改成别的尺寸也照样能下
		x = rand() % row;
		y = rand() % col;

		//找到空格才落子，找到就 break
		if (board[x][y] == ' ')
		{
			board[x][y] = '#';
			break;
		}
	}
}


//注意注意注意！！！，下完一回合别忘记打印棋盘了
char isWin(char board[ROW][COL], int row, int col)
{
	int i = 0;

	//判断横行
	//（原来这里的注释写的是"判断竖行"，其实这一段判的是"行"，横着的）
	for (i = 0; i < row; i++)
	{
		//【原来的写法】... && board[0][0] != ' '
		//【问题】判断"这三个格子不能是空格"时，用的必须是这一行自己的格子 board[i][0]，
		//        你写成了 board[0][0]，于是变成了"看左上角有没有棋子"。
		//        结果就是：左上角空着 → 整盘棋所有行都判不出输赢；
		//                  左上角有子   → 一行全是空格也会被当成三连，返回一个空格
		//【修改】见下面
		if (board[i][0] == board[i][1] && board[i][1] == board[i][2] && board[i][0] != ' ')
		{
			//谁赢返回谁的棋子，刚刚好判断输赢
			return board[i][0];
		}
	}

	//判断竖列
	//（原来这里的注释写的是"判断横行"，其实这一段判的是"列"，竖着的）
	for (i = 0; i < col; i++)
	{
		//【原来的写法】... && board[0][0] != ' '
		//【问题】和上面一样，应该用这一列自己的格子 board[0][i]
		if (board[0][i] == board[1][i] && board[1][i] == board[2][i] && board[0][i] != ' ')
		{
			return board[0][i];
		}
	}

	//判断两条斜线
	//【原来的位置】这两段原来写在"平局判定"的后面
	//【问题】平局判定在那之前就已经 return 了，所以这两段是"永远执行不到"的代码。
	//        斜着三个连成一条线，程序完全看不出来，游戏会一直下下去
	//【修改】必须放在平局判定的前面
	if (board[0][0] == board[1][1] && board[1][1] == board[2][2] && board[0][0] != ' ')
	{
		return board[0][0];
	}

	if (board[0][2] == board[1][1] && board[1][1] == board[2][0] && board[0][2] != ' ')
	{
		return board[0][2];
	}

	//平局判定
	//【原来的写法】if (board[i][j] != ' ') return 'Q';
	//【问题】条件写反了：只要有一格是棋子(不是空格)，就 return 'Q'(平局)。
	//        也就是说，第一颗子落下，函数就宣布"平局"了。
	//【正确逻辑】只要还有一个空格(== ' ')，就说明棋还没下完，返回 'C'(继续)；
	//            所有格子都满了、一个空格都找不到，才是 'Q'(平局)
	for (i = 0; i < row; i++)
	{
		int j = 0;
		for (j = 0; j < col; j++)
		{
			if (board[i][j] == ' ')
			{
				//还有空位，游戏继续
				return 'C';
			}
		}
	}

	//一个空格都没有了，平局
	return 'Q';
}
