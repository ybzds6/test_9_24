#define _CRT_SECURE_NO_WARNINGS
#include"game.h"


void menu()
{
	printf("*******************************\n");
	printf("****1.开始游戏     0.退出游戏****\n");
	printf("*******************************\n");
}


void test()
{
	int input = 0;

	//用dowhile循环是为了满足用户的重复游玩的需求
	do
	{
		//【原来的写法】menu(); 和 printf("请输入:") 写在 do-while 的外面，只打印一次
		//【问题】下完一局回到 while(input) 继续循环，直接又去 scanf 了，
		//        屏幕上没有菜单、也没有提示，光标就那么闪着 —— 看起来就像卡死
		//【修改】两个都放进循环里
		//（你把 menu() 挪进来是对的，但 printf("请输入:") 还留在外面，而且跑到了 menu 前面，
		//  所以第一屏会先蹦"请输入:"、再蹦菜单，顺序是反的；下完一局又完全没有提示）
		menu();
		printf("请输入:\n");

		//【这里有个坑，和 game.c 里 PlayerMove 那个是同一类】
		//输入字母时 scanf 读不到数字，input 会保持上一次的值：
		//   上一局选的是 1，这次输 abc → input 还是 1 → 又开一局
		//   第一次就输 abc → input 还是 0 → 直接"退出游戏"，看起来像莫名其妙自己退了
		//更稳的写法是：if (scanf("%d", &input) != 1) { 清掉脏字符; continue; }
		//这属于"程序健壮性"，你现在不用会，知道有这回事就行。
		scanf("%d", &input);

		switch (input)
		{
		case 1:
			game();
			break;

		case 0:
			printf("退出游戏\n");
			break;

		default:
			printf("输入错误请重新输入->:\n");
			break;
		}

	} while (input);
}


int main()
{
	//【修改】srand 从 game() 搬到 main() 来了：整个程序只播种一次
	//原来放在 game() 里，每开一局都重新播种，同一秒内连开两局，电脑走法会一模一样
	srand((unsigned int)time(NULL));

	test();

	return 0;
}
